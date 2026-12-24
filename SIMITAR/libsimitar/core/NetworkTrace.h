/*
 * NetworkTrace.h
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#ifndef NETWORKTRACE_H_
#define NETWORKTRACE_H_

//external libs
//#include <cstring>
#include <string.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>
#include <errno.h>
#include <unistd.h>

//#include <rapidxml/rapidxml.hpp>
//#include <rapidxml/rapidxml_print.hpp>
//#include <rapidxml/rapidxml_iterators.hpp>
//#include <rapidxml/rapidxml_utils.hpp>
#include "rapidxml-1.13/rapidxml.hpp"
#include "rapidxml-1.13/rapidxml_utils.hpp"
#include "rapidxml-1.13/rapidxml_print.hpp"
//#include "rapidxml-1.13/rapidxml_iterators.hpp"

using namespace rapidxml;
using std::string;
using std::cout;
using std::cerr;
using std::clog;
using std::cin;
using std::endl;
using std::vector;

//local libs
#include "utils/SimitarWorkspace.h"
#include "utils/CsvFile.h"
#include "core/NetworkFlow.h"
#include "flows/NetworkFlowFactory.h"
#include "core/Protocol.h"
#include "core/Defines.h"
#include "utils/cfunctions.h"
#include "utils/RegressionTests.h"

namespace simitar
{
namespace core
{

//namespaces

/**
 * @brief Network trace described by a Compact Trace Descriptor.
 *
 * Holds the trace information (name, capture date, commentaries) and the
 * list of its network flows. It reads and writes the Compact Trace
 * Descriptor XML file and runs the generation of all flows, one thread per
 * flow.
 */
class NetworkTrace
{
public:

	/**
	 * Default constructor. Creates an empty trace, with no flows.
	 */
	NetworkTrace();

	/**
	 * Contructor, autoset from a file
	 */
	NetworkTrace(const string& fileName, const string& trafficGenEngine);

	//NetworkTrace(const string& fileName);

	/**
	 * Destructor. Free any stored memory
	 */
	virtual ~NetworkTrace();

	/**
	 * TODO: this method should be private. I just have to pass a pointer
	 * to the database interface, and the experiment name. The object
	 * DataProcessor should be hide and instantiated by the NetworkTrace
	 * overloaded constructor:
	 * => NetworkTrace(string experimentName, DatabaseInterface db)
	 * -----
	 * This method take as input a network flow object, make a copy by
	 * value of this data structure, and store in the flow list.
	 */
	int pushback_Netflow(NetworkFlow* netFlow);

	/**
	 * Writes the trace and all its flows to a Compact Trace Descriptor XML
	 * file.
	 *
	 * @param fileName name of the output file
	 * @return 0 on success
	 */
	int writeToFile(const string& fileName) const;

	/**
	 * call wirteToFile, but uses getInfoTracename() for the file name.
	 *
	 */
	int writeToFile(void) const;

	//##########################################################################
	//Getters and Setters
	//##########################################################################

	/**
	 * @param infoCaptureDate capture date of the trace
	 */
	void setInfoCaptureDate(const string& infoCaptureDate);

	/**
	 * @param infoCommentaries commentaries about the trace
	 */
	void setInfoCommentaries(const string& infoCommentaries);

	/**
	 * @param infoTracename name of the trace
	 */
	void setInfoTracename(const std::string& infoTracename);

	/**
	 * Generates the traffic of the trace: starts one thread per flow
	 * (NetworkFlow::flowThread()) and waits for all of them to finish.
	 *
	 * @param networkInterface name of the network interface used to send the
	 * traffic
	 * @return 0 when all flows have finished
	 */
	int exec(const std::string&  networkInterface);

	/**
	 * Derive one seed per flow from a base seed, so that a generation can be
	 * reproduced (same Compact Trace Descriptor and same base seed).
	 * @param seed base seed
	 */
	void setRandomSeed(std::uint64_t seed);

	/**
	 * Set what ends the ON periods of every flow (see flow_termination).
	 * @param criterion the termination criterion
	 * @param maxExtension the limit k of termination_compromise (>= 1)
	 */
	void setTerminationCriterion(flow_termination criterion,
			double maxExtension = DEFAULT_MAX_WINDOW_EXTENSION);

	/**
	 * Runs the server side of the traffic generation engine, through the
	 * server() method of the first flow.
	 *
	 * @param networkInterface name of the network interface used by the
	 * server
	 */
	void server(const std::string&  networkInterface);

	/**
	 *
	 * @param trafficGenEngine
	 */
	//void setTrafficGenEngine(const string& trafficGenEngine)
	//{
	//	m_trafficGenEngine = trafficGenEngine;
	//}

	/**
	 * Sets a list of IP and MAC addresses provided in a file filename as
	 * destinations of all flows in the NetworkTrace, and the local IP
	 * as source IP. The local IP is defined based on the local Ethernet
	 * interface provided as argument. If the interface is not specified,
	 * it uses the first Ethernet interface active.
	 * @param filename
	 * @param etherInterface local interfaces names, as provided by `ifconfig` command
	 * @param set_mac true sets the MAC destination addrs, false do not
	 */
	void clientServerIps(const char* filename, const char* etherInterface = "",
			bool set_mac = false);

	/**
	 * Sets a list of IP and MAC addresses provided as string as
	 * destinations of all flows in the NetworkTrace, and the local IP
	 * as source IP. The local IP is defined based on the local Ethernet
	 * interface provided as argument. If the interface is not specified,
	 * it uses the first Ethernet interface active.
	 * @param serverIpAddr
	 * @param etherInterface
	 */
	void clientServerIps(const char* serverIpAddr, const char* serverMacAddr,
			const char* etherInterface = "");

	//void setFileIpMac(const char* filename, const char* localhost, bool set_mac);

	/**
	 * Run regression tests of this class.
	 */
	void regression_tests();

private:

	/**
	 *
	 */
	//NetworkFlow* netFlow;
	vector<NetworkFlow*> networkFlow;

	/**
	 * Returns a string information about the class
	 */
	const string toString() const;

	/**
	 * Returns the capture date of the trace.
	 */
	const string& getInfoCaptureDate() const;

	/**
	 * Returns the capture interface of the trace (not stored in the CTD).
	 */
	const string& getInfoCaptureInterface() const;

	/**
	 * Sets the capture interface of the trace (not stored in the CTD).
	 */
	void setInfoCaptureInterface(const string& infoCaptureInterface);

	/**
	 * Returns the commentaries about the trace.
	 */
	const string& getInfoCommentaries() const;

	/**
	 * Returns the name of the trace.
	 */
	const string& getInfoTracename() const;

	/**
	 * Returns the number of flows of the trace.
	 */
	long int getNumberOfFlows() const;

	/**
	 * Sets a list of IP and MAC addresses provided in a file filename as
	 * destinations of all flows in the NetworkTrace.
	 *
	 * @param filename
	 */
	void setFileIpMac(const char* filename, const char* localhost,
			bool set_mac);

	//atributes
	//std::string m_trafficGenEngine;
	std::string info_captureInterface;
	std::string info_tracename;
	std::string info_captureDate;
	std::string info_commentaries;

	//constants
	static const char * LABEL_TRACE;
	static const char * LABEL_TRACE_NAME;
	static const char * LABEL_TRAFFIC_ENGINE;
	static const char * LABEL_CAPTURE_DATE;
	static const char * LABEL_COMMENTARIES;
	static const char * LABEL_NUMBER_OF_FLOWS;
	static const char * LABEL_FLOW;
	static const char * LABEL_FLOW_ID;
	static const char * LABEL_FLOW_START_DELAY;
	static const char * LABEL_FLOW_DURATION;
	static const char * LABEL_FLOW_DS_BYTE;
	static const char * LABEL_FLOW_NUMBER_KBYTES;
	static const char * LABEL_FLOW_NUMBER_PACKETS;
	static const char * LABEL_LINK_LAYER;
	static const char * LABEL_MAC_SRC;
	static const char * LABEL_MAC_DST;
	static const char * LABEL_NETWORK_LAYER;
	static const char * LABEL_TTL;
	static const char * LABEL_SRC_IP;
	static const char * LABEL_DST_IP;
	static const char * LABEL_TRANSPORT_LAYER;
	static const char * LABEL_SRCPORT;
	static const char * LABEL_DSTPORT;
	static const char * LABEL_SCTP_ASSOCIATION_ID;
	static const char * LABEL_SCTP_MAX_STREAMS;
	static const char * LABEL_APPLICATION_LAYER;
	static const char * LABEL_INTERPACKETTIMES;
	static const char * LABEL_INTERARRIVAL;
	static const char * LABEL_INTERFILE;
	static const char * LABEL_INTERSESSION;
	static const char * LABEL_SESSION;
	static const char * LABEL_SESSION_ON;
	static const char * LABEL_SESSION_OFF;
	static const char * LABEL_SESSION_NPACKETS;
	static const char * LABEL_SESSION_NBYTES;
	static const char * LABEL_PACKETSIZES;
	static const char * LABEL_PSMODE1;
	static const char * LABEL_PSMODE2;
	static const char * LABEL_STOCHASTIC_MODEL;
	static const char * LABEL_STOCHASTIC_MODEL_NAME;
	static const char * LABEL_PARAM1;
	static const char * LABEL_PARAM2;
	static const char * LABEL_AIC;
	static const char * LABEL_BIC;
	static const char * LABEL_NPACKETS;
	static const char * LABEL_NKBYTES;
	// TODO Tiny Flow Object
	static const char * TAG_TINY_FLOW;
	static const char * PROP_TINYFLOW_PROTOCOL_LINK_LAYER;
	static const char * PROP_TINYFLOW_PROTOCOL_NETWORK_LAYER;
	static const char * PROP_TINYFLOW_NETWORK_ADDRESS_DESTINATION;
	static const char * PROP_TINYFLOW_NETWORK_ADDRESS_SOURCE;
	static const char * PROP_TINYFLOW_PROTOCOL_TRANSPORT;
	static const char * PROP_TINYFLOW_THROUGHPUT;
	static const char * PROP_TINYFLOW_NUMBER_OF_PACKETS_MODE1;
	static const char * PROP_TINYFLOW_NUMBER_OF_PACKETS_MODE2;
	static const char * PROP_TINYFLOW_AVERAGE_PACKET_SIZE_MODE1;
	static const char * PROP_TINYFLOW_AVERAGE_PACKET_SIZE_MODE2;

	// Reads, in turn, the destination IP and MAC addresses of a file with one
	// "ip,mac" pair per line ("-" for no MAC): counter is the line to read,
	// from 0, and advances, wrapping around at the end of the file. Returns 0,
	// or -1 when the file is missing or empty (127.0.0.1 and no MAC).
	int getDstIpMac(uint& counter, const std::string& filename,
			std::string& ipAddr, std::string& macAddr);
	// Gets the name and IPv4 address of the first non-loopback interface.
	inline int getLocalIfIp(char* interface, char* ipaddr);
	// Gets the IPv4 address of the given interface.
	inline int getLocalIp(const char* interface, char* ipaddr);

	// tests

	bool test_readWrite2XML();
	// Test: the session vectors of each flow have consistent sizes.
	bool test_OnOffSizes();
	// Test: sets IP and MAC addresses from a file and writes the trace.
	bool test_setFileIpMac();
	// Test: reads the local interface and IP address.
	bool test_getLocalIp();
	// Test: reads the destination addresses of a file in turn.
	bool test_getDstIpMac();
};

} // namespace core
} // namespace simitar

#endif /* NETWORKTRACE_H_ */
