/*
 * DitgFlow.cpp
 *
 *  Created on: 15 de set de 2017
 *      Author: anderson
 */

#include "flows/DitgFlow.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <thread>

namespace simitar
{
namespace flows
{
using namespace simitar::core;
using namespace simitar::utils;
using namespace simitar::statistics;

// Measured with ITGSend 2.8.1 (ITGDec, 200 packets each): the
// distributions take inter-departure times in milliseconds; -W takes the
// scale before the shape, and -Y the location before the scale, despite
// the help of ITGSend; -C and -E take a rate in packets per second.
const DitgFlow::DitgIdtOption DitgFlow::DITG_IDT_OPTIONS[] =
{
{ "weibull", " -W ", 2, true, NONE },
{ "normal", " -N ", 2, false, NONE },
{ "pareto", " -V ", 2, false, NONE },
{ "cauchy", " -Y ", 2, true, NONE },
{ "gamma", " -G ", 2, false, NONE },
{ "exponential", " -E ", 1, false, RATE_OF_RATE },
{ "constant", " -C ", 1, false, RATE_OF_TIME } };

std::string DitgFlow::ditgInterDepartureOption(const StochasticModelFit& model)
{
	const StochasticModelInfo& info = stochasticModelInfo(model.modelName());
	if (info.family == NULL)
	{
		return "";
	}
	for (const DitgIdtOption& o : DitgFlow::DITG_IDT_OPTIONS)
	{
		if (std::string(o.family) != info.family->name())
		{
			continue;
		}
		double first = o.reversed ? model.param2() : model.param1();
		const double second = o.reversed ? model.param1() : model.param2();
		// time units of the descriptor per second (1000 for .ms)
		const double unitsPerSecond = this->timeScaleFactor();
		if (o.conversion == RATE_OF_RATE)
		{
			first = first * unitsPerSecond;
		}
		else if (o.conversion == RATE_OF_TIME)
		{
			if (first <= 0)
			{
				return "";
			}
			first = unitsPerSecond / first;
		}
		std::string option = o.option + std::to_string(first);
		if (o.nParameters == 2)
		{
			option += " " + std::to_string(second);
		}
		return option;
	}
	return "";
}

/**
 * Must sett time scale factor

 */
DitgFlow::DitgFlow()
{
	this->setTimeScale(milliseconds);
}

DitgFlow::~DitgFlow()
{
	// nothing to do
}

int DitgFlow::server(const std::string& netInterface)
{
	printf(
			"NOTE: Use Compact Trace Descriptors parameterized in milliseconds (sufix .ms) in the client side.\n");
	// ITGRecv 2.8.1 exits on some errors of a single flow ("Cannot send ack
	// closed flow id"), refusing every flow after it: start it again
	while (true)
	{
		const int status = DummyFlow::runCommand("ITGRecv");
		PLOG_WARN << "ITGRecv exited (status " << status << "); restarting it";
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	return (0);
}

void DitgFlow::flowGenerate(const counter& flowId, const time_sec& onTime,
		const uint& npackets, const uint& nbytes, const string& netInterface)
{
	if (npackets == 0)
	{
		return;
	}
	const std::string command = this->ditg_command(onTime, npackets, nbytes,
			netInterface);
	PLOG_INFO << "D-ITG flow[" << flowId << "]: " << command;
	DummyFlow::runCommand(command);
}

double DitgFlow::nextDitgSeed()
{
	if (!this->m_seedEngineSeeded)
	{
		this->m_seedEngine.seed(this->getRandomSeed());
		this->m_seedEngineSeeded = true;
	}
	// 53 random bits, centered in their interval: never 0 nor 1
	return ((this->m_seedEngine() >> 11) + 0.5) / 9007199254740992.0;
}

std::string DitgFlow::ditg_command(const time_sec& onTime, const uint& npackets,
		const uint& nbytes, const string& netInterface)
{
	std::string strCommand = "ITGSend ";

	/**
	 * The ON period: its packets (-z) and its duration (-t, ms), extended
	 * by the limit k of the termination criterion (see flow_termination);
	 * the times of a .ms descriptor are in milliseconds
	 */
	const double maxExtension = this->getMaxWindowExtension();
	const double onMs = std::max(1.0, onTime * 1000.0 / this->timeScaleFactor());
	const double durationMs =
			std::isinf(maxExtension) ?
					DitgFlow::UNBOUNDED_DURATION_MS : onMs * maxExtension;
	strCommand += " -z " + std::to_string(npackets);
	// the same descriptor and --seed reproduce the inter-departure times
	char seed[32];
	snprintf(seed, sizeof(seed), "%.15f", this->nextDitgSeed());
	strCommand += std::string(" -s ") + seed;
	strCommand += " -t " + std::to_string((long) std::ceil(durationMs));
	//DS byte
	strCommand += " -b " + std::to_string(this->getFlowDsByte());
	//Guarantee the mean packet rate
	strCommand += " -j 1";

	/**
	 * Network-layer settings
	 */
	//tty byte
	strCommand += " -f " + std::to_string(this->getNetworkTtl());
	//destination and sources IPv4/IPv6 address
	strCommand += " -a " + this->getNetworkDstAddr();
	//strCommand += " -sa " + this->getNetworkSrcAddr();

	/**
	 * Transport-layer settings
	 */
	if (this->getTransportProtocol() == PROTOCOL__TCP)
	{
		strCommand += " -T TCP -D ";
		strCommand += " -rp " + std::to_string(this->getTransportDstPort());
		//strCommand += " -sp " + std::to_string(this->getTransportSrcPort());
	}
	else if (this->getTransportProtocol() == PROTOCOL__UDP)
	{
		strCommand += " -T UDP ";
		strCommand += " -rp " + std::to_string(this->getTransportDstPort());
		//strCommand += " -sp " + std::to_string(this->getTransportSrcPort());
	}
	else if (this->getTransportProtocol() == PROTOCOL__ICMP)
	{
		//TODO set ICMP type
		strCommand += " -T ICMP ";
	}
	else if (this->getTransportProtocol() == PROTOCOL__SCTP)
	{
		//TODO Set D-ITG compile file to support SCTP
		// To enable this option D-ITG has to be compiled with"sctp" option enabled (i.e.  make sctp=on).
		//strCommand += " -T SCTP "
		//		+ std::to_string(this->getTransportSctpAssociationId()) + " "
		//		+ std::to_string(this->getTransportSctpMaxStreams()) + " ";
		strCommand += " -T SCTP ";
	}
	else if (this->getTransportProtocol() == PROTOCOL__DCCP)
	{
		//TODO Set D-ITG compile file to support DCCP
		//To enable this option D-ITG has to be compiled with "dccp" option enabled (i.e.  make dccp=on).
		strCommand += " -T DCCP ";
	}
	else
	{
		strCommand += " -T UDP -rp " + std::to_string(this->randTranportPort());
	}

	/**
	 * Application protocol
	 */

	if (this->getApplicationProtocol() == PROTOCOL__Telnet)
	{
		strCommand += " Telnet ";
	}
	else if (this->getApplicationProtocol() == PROTOCOL__DNS)
	{
		strCommand += " DNS ";
	}
	else
	{
		/// From D-ITG documentation
		///  Note:
		/// - Emulation is obtained by properly replicating packet sizes and IDTs. The payload of the
		///  application is not reproduced (i.e. bytes above transport layer have no real meaning).
		///- Application layer options have to be specified as the last option.
		///- If you specify an application layer protocol you cannot specify any inter-departure time,
		///  or packet size option.

		/**
		 * Inter-departure time options
		 */
		std::string idtOption;
		const uint nModels = this->getNumberOfInterdepertureTimeModels();
		for (uint i = 0; i < nModels && idtOption.empty(); i++)
		{
			const StochasticModelFit idtModel =
					this->getInterDepertureTimeModel(i);
			idtOption = this->ditgInterDepartureOption(idtModel);
			if (idtOption.empty() && i == 0
					&& idtModel.modelName() != SINGLE_PACKET
					&& idtModel.modelName() != NO_MODEL)
			{
				PLOG_WARN << "D-ITG has no option for the model "
									<< idtModel.strModelName()
									<< " (the best of the flow); taking the next one";
			}
		}
		if (idtOption.empty())
		{
			// no model D-ITG can draw from: the mean rate of the ON period
			const double rate = std::max(1.0, npackets * 1000.0 / onMs);
			idtOption = " -C " + std::to_string(rate);
			if (npackets > 1)
			{
				PLOG_WARN << "D-ITG has no option for the models of the flow; "
									<< "constant rate of " << rate << " packets/s";
			}
		}
		strCommand += idtOption;

		/**
		 * Packet-size option: the mean payload of the ON period (the
		 * descriptor counts whole frames; -c sets the payload)
		 */
		const bool tcp = (this->getTransportProtocol() == PROTOCOL__TCP);
		const bool ipv6 = (this->getNetworkProtocol() == PROTOCOL__IPV6);
		const unsigned int headers = DitgFlow::ETHERNET_HEADER
				+ (ipv6 ? DitgFlow::IPV6_HEADER : DitgFlow::IPV4_HEADER)
				+ (tcp ? DitgFlow::TCP_HEADER : DitgFlow::UDP_HEADER);
		const double payload = std::max(double(DitgFlow::MIN_PAYLOAD),
				std::round(double(nbytes) / double(npackets) - headers));
		strCommand += " -c " + std::to_string((long) payload);

	}

	return (strCommand);
}

} // namespace flows
} // namespace simitar
