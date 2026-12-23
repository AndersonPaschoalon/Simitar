/*
 * DummyFlow.cpp
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#include "core/Defines.h"
#include "flows/DummyFlow.h"
#include "utils/PreciseTimer.h"

#include <cstdio>
#include <sys/wait.h>

namespace simitar
{
namespace flows
{
using namespace simitar::core;
using namespace simitar::utils;
using namespace simitar::statistics;


DummyFlow::DummyFlow()
{
	this->setTimeScale(seconds);
}

DummyFlow::~DummyFlow()
{
}

int DummyFlow::server(const std::string& netInterface)
{
	printf("[Server-mode operation: nothing to do]\n");
	return (0);
}

void DummyFlow::flowStart(const std::string& netInterface)
{
	/// flow-related vars
	DummyFlow::sleep_method sleepMethod = DummyFlow::method_precise;
	time_sec sec_startDelay = this->getFlowStartDelay(); // times in seconds
	uint fid = int(this->getFlowId());
	/// loop vars
	time_sec sec_onTime = 0;
	time_sec sec_offTime = 0;
	uint nbytes = 0;
	uint npackets = 0;

	this->fsleep(sec_startDelay / this->timeScaleFactor(), sleepMethod);
	while (1)
	{
		sec_onTime = this->getSessionOnTime_next();
		npackets = this->getSessionOnTime_nPackets();
		nbytes = this->getSessionOnTime_nBytes();

		this->flowGenerate(fid, sec_onTime, npackets, nbytes, netInterface);

		sec_offTime = this->getSessionOffTime_next();
		if (sec_offTime == 0)
		{
			break;
		}

		this->fsleep(sec_offTime / this->timeScaleFactor(), sleepMethod);
	}

	PLOG_DEBUG << "EndFlow[" << fid  << "]";
}

void DummyFlow::flowGenerate(const counter& flowId, const time_sec& onTime,
		const uint& npackets, const uint& nbytes, const string& netInterface)
{
	string flow_str_print = "";
	StochasticModelFit themodel;

	/***************************************************************************
	 * Dummy-parser
	 **************************************************************************/

	/**
	 * Flow-level
	 */
	flow_str_print += "Flow" + std::to_string(flowId) + "> Duration:"
			+ std::to_string(this->getFlowDuration()) + ", Start-delay:"
			+ std::to_string(this->getFlowStartDelay()) + "s" + ", FlowPackets: "
			+ std::to_string(this->getNumberOfPackets()) + " onTime:"
			+ std::to_string(onTime) + " filePackets:"
			+ std::to_string(npackets) + " nbytes:" + std::to_string(nbytes)
			+ " ether:" + netInterface;

	////////////////////////////////////////////////////////////////////////////
	/// Link-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Link[" + Protocol(this->getLinkProtocol()).str()
			+ " src:" + this->getMacSrcAddr() + ", dst:" + this->getMacDstAddr()
			+ "]";

	////////////////////////////////////////////////////////////////////////////
	/// Network-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Network[" + Protocol(this->getNetworkProtocol()).str()
			+ " src:" + this->getNetworkSrcAddr() + ", dst:"
			+ this->getNetworkDstAddr() + "]";

	////////////////////////////////////////////////////////////////////////////
	/// Transport-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Transport["
			+ Protocol(this->getTransportProtocol()).str() + " src:"
			+ std::to_string(this->getTransportSrcPort()) + " dst:"
			+ std::to_string(this->getTransportSrcPort()) + "]";

	// Application protocol
	flow_str_print += " Application["
			+ Protocol(this->getApplicationProtocol()).str() + "]";

	////////////////////////////////////////////////////////////////////////////
	/// Inter-deperture model
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Inter-deperture["
			+ this->getInterDepertureTimeModel(0).strModelName() + " param1:"
			+ std::to_string(this->getInterDepertureTimeModel(0).param1())
			+ ", param2:"
			+ std::to_string(this->getInterDepertureTimeModel(0).param2())
			+ "]";

	////////////////////////////////////////////////////////////////////////////
	/// Packet-size model
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Packet-size-Mode1["
			+ this->getPacketSizeModelMode1(0).strModelName() + "]";
	flow_str_print += " Packet-size-Mode2["
			+ this->getPacketSizeModelMode2(0).strModelName() + "]";

	simitar_iostream_mutex.lock();
	printf("%s\n", flow_str_print.c_str());
	simitar_iostream_mutex.unlock();

}

void DummyFlow::fsleep(time_sec sleep_time, sleep_method sleepMethod)
{
	if (sleepMethod == method_select)
	{
		// select() only, no busy-waiting at the end
		PreciseTimer::waitFor(sleep_time, std::chrono::microseconds(0));
	}
	else if (sleepMethod == method_pooling)
	{
		// busy-wait on the monotonic clock for the whole interval
		std::chrono::microseconds whole = std::chrono::duration_cast<
				std::chrono::microseconds>(PreciseTimer::toDuration(sleep_time));
		PreciseTimer::waitFor(sleep_time, whole + std::chrono::microseconds(1));
	}
	else if (sleepMethod == method_precise)
	{
		// select() plus a short busy-waiting stretch at the end
		PreciseTimer::waitFor(sleep_time);
	}
	else // method_usleep
	{
		time_t usec_delay = time_t(sleep_time * 1.0e6);
		usleep(usec_delay);
	}
}

std::thread DummyFlow::flowThread(const std::string& netInterface)
{
	return std::thread([=]
	{	this->flowStart(netInterface);});
}

int DummyFlow::runCommand(const std::string& command)
{
	FILE* in = popen(command.c_str(), "r");
	if (in == NULL)
	{
		PLOG_ERROR << ERRORMSG_CANNOT_CREATE_PROCESS
							<< "cannot execute the command `" << command << "`";
		return -1;
	}
	char line[512];
	while (fgets(line, sizeof(line), in) != NULL)
	{
		simitar_iostream_mutex.lock();
		std::cout << line;
		simitar_iostream_mutex.unlock();
	}
	const int status = pclose(in);
	return (status == -1) ? -1 : WEXITSTATUS(status);
}

} // namespace flows
} // namespace simitar
