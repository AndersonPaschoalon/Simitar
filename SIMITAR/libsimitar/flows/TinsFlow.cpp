/*
 * TinsFlow.cpp
 *
 *  Created on: 3 de out de 2017
 *      Author: anderson
 */

#include <algorithm>
#include <cmath>

#include "flows/TinsFlow.h"
#include "utils/PreciseTimer.h"

namespace simitar
{
namespace flows
{
using namespace simitar::core;
using namespace simitar::utils;
using namespace simitar::statistics;


namespace
{
// Largest Ethernet frame (without FCS), the upper bound of mode 2.
const unsigned int MAX_FRAME_SIZE = 1514;
// Tolerance added to the end of each ON window.
const std::chrono::microseconds WINDOW_TOLERANCE(1000);
}

TinsFlow::TinsFlow() :
		m_samplerSeeded(false)
{
}

TinsFlow::~TinsFlow()
{
	// nothing to do
}

int TinsFlow::server(const std::string& netInterface)
{
	PLOG_WARN << "TODO: libtins server. Now exiting.";
	return (0);
}

PDU* TinsFlow::buildPdu()
{
	if (this->getLinkProtocol() != PROTOCOL__ETHERNET)
	{
		return NULL;
	}

	const protocol net = this->getNetworkProtocol();
	const protocol trans = this->getTransportProtocol();
	const protocol app = this->getApplicationProtocol();
	const std::string src = TinsFlow::validAddress(this->getNetworkSrcAddr(),
			net == PROTOCOL__IPV6);
	const std::string dst = TinsFlow::validAddress(this->getNetworkDstAddr(),
			net == PROTOCOL__IPV6);
	const uint16_t sport = static_cast<uint16_t>(this->getTransportSrcPort());
	const uint16_t dport = static_cast<uint16_t>(this->getTransportDstPort());

	EthernetII* pkt = new EthernetII();
	PDU* last = pkt;
	auto append = [&last](PDU* next)
	{
		last->inner_pdu(next);
		last = next;
	};

	if (net == PROTOCOL__IPV4 || net == PROTOCOL__IPV6)
	{
		if (net == PROTOCOL__IPV4)
		{
			append(new IP(dst, src));
		}
		else
		{
			append(new IPv6(dst, src));
		}

		if (trans == PROTOCOL__TCP || trans == PROTOCOL__UDP)
		{
			if (trans == PROTOCOL__TCP)
			{
				append(new TCP(dport, sport));
			}
			else
			{
				append(new UDP(dport, sport));
			}
			if (app == PROTOCOL__DHCP)
			{
				append(new DHCP());
			}
			else if (app == PROTOCOL__DNS)
			{
				append(new DNS());
			}
		}
		else if (trans == PROTOCOL__ICMP)
		{
			if (net == PROTOCOL__IPV4)
			{
				append(new ICMP());
			}
			else
			{
				append(new ICMPv6());
			}
		}
	}

	append(new RawPDU(std::string()));
	return (pkt);
}

std::string TinsFlow::validAddress(const std::string& address, bool ipv6)
{
	try
	{
		if (ipv6)
		{
			IPv6Address parsed(address);
		}
		else
		{
			IPv4Address parsed(address);
		}
		return (address);
	}
	catch (const Tins::invalid_address&)
	{
		PLOG_WARN << "invalid address `" << address
				<< "` in the descriptor; using the unspecified address";
		return (ipv6 ? "::" : "0.0.0.0");
	}
}

unsigned int TinsFlow::drawFrameSize(bool mode1)
{
	StochasticModelFit model =
			mode1 ? this->getPacketSizeModelMode1(0) : this->getPacketSizeModelMode2(0);
	double size = std::round(this->m_sampler.sample(model));
	double low = mode1 ? 1.0 : double(PACKET_SIZE_MODE_CUT_VALUE + 1);
	double high = mode1 ? double(PACKET_SIZE_MODE_CUT_VALUE) :
							double(MAX_FRAME_SIZE);
	return static_cast<unsigned int>(std::min(std::max(size, low), high));
}

void TinsFlow::flowGenerate(const counter& flowId, const time_sec& onTime,
		const uint& npackets, const uint& nbytes,
		const std::string& netInterface)
{
	if (!this->m_samplerSeeded)
	{
		this->m_sampler.seed(this->getRandomSeed());
		this->m_samplerSeeded = true;
	}
	if (npackets == 0)
	{
		return;
	}

	const double scale = this->timeScaleFactor();
	// limit k on the extension of the window (see flow_termination)
	const double maxExtension = this->getMaxWindowExtension();
	const bool unbounded = std::isinf(maxExtension);
	const StochasticModelFit idtModel = this->getInterDepertureTimeModel(0);
	const long nMode1 = this->getNpacketsMode1();
	const long nMode2 = this->getNpacketsMode2();
	const double pMode1 =
			(nMode1 + nMode2 > 0) ? double(nMode1) / double(nMode1 + nMode2) :
									1.0;

	PDU* pkt = this->buildPdu();
	if (pkt == NULL)
	{
		PLOG_WARN << "[FlowId:" << flowId << "] link protocol "
							<< Protocol(this->getLinkProtocol()).str()
							<< " is not supported by libtins; flow skipped";
		return;
	}
	RawPDU* raw = pkt->find_pdu<RawPDU>();
	// sum of the headers and trailers of the stack: pkt->size() would include
	// the padding of a short Ethernet frame (minimum of 60 bytes)
	unsigned int headerSize = 0;
	for (PDU* layer = pkt; layer != NULL; layer = layer->inner_pdu())
	{
		headerSize += layer->header_size() + layer->trailer_size();
	}
	const unsigned int maxPayload =
			(this->getTransportProtocol() == PROTOCOL__TCP) ?
					MAX_TCP_PACKET_SIZE : MAX_FRAME_SIZE;

	uint sent = 0;
	PreciseTimer::time_point windowEnd = PreciseTimer::now();
	try
	{
		// the packets start at the link layer (EthernetII), so they go out
		// through the layer-2 socket that PacketSender opens on demand and
		// closes in its destructor
		PacketSender sender;
		NetworkInterface iface(netInterface);

		// The ON time spans the first to the last captured packet. The window
		// gets a tolerance, of the order of the timer precision, so that the
		// last packet is not lost to rounding: the ON times are written with 8
		// decimals and the constant fits add min_time to every interval.
		PreciseTimer::time_point next = PreciseTimer::now();
		windowEnd = next + PreciseTimer::toDuration(onTime / scale)
				+ WINDOW_TOLERANCE;
		// the window may grow up to k times the ON time (unless unbounded)
		PreciseTimer::time_point windowLimit = next
				+ PreciseTimer::toDuration(maxExtension * onTime / scale)
				+ WINDOW_TOLERANCE;
		if (!unbounded && windowLimit < windowEnd)
		{
			windowLimit = windowEnd;
		}
		for (;;)
		{
			// draw the size before waiting: the drawing time overlaps the wait
			if (raw != NULL)
			{
				unsigned int frame = this->drawFrameSize(this->m_sampler.bernoulli(pMode1));
				unsigned int payload =
						(frame > headerSize) ? frame - headerSize : 0;
				payload = std::min(payload, maxPayload);
				raw->payload(RawPDU::payload_type(payload, 'x'));
			}

			PreciseTimer::waitUntil(next);
			PreciseTimer::time_point now = PreciseTimer::now();
			if (now > next)
			{
				// late: shift the timeline, the window and its limit by the delay
				windowEnd += now - next;
				windowLimit += now - next;
				next = now;
			}
			sender.send(*pkt, iface);
			sent++;
			if (sent >= npackets)
			{
				break;
			}

			// compare in seconds before converting: heavy-tailed draws (e.g.
			// Pareto with alpha < 1) can exceed the range of the clock
			double idt = this->m_sampler.sample(idtModel) / scale;
			if (idt > PreciseTimer::toSeconds(windowEnd - next))
			{
				if (!unbounded
						&& idt > PreciseTimer::toSeconds(windowLimit - next))
				{
					break; // beyond the limit: the packets left are not sent
				}
				// within the limit: the window grows to hold the next packet
				windowEnd = next + PreciseTimer::toDuration(idt);
			}
			next += PreciseTimer::toDuration(idt);
		}
	} catch (std::exception& e)
	{
		PLOG_ERROR << ERRORMSG_GENERAL_EXECUTION_ERROR << " libtins: "
							<< e.what() << " <Info> networkInterface:"
							<< netInterface << " FlowID:" << flowId
							<< " netProtocol:"
							<< Protocol(this->getNetworkProtocol()).str()
							<< " netDst:" << this->getNetworkDstAddr() << " netSrc:"
							<< this->getNetworkSrcAddr() << " transportProtocol:"
							<< Protocol(this->getTransportProtocol()).str()
							<< " portDst:" << this->getTransportDstPort()
							<< " portSrc:" << this->getTransportSrcPort();
	}
	delete pkt;

	PLOG_DEBUG << "[FlowId:" << flowId << "] ON period: sent " << sent
						<< " of " << npackets << " packets";

	// the ON period lasts its (possibly extended) duration even when all its
	// packets went out earlier, which keeps the ON/OFF structure of the flow
	PreciseTimer::waitUntil(windowEnd);
}

} // namespace flows
} // namespace simitar
