/*
 * NetworkFlow.cpp
 *
 *  Created on: 15 de set de 2016
 *      Author: apaschoalon
 */

#include <algorithm>
#include <limits>

#include "core/NetworkFlow.h"
#include "flows/DummyFlow.h"

namespace simitar
{
namespace core
{
using namespace simitar::utils;
using namespace simitar::statistics;


NetworkFlow::NetworkFlow()
{
	/// flow settings
	this->flow_time_scale = seconds;
//	flow_sleep_method = method_usleep;

	///flow-level parameters initialization
	this->flowId = 0;
	this->flow_ds_byte = 0;
	this->flow_duration = 0;
	this->flow_start_delay = 0;
	this->flow_random_seed = 0;
	this->flow_termination_criterion = termination_timeout;
	this->flow_max_window_extension = 1.0;
	this->number_of_kbytes = 0;
	this->number_of_packets = 0;

	///protocols parameters  initialization
	this->link_protocol = PROTOCOL__ETHERNET; //default
	this->mac_src = "";
	this->mac_dst = "";
	this->network_dst_addr = "";
	this->network_src_addr = "";
	this->network_protocol = PROTOCOL__IPV4; //default
	this->network_ttl = 64; //default
	this->network_hostList_conter = 0;
	this->transport_protocol = PROTOCOL__UDP; //default
	this->transport_dst_port = 0;
	this->transport_sctp_association_id = 0;
	this->transport_sctp_max_streams = 0;
	this->transport_src_port = 0;
	this->application_protocol = PROTOCOL__NULL;

	/// Interarrival
	this->ptr_interArrivalModelList = NULL;
	//interDepertureTimeModel_counter = 0;
	this->ptr_session_onTimes = NULL;
	this->ptr_session_offTimes = NULL;
	this->ptr_session_nBytes = NULL;
	this->ptr_session_nPackets = NULL;
	//sessionOnTimes_counter = 0;
	this->sessionOnTimes_counter = -1;
	this->sessionOffTimes_counter = -1;

	/// Packet size parameters
	this->ptr_psMode1 = NULL;
	this->ptr_psMode2 = NULL;
	this->nkbytes_mode1 = 0;
	this->nkbytes_mode2 = 0;
	this->npacket_mode1 = 0;
	this->npackets_mode2 = 0;

}

/**
 * Time scale defined for the network Flow. This settings must be changed in the
 * flow generator class constructor. The default scale is seconds.
 * If the flow time scale is seconds, it returns 1.0. If it is milliseconds,
 * returns 1000.0.
 * @return
 */
double NetworkFlow::timeScaleFactor()
{
	if (this->flow_time_scale == seconds)
		return (1.0);
	else if (this->flow_time_scale == milliseconds)
		return (1000.0);

	PLOG_ERROR << ERRORMSG_BAD_VALUE
						<< " value `flow_time_scale` invalid definition:"
						<< this->flow_time_scale;
	exit(ERROR_BAD_VALUE);
}

void NetworkFlow::setTimeScale(time_scale theTimeScale)
{
	this->flow_time_scale = theTimeScale;
}

NetworkFlow::~NetworkFlow()
{
	// The pointers stay NULL until the setters run, and deleting NULL is a
	// no-op, so no clear() is needed (calling it on NULL was undefined).

	/// interarrival data structs
	delete this->ptr_interArrivalModelList;

	delete this->ptr_session_onTimes;
	delete this->ptr_session_offTimes;
	delete this->ptr_session_nBytes;
	delete this->ptr_session_nPackets;

	/// packet-size data structures
	delete this->ptr_psMode1;
	delete this->ptr_psMode2;
}

std::string NetworkFlow::print()
{
	string flow_str_print = "";
	StochasticModelFit themodel;

	/***************************************************************************
	 * Dummy-parser
	 **************************************************************************/

	/**
	 * Flow-level
	 */
	flow_str_print += "Flow" + std::to_string(this->flowId) + "> Duration:"
			+ std::to_string(this->getFlowDuration()) + ", Start-delay:"
			+ std::to_string(this->getFlowStartDelay()) + "s" + ", N.packets: "
			+ std::to_string(this->getNumberOfPackets());

	////////////////////////////////////////////////////////////////////////////
	/// Link-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Link[" + Protocol(this->getLinkProtocol()).str() + "]";

	////////////////////////////////////////////////////////////////////////////
	/// Network-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Network[" + Protocol(this->getNetworkProtocol()).str()
			+ "]";

	////////////////////////////////////////////////////////////////////////////
	/// Transport-layer protocol
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Transport["
			+ Protocol(this->getTransportProtocol()).str() + "]";

	// Application protocol
	flow_str_print += " Application["
			+ Protocol(this->getApplicationProtocol()).str() + "]";

	////////////////////////////////////////////////////////////////////////////
	/// Inter-deperture model
	////////////////////////////////////////////////////////////////////////////
	flow_str_print += " Inter-deperture["
			+ this->getInterDepertureTimeModel(0).strModelName() + "]";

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

	return (flow_str_print);
}

int NetworkFlow::randTranportPort()
{
	return (rand() % (MAX_TRANSPORT_PORT_NUMBER + 1));
}

unsigned int NetworkFlow::getFlowDsByte() const
{
	return this->flow_ds_byte;
}

void NetworkFlow::setFlowDsByte(unsigned int flowDsByte)
{
	//allowed range [0, 255]
	//Under Linux you need root privileges to set the DS byte to a value
	//larger than 160
	if (flowDsByte < 255)
		this->flow_ds_byte = flowDsByte;
	else
		this->flow_ds_byte = 255;
}

protocol NetworkFlow::getApplicationProtocol() const
{
	return this->application_protocol;
}

void NetworkFlow::setApplicationProtocol(protocol applicationProtocol)
{
	this->application_protocol = applicationProtocol;
}

double NetworkFlow::getFlowDuration() const
{
	return this->flow_duration;
}

void NetworkFlow::setFlowDuration(double flowDuration)
{
	this->flow_duration = flowDuration;
}

std::uint64_t NetworkFlow::getRandomSeed() const
{
	return (this->flow_random_seed);
}

void NetworkFlow::setRandomSeed(std::uint64_t seed)
{
	this->flow_random_seed = seed;
}

flow_termination NetworkFlow::getTerminationCriterion() const
{
	return (this->flow_termination_criterion);
}

void NetworkFlow::setTerminationCriterion(flow_termination criterion,
		double maxExtension)
{
	this->flow_termination_criterion = criterion;
	switch (criterion)
	{
	case termination_packet_count:
		this->flow_max_window_extension = std::numeric_limits<double>::infinity();
		break;
	case termination_compromise:
		this->flow_max_window_extension = std::max(1.0, maxExtension);
		break;
	default:
		this->flow_max_window_extension = 1.0;
	}
}

double NetworkFlow::getMaxWindowExtension() const
{
	return (this->flow_max_window_extension);
}

double NetworkFlow::getFlowStartDelay() const
{
	return this->flow_start_delay;
}

void NetworkFlow::setFlowStartDelay(double flowStartDelay)
{
	this->flow_start_delay = flowStartDelay;
}

protocol NetworkFlow::getLinkProtocol() const
{
	return this->link_protocol;
}

void NetworkFlow::setLinkProtocol(protocol linkProtocol)
{
	this->link_protocol = linkProtocol;
}

void NetworkFlow::setMacSrcAddr(const string& macSrc)
{
	this->mac_src = macSrc;
}

void NetworkFlow::setMacDstAddr(const string& macDst)
{
	this->mac_dst = macDst;
}

const string& NetworkFlow::getNetworkDstAddr() const
{
	return this->network_dst_addr;
}

void NetworkFlow::setNetworkDstAddr(const string& networkDstAddr)
{
	this->network_dst_addr = networkDstAddr;
}

int NetworkFlow::getNetworkHostListConter() const
{
	return this->network_hostList_conter;
}

void NetworkFlow::setNetworkHostListConter(int networkHostListConter)
{
	this->network_hostList_conter = networkHostListConter;
}

protocol NetworkFlow::getNetworkProtocol() const
{
	return this->network_protocol;
}

void NetworkFlow::setNetworkProtocol(protocol networkProtocol)
{
	this->network_protocol = networkProtocol;
}

const string& NetworkFlow::getNetworkSrcAddr() const
{
	return this->network_src_addr;
}

void NetworkFlow::setNetworkSrcAddr(const string& networkSrcAddr)
{
	this->network_src_addr = networkSrcAddr;
}

unsigned int NetworkFlow::getNetworkTtl() const
{
	return this->network_ttl;
}

void NetworkFlow::setNetworkTtl(unsigned int networkTtl)
{
	this->network_ttl = networkTtl;
}

unsigned long int NetworkFlow::getNumberOfKbytes() const
{
	return this->number_of_kbytes;
}

void NetworkFlow::setNumberOfKbytes(unsigned long int numberOfKbytes)
{
	this->number_of_kbytes = numberOfKbytes;
}

unsigned long int NetworkFlow::getNumberOfPackets() const
{
	return this->number_of_packets;
}

void NetworkFlow::setNumberOfPackets(unsigned long int numberOfPackets)
{
	this->number_of_packets = numberOfPackets;
}

unsigned int NetworkFlow::getTransportDstPort() const
{
	return this->transport_dst_port;
}

void NetworkFlow::setTransportDstPort(unsigned int transportDstPort)
{
	this->transport_dst_port = transportDstPort;
}

unsigned int NetworkFlow::getTransportSctpAssociationId() const
{
	return this->transport_sctp_association_id;
}

void NetworkFlow::setTransportSctpAssociationId(
		unsigned int transportSctpAssociationId)
{
	this->transport_sctp_association_id = transportSctpAssociationId;
}

unsigned int NetworkFlow::getTransportSctpMaxStreams() const
{
	return this->transport_sctp_max_streams;
}

void NetworkFlow::setTransportSctpMaxStreams(
		unsigned int transportSctpMaxStreams)
{
	this->transport_sctp_max_streams = transportSctpMaxStreams;
}

unsigned int NetworkFlow::getTransportSrcPort() const
{
	return this->transport_src_port;
}

void NetworkFlow::setTransportSrcPort(unsigned int transportSrcPort)
{
	this->transport_src_port = transportSrcPort;
}

protocol NetworkFlow::getTransportProtocol() const
{
	return this->transport_protocol;
}

void NetworkFlow::setTransportProtocol(protocol transportProtocol)
{
	this->transport_protocol = transportProtocol;
}

StochasticModelFit NetworkFlow::getInterDepertureTimeModel(
		unsigned int position)
{
	StochasticModelFit themodel;
	unsigned int i = 0;

	if (this->ptr_interArrivalModelList == NULL)
	{
		themodel.set(NO_MODEL, 0, 0, datum::inf, datum::inf);
		//ptr_interArrivalModelList->push_back(themodel);

		PLOG_ERROR << ERRORMSG_BAD_VALUE
							<< "Trying to get a StochasticModelFit,"
							<< "but no model was set."
							<< "NO_MODEL set as default";
	}
	else
	{
		list<StochasticModelFit>::iterator it;

		for (it = this->ptr_interArrivalModelList->begin();
				it != this->ptr_interArrivalModelList->end(); it++)
		{
			if (i == position)
			{

				themodel = *it;
				break;
			}
			i++;
		}
		if (position > i)
		{
			themodel = *it;
		}
	}

	return (themodel);

}

void NetworkFlow::setInterDepertureTimeModels(
		list<StochasticModelFit>* modelList)
{
	this->ptr_interArrivalModelList = modelList;
	//interDepertureTimeModel_counter = 0;
}

void NetworkFlow::setSessionTimesOnOff(vector<time_sec>* onTimesVec,
		vector<time_sec>* offTimesVec, vector<unsigned int>* pktCounter,
		vector<unsigned int>* fileSize)
{
	this->ptr_session_onTimes = onTimesVec;
	this->ptr_session_offTimes = offTimesVec;
	this->ptr_session_nPackets = pktCounter;
	this->ptr_session_nBytes = fileSize;
}

time_sec NetworkFlow::getSessionOnTime_next()
{
	this->sessionOnTimes_counter++;
	if (this->sessionOnTimes_counter >= this->ptr_session_onTimes->size())
	{
		this->sessionOnTimes_counter = 0;
	}
	return (this->ptr_session_onTimes->at(this->sessionOnTimes_counter));
}

time_sec NetworkFlow::getSessionOffTime_next()
{
	this->sessionOffTimes_counter++;
	if (this->sessionOffTimes_counter >= this->ptr_session_offTimes->size())
	{
		this->sessionOffTimes_counter = -1;
		return (.0);
	}
	return (this->ptr_session_offTimes->at(this->sessionOffTimes_counter));
}

uint NetworkFlow::getSessionOnTime_nPackets() const
{
	return (this->ptr_session_nPackets->at(this->sessionOnTimes_counter));
}

uint NetworkFlow::getSessionOnTime_nBytes() const
{
	return (this->ptr_session_nBytes->at(this->sessionOnTimes_counter));
}

StochasticModelFit NetworkFlow::getPacketSizeModelMode1(unsigned int position)
{
	StochasticModelFit themodel;
	unsigned int i = 0;

	if (this->ptr_psMode1 == NULL)
	{
		themodel.set(NO_MODEL, 0, 0, datum::inf, datum::inf);
		//ptr_psMode1->push_back(themodel);

		PLOG_ERROR << ERRORMSG_BAD_VALUE
							<< " Trying to get a StochasticModelFit, but no model was set. NO_MODEL set as default";
	}
	else
	{
		std::list<StochasticModelFit>::iterator it;

		for (it = this->ptr_psMode1->begin(); it != this->ptr_psMode1->end(); it++)
		{
			if (i == position)
			{

				themodel = *it;
				break;
			}
			i++;
		}
		if (position > i)
		{
			themodel = *it;
		}

	}

	return (themodel);
}

StochasticModelFit NetworkFlow::getPacketSizeModelMode2(unsigned int position)
{
	StochasticModelFit themodel;
	unsigned int i = 0;

	if (this->ptr_psMode2 == NULL)
	{
		themodel.set(NO_MODEL, 0, 0, datum::inf, datum::inf);
		//ptr_psMode2->push_back(themodel);

		PLOG_ERROR << ERRORMSG_BAD_VALUE
							<< " Trying to get a StochasticModelFit, but no model was set. NO_MODEL set as default";
	}
	else
	{
		std::list<StochasticModelFit>::iterator it;

		for (it = this->ptr_psMode2->begin(); it != this->ptr_psMode2->end(); it++)
		{
			if (i == position)
			{

				themodel = *it;
				break;
			}
			i++;
		}
		if (position > i)
		{
			themodel = *it;
		}

	}

	return (themodel);
}


void NetworkFlow::setPacketSizeModel(std::list<StochasticModelFit>* modelVet1,
		std::list<StochasticModelFit>* modelVet2, long int nkbytesMode1,
		long int nkbytesMode2, long int nPacketsMode1, long int nPacketsMode2)
{
	this->ptr_psMode1 = modelVet1;
	this->ptr_psMode2 = modelVet2;
	this->nkbytes_mode1 = nkbytesMode1;
	this->nkbytes_mode2 = nkbytesMode2;
	this->npacket_mode1 = nPacketsMode1;
	this->npackets_mode2 = nPacketsMode2;

}

long int NetworkFlow::getNkbytesMode1() const
{
	return this->nkbytes_mode1;
}

long int NetworkFlow::getNkbytesMode2() const
{
	return this->nkbytes_mode2;
}

long int NetworkFlow::getNpacketsMode1() const
{
	return this->npacket_mode1;
}

unsigned int NetworkFlow::getNumberOfInterdepertureTimeModels()
{
	if (this->ptr_interArrivalModelList != NULL)
	{
		return (this->ptr_interArrivalModelList->size());
	}
	else
	{
		return (0);
	}
}

//TODO test -> not tested
unsigned int NetworkFlow::getNumberOfPsMode1Models() const
{
	if (this->ptr_psMode1 != NULL)
	{
		return (this->ptr_psMode1->size());
	}
	else
	{
		return (0);
	}
}

//TODO test -> not tested
unsigned int NetworkFlow::getNumberOfPsMode2Models() const
{
	if (this->ptr_psMode2 != NULL)
	{
		return (this->ptr_psMode2->size());
	}
	else
	{
		return (0);
	}
}

long int NetworkFlow::getNpacketsMode2() const
{
	return this->npackets_mode2;
}

void NetworkFlow::setMacAddr(const string& macSrc, const string& macDst)
{
	this->mac_src = macSrc;
	this->mac_dst = macDst;
}

const string& NetworkFlow::getMacSrcAddr()
{
	return (this->mac_src);
}

const string& NetworkFlow::getMacDstAddr()
{
	return (this->mac_dst);
}

void NetworkFlow::resetCounters()
{
	this->sessionOnTimes_counter = 0;
	this->sessionOffTimes_counter = 0;
}

inline int NetworkFlow::getLocalIfIp(char* interface, char* ipaddr)
{
	struct ifaddrs *ifaddr, *ifa;
	int s;
	//int family, s;
	char host[NI_MAXHOST];

	if (getifaddrs(&ifaddr) == -1)
	{
		//perror("getifaddrs");
		//return (-1);
		PLOG_FATAL << ERRORMSG_GENERAL_IO_ERROR << "getifaddrs";
		exit(ERROR_GENERAL_IO_ERROR);
	}

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
	{

		if (ifa->ifa_addr == NULL)
			continue;

		s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host,
		NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

		if ((strcmp(ifa->ifa_name, "lo") != 0)
				&& (ifa->ifa_addr->sa_family == AF_INET))
		{
			if (s != 0)
			{
				//printf("getnameinfo() failed: %s\n", gai_strerror(s));
				//return (-2);
				PLOG_FATAL << ERRORMSG_GENERAL_IO_ERROR
									<< "getnameinfo() failed: "
									<< gai_strerror(s);
				exit(ERROR_GENERAL_IO_ERROR);
			}
			strcpy(interface, ifa->ifa_name);
			strcpy(ipaddr, host);
			break;
		}
	}

	freeifaddrs(ifaddr);
	return (0);
}

inline int NetworkFlow::getLocalIp(const char* interface, char* ipaddr)
{
	struct ifaddrs *ifaddr, *ifa;
	int s;
	//int family, s;
	char host[NI_MAXHOST];

	if (getifaddrs(&ifaddr) == -1)
	{
		PLOG_FATAL << ERRORMSG_GENERAL_IO_ERROR << "getifaddrs"
							<< "Check the ehternet interface:" << interface;
		exit(ERROR_GENERAL_IO_ERROR);
		//perror("getifaddrs");
		//return (-1);
	}

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
	{

		if (ifa->ifa_addr == NULL)
			continue;

		s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in), host,
		NI_MAXHOST, NULL, 0, NI_NUMERICHOST);

		if ((strcmp(ifa->ifa_name, interface) == 0)
				&& (ifa->ifa_addr->sa_family == AF_INET))
		{
			if (s != 0)
			{
				//printf("getnameinfo() failed: %s\n", gai_strerror(s));
				//return (-2);
				PLOG_FATAL << ERRORMSG_GENERAL_IO_ERROR
									<< "getnameinfo() failed: "
									<< gai_strerror(s)
									<< "Check the ehternet interface:"
									<< interface;
				exit(ERROR_GENERAL_IO_ERROR);
			}

			strcpy(ipaddr, host);
			break;
		}
	}

	freeifaddrs(ifaddr);
	return (0);
}

// DEBUG
void NetworkFlow::printModels()
{
	for (list<StochasticModelFit>::iterator it =
			this->ptr_interArrivalModelList->begin();
			it != this->ptr_interArrivalModelList->end(); it++)
	{
		it->print();
	}
}

vector<time_sec> *NetworkFlow::getSessionOnVector()
{
	return (this->ptr_session_onTimes);
}

vector<time_sec> *NetworkFlow::getSessionOffVector()
{
	return (this->ptr_session_offTimes);
}

vector<uint>* NetworkFlow::getSessionOnPacketsVector()
{
	return (this->ptr_session_nPackets);
}

vector<uint>* NetworkFlow::getSessionOnBytesVector()
{
	return (this->ptr_session_nBytes);
}

uint NetworkFlow::getFlowId() const
{
	return this->flowId;
}

void NetworkFlow::setFlowId(uint flowId)
{
	this->flowId = flowId;
}

} // namespace core
} // namespace simitar
