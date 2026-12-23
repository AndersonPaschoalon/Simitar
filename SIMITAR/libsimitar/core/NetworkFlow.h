/*
 * NetworkFlow.h
 *
 *  Created on: 15 de set de 2016
 *      Author: apaschoalon
 */

#ifndef NETWORKFLOW_H_
#define NETWORKFLOW_H_

//#define _GNU_SOURCE
//external libraries
// default
#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <cstdlib>
#include <cstdint>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <thread>
#include <unistd.h>
#include <pthread.h>
#include <mutex>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <ifaddrs.h>

//local includes
#include "core/Defines.h"
#include "core/Protocol.h"
#include "statistics/StochasticModelFit.h"
#include "utils/RegressionTests.h"
#include "utils/cfunctions.h"
#include "utils/SimitarWorkspace.h"

//namespaces
using std::string;
using std::cout;
using std::cin;
using std::endl;
using std::cerr;
using std::list;
using std::vector;
using std::thread;

namespace simitar
{
namespace core
{
using statistics::StochasticModelFit;

/**
 * @brief Abstract base class of a network flow of the Compact Trace Descriptor.
 *
 * Stores the flow-level options (start delay, duration, number of packets
 * and kbytes), the protocol stack (link, network, transport and application
 * layers) and the stochastic models (inter-departure times, ON/OFF session
 * times and packet sizes) of one flow. Each traffic generation engine
 * (dummy, libtins, Iperf, D-ITG) derives from it and implements the
 * generation methods.
 */
class NetworkFlow
{
public:

	/**
	 * @brief Default constructor.
	 * Sets the time scale to seconds, IPv4/UDP over Ethernet with TTL 64,
	 * the timeout termination criterion, and every counter, address and model
	 * pointer to zero, empty or NULL.
	 */
	NetworkFlow();

	/**
	 * @brief Destructor. Frees the model lists and the session vectors owned
	 * by the flow.
	 */
	virtual ~NetworkFlow();

	/**
	 * @brief Starts the generation of this flow in a new thread.
	 *
	 * @param netInterface name of the network interface used to send the traffic
	 * @return the thread that runs the flow
	 */
	virtual std::thread flowThread(const std::string& netInterface) = 0;

	/**
	 * @brief Runs the server side (receiver) of the traffic generation engine,
	 * when the engine needs one.
	 *
	 * @param netInterface name of the network interface used by the server
	 * @return 0 on success
	 */
	virtual int server(const std::string& netInterface) = 0;

	/**
	 * @brief Sets the time scale of the flow times (seconds or milliseconds),
	 * that is, the time scale of the Compact Trace Descriptor.
	 *
	 * @param theTimeScale time scale of the descriptor
	 */
	void setTimeScale(time_scale theTimeScale);

	/**
	 * @brief Returns the factor that converts the flow times to seconds.
	 * Times in the time scale of the descriptor must be divided by this factor
	 * to obtain seconds. Exits with an error on an invalid time scale.
	 *
	 * @return 1.0 for seconds, 1000.0 for milliseconds
	 */
	double timeScaleFactor();

	/**
	 * @brief Generates the traffic of one ON period (session) of the flow.
	 *
	 * @param flowId identifier of the flow
	 * @param onTime duration of the ON period, in the time scale of the descriptor
	 * @param npackets number of packets of the ON period
	 * @param nbytes number of bytes of the ON period
	 * @param netInterface name of the network interface used to send the traffic
	 */
	virtual void flowGenerate(const counter& flowId, const time_sec& onTime,
			const uint& npackets, const uint& nbytes,
			const string& netInterface) = 0;

	/**
	 * @brief Resets the counters of the session ON and OFF times, so that
	 * getSessionOnTime_next() and getSessionOffTime_next() start again from
	 * the beginning of their vectors.
	 */
	void resetCounters();

	///
	///Return the next IP address form the destination-hosts file
	///@return
	///
	//string getHostIP();

	///
	///returns a random transport port number
	///@return
	///
	int randTranportPort();
	/**
	 * @return the application-layer protocol of the flow
	 */
	protocol getApplicationProtocol() const;
	/**
	 * @param applicationProtocol application-layer protocol of the flow
	 */
	void setApplicationProtocol(protocol applicationProtocol);
	/**
	 * @return the DS (Differentiated Services) byte of the flow
	 */
	uint getFlowDsByte() const;
	/**
	 * @brief Sets the DS (Differentiated Services) byte of the flow.
	 * Values larger than 255 are clamped to 255.
	 *
	 * @param flowDsByte DS byte, in the range [0, 255]
	 */
	void setFlowDsByte(uint flowDsByte);
	/**
	 * @return the duration of the flow, in the time scale of the descriptor
	 */
	double getFlowDuration() const;
	/**
	 * @param flowDuration duration of the flow (time between its first and
	 * last packet), in the time scale of the descriptor
	 */
	void setFlowDuration(time_sec flowDuration);
	/**
	 * @return the start delay of the flow, in the time scale of the descriptor
	 */
	double getFlowStartDelay() const;
	/**
	 * @param flowStartDelay time between the start of the trace and the first
	 * packet of the flow, in the time scale of the descriptor
	 */
	void setFlowStartDelay(time_sec flowStartDelay);

	/**
	 * Seed of the flow's pseudo-random engine, used by the generators that
	 * draw values from the stochastic models (e.g. TinsFlow).
	 */
	std::uint64_t getRandomSeed() const;
	/**
	 * @brief Sets the seed of the flow's pseudo-random engine.
	 *
	 * @param seed seed of the flow
	 */
	void setRandomSeed(std::uint64_t seed);

	/**
	 * @brief Sets what ends an ON period (see flow_termination) and the
	 * corresponding window extension limit: infinity for the packet-count
	 * criterion, max(1, maxExtension) for the compromise criterion, and 1
	 * otherwise.
	 *
	 * @param criterion the termination criterion
	 * @param maxExtension the limit k of termination_compromise (>= 1);
	 * ignored by the other criteria
	 */
	void setTerminationCriterion(flow_termination criterion,
			double maxExtension = DEFAULT_MAX_WINDOW_EXTENSION);

	/**
	 * @return the window extension limit k of the termination criterion:
	 * 1 (timeout), the given k (compromise), or infinity (packet-count)
	 */
	double getMaxWindowExtension() const;

	/**
	 * @return the link-layer protocol of the flow
	 */
	protocol getLinkProtocol() const;
	/**
	 * @param linkProtocol link-layer protocol of the flow
	 */
	void setLinkProtocol(protocol linkProtocol);
	/**
	 * @brief Sets the source and destination MAC addresses of the flow.
	 *
	 * @param macSrc source MAC address
	 * @param macDst destination MAC address
	 */
	void setMacAddr(const string& macSrc, const string& macDst);
	/**
	 * @param macDst destination MAC address of the flow
	 */
	void setMacDstAddr(const string& macDst);
	/**
	 * @return the source MAC address of the flow
	 */
	const string& getMacSrcAddr();
	/**
	 * @return the destination MAC address of the flow
	 */
	const string& getMacDstAddr();

	/**
	 * @return the destination network (IP) address of the flow
	 */
	const string& getNetworkDstAddr() const;
	/**
	 * @param networkDstAddr destination network (IP) address of the flow
	 */
	void setNetworkDstAddr(const string& networkDstAddr);
	/**
	 * @return the network-layer protocol of the flow
	 */
	protocol getNetworkProtocol() const;
	/**
	 * @param networkProtocol network-layer protocol of the flow
	 */
	void setNetworkProtocol(protocol networkProtocol);
	/**
	 * @return the source network (IP) address of the flow
	 */
	const string& getNetworkSrcAddr() const;
	/**
	 * @param networkSrcAddr source network (IP) address of the flow
	 */
	void setNetworkSrcAddr(const string& networkSrcAddr);
	/**
	 * @return the IP time-to-live of the flow
	 */
	uint getNetworkTtl() const;
	/**
	 * @param networkTtl IP time-to-live of the flow
	 */
	void setNetworkTtl(uint networkTtl);
	/**
	 * @return the number of kbytes (bytes/1024) of the flow
	 */
	unsigned long int getNumberOfKbytes() const;
	/**
	 * @param numberOfKbytes number of kbytes (bytes/1024) of the flow
	 */
	void setNumberOfKbytes(unsigned long int numberOfKbytes);
	/**
	 * @return the number of packets of the flow
	 */
	unsigned long int getNumberOfPackets() const;
	/**
	 * @param numberOfPackets number of packets of the flow
	 */
	void setNumberOfPackets(unsigned long int numberOfPackets);

	/**
	 * @return the transport-layer destination port of the flow
	 */
	uint getTransportDstPort() const;
	/**
	 * @param transportDstPort transport-layer destination port of the flow
	 */
	void setTransportDstPort(uint transportDstPort);
	/**
	 * @return the SCTP association identifier of the flow
	 */
	uint getTransportSctpAssociationId() const;
	/**
	 * @return the SCTP maximum number of streams of the flow
	 */
	uint getTransportSctpMaxStreams() const;
	/**
	 * @return the transport-layer source port of the flow
	 */
	uint getTransportSrcPort() const;
	/**
	 * @param transportSrcPort transport-layer source port of the flow
	 */
	void setTransportSrcPort(uint transportSrcPort);
	/**
	 * @return the transport-layer protocol of the flow
	 */
	protocol getTransportProtocol() const;
	/**
	 * @param transportProtocol transport-layer protocol of the flow
	 */
	void setTransportProtocol(protocol transportProtocol);

	/**
	 * @brief Sets the list of stochastic models fitted to the inter-departure
	 * (inter-packet) times of the flow, ordered from the best to the worst
	 * according to the information criterion. The flow takes ownership of
	 * the list and deletes it in the destructor.
	 *
	 * @param modelList list of fitted models
	 */
	void setInterDepertureTimeModels(list<StochasticModelFit>* modelList);
//	StochasticModelFit getInterDepertureTimeModel_next();
	/**
	 * @brief Returns an inter-departure time model of the flow.
	 * If no model list was set, logs an error and returns a NO_MODEL fit.
	 *
	 * @param position index of the model in the list (0 is the best model);
	 * it should be smaller than getNumberOfInterdepertureTimeModels()
	 * @return the model at the given position
	 */
	StochasticModelFit getInterDepertureTimeModel(uint position);
	/**
	 * @return the number of inter-departure time models, or 0 if no list
	 * was set
	 */
	uint getNumberOfInterdepertureTimeModels();

	//void setInterFileTimeModel(list<StochasticModelFit>* modelList);
	//StochasticModelFit getInterFileTimeModel_next();
	//time_sec getInterFileTime();
	//uint getNumberOfInterfileTimeModels();

//	void setSessionTimesOnOff(vector<time_sec>* onTimesVec,
//			vector<time_sec>* offTimesVec);
	/**
	 * @brief Sets the session (ON/OFF) vectors of the flow. The flow takes
	 * ownership of the vectors and deletes them in the destructor.
	 *
	 * @param onTimesVec durations of the ON periods, in the time scale of the
	 * descriptor
	 * @param offTimesVec durations of the OFF periods, in the time scale of
	 * the descriptor (one element less than onTimesVec)
	 * @param pktCounter number of packets of each ON period
	 * @param fileSize number of bytes of each ON period
	 */
	void setSessionTimesOnOff(vector<time_sec>* onTimesVec,
			vector<time_sec>* offTimesVec, vector<uint>* pktCounter,
			vector<uint>* fileSize);

	/**
	 * @brief Returns ON times of the traffic bursts sessions.
	 * Returns ON times of the traffic bursts sessions in a sequential order.
	 * When the available session ON values are over, it reset its counters,
	 * and starts to return the first value.
	 *
	 * @return ON times of the traffic bursts sessions
	 */
	time_sec getSessionOnTime_next();

	/**
	 * @brief Returns OFF times of the traffic bursts sessions.
	 * Returns OFF times of the traffic bursts sessions in a sequential order.
	 * When the available session ON values are over, since the size of this
	 * vector is (n-1), where n is the size of the Session On times vector,
	 * it returns 0. Then, it starts sending the first values again. It is
	 * implemented in that way, to be possible in a loop  to easely know when
	 * the Session values are.
	 * Example of usage: prints all on off times:
	 * time_sec off_time;
	 * for(;;){
	 *     std::cout << "on: " << getSessionOnTime_next()  << std::endl;
	 *     off_time = getSessionOffTime_next;
	 *     if(off_time == 0)
	 *         break;
	 *     else
	 *   	   std::cout << "off: " << off_time << endl;
	 * }
	 *
	 * @return OFF times of the traffic bursts sessions
	 */
	time_sec getSessionOffTime_next();

	/**
	 * @brief Returns number of packets of the current session refereed by the
	 * last call of getSessionOnTime_next.
	 * Example of usage: prints all on off times, and number of packets:
	 * time_sec off_time;
	 * for(;;){
	 *     std::cout << "on: " << getSessionOnTime_next() ;
	 *     std::cout << ", npkts:" << getSessionOnTime_nPackets << std::endl;
	 *     off_time = getSessionOffTime_next;
	 *     if(off_time == 0)
	 *         break;
	 *     else
	 *   	   std::cout << "off: " << off_time << endl;
	 * }
	 *
	 * @return Number of packets of the current session
	 */
	uint getSessionOnTime_nPackets() const;

	/**
	 * @brief Returns number of bytes of the current session refereed by the
	 * last call of getSessionOnTime_next.
	 * Example of usage: prints all on off times, and number of packets:
	 * time_sec off_time;
	 * for(;;){
	 *     std::cout << "on: " << getSessionOnTime_next() ;
	 *     std::cout << ", nbytes:" << getSessionOnTime_nBytes << std::endl;
	 *     off_time = getSessionOffTime_next;
	 *     if(off_time == 0)
	 *         break;
	 *     else
	 *   	   std::cout << "off: " << off_time << endl;
	 * }
	 *
	 * @return Number of bytes of the current session
	 */
	uint getSessionOnTime_nBytes() const;

	/**
	 * @return the durations of the ON periods, in the time scale of the
	 * descriptor
	 */
	vector<time_sec>* getSessionOnVector();
	/**
	 * @return the durations of the OFF periods, in the time scale of the
	 * descriptor
	 */
	vector<time_sec>* getSessionOffVector();
	/**
	 * @return the number of packets of each ON period
	 */
	vector<uint>* getSessionOnPacketsVector();
	/**
	 * @return the number of bytes of each ON period
	 */
	vector<uint>* getSessionOnBytesVector();

//	StochasticModelFit getPacketSizeModelMode1_next();
//	StochasticModelFit getPacketSizeModelMode2_next();
	/**
	 * @brief Returns a packet-size model of the first mode (packets smaller
	 * than PACKET_SIZE_MODE_CUT_VALUE bytes). If no model list was set, logs
	 * an error and returns a NO_MODEL fit.
	 *
	 * @param i index of the model in the list (0 is the best model); it
	 * should be smaller than getNumberOfPsMode1Models()
	 * @return the model at the given position
	 */
	StochasticModelFit getPacketSizeModelMode1(uint i);
	/**
	 * @brief Returns a packet-size model of the second mode (packets larger
	 * than PACKET_SIZE_MODE_CUT_VALUE bytes). If no model list was set, logs
	 * an error and returns a NO_MODEL fit.
	 *
	 * @param i index of the model in the list (0 is the best model); it
	 * should be smaller than getNumberOfPsMode2Models()
	 * @return the model at the given position
	 */
	StochasticModelFit getPacketSizeModelMode2(uint i);

	/**
	 * @brief Sets the packet-size models and counters of both modes. The flow
	 * takes ownership of the model lists and deletes them in the destructor.
	 *
	 * @param modelList1 models fitted to the packet sizes of the first mode
	 * @param modelList2 models fitted to the packet sizes of the second mode
	 * @param nkbytesMode1 number of kbytes (bytes/1024) of the first mode
	 * @param nkbytesMode2 number of kbytes (bytes/1024) of the second mode
	 * @param nPacketsMode1 number of packets of the first mode
	 * @param nPacketsMode2 number of packets of the second mode
	 */
	void setPacketSizeModel(list<StochasticModelFit>* modelList1,
			list<StochasticModelFit>* modelList2, long int nkbytesMode1,
			long int nkbytesMode2, long int nPacketsMode1,
			long int nPacketsMode2);
	/**
	 * @return the number of kbytes (bytes/1024) of the first packet-size mode
	 */
	long int getNkbytesMode1() const;
	/**
	 * @return the number of kbytes (bytes/1024) of the second packet-size mode
	 */
	long int getNkbytesMode2() const;
	/**
	 * @return the number of packets of the first packet-size mode
	 */
	long int getNpacketsMode1() const;
	/**
	 * @return the number of packets of the second packet-size mode
	 */
	long int getNpacketsMode2() const;

	/**
	 * @return the number of packet-size models of the second mode, or 0 if no
	 * list was set
	 */
	uint getNumberOfPsMode2Models() const;
	/**
	 * @return the number of packet-size models of the first mode, or 0 if no
	 * list was set
	 */
	uint getNumberOfPsMode1Models() const;

	/**
	 * @return the identifier of the flow
	 */
	uint getFlowId() const;

	/**
	 * @param flowId identifier of the flow
	 */
	void setFlowId(uint flowId);

private:

	// Gets the name and IPv4 address of the first non-loopback interface.
	inline int getLocalIfIp(char* interface, char* ipaddr);

	// Gets the IPv4 address of the given interface.
	inline int getLocalIp(const char* interface, char* ipaddr);

	// Prints and returns a one-line summary of the flow.
	std::string print();

	/**
	 * What ends an ON period (see flow_termination); used by the generators
	 * that draw from the stochastic models (e.g. TinsFlow).
	 * @param criterion the termination criterion
	 * @param maxExtension the limit k of termination_compromise (>= 1);
	 * ignored by the other criteria, whose k is 1 or infinity
	 */
	flow_termination getTerminationCriterion() const;

	// Sets the source MAC address.
	void setMacSrcAddr(const string& macSrc);

	// Returns the counter of the destination-host list.
	int getNetworkHostListConter() const;

	// Sets the counter of the destination-host list.
	void setNetworkHostListConter(int networkHostListConter);

	// Sets the SCTP association identifier.
	void setTransportSctpAssociationId(uint transportSctpAssociationId);

	// Sets the SCTP maximum number of streams.
	void setTransportSctpMaxStreams(uint transportSctpMaxStreams);

	//DEBUG
	void printModels();

	////////////////////////////////////////////////////////////////////////////
	/// Flow-level settings
	////////////////////////////////////////////////////////////////////////////

	time_scale flow_time_scale;
	//sleep_method flow_sleep_method;

	////////////////////////////////////////////////////////////////////////////
	/// Flow-level options
	////////////////////////////////////////////////////////////////////////////

	time_sec flow_duration;
	time_sec flow_start_delay;
	std::uint64_t flow_random_seed;
	flow_termination flow_termination_criterion;
	double flow_max_window_extension;
	uint flow_ds_byte;
	unsigned long int number_of_packets;
	unsigned long int number_of_kbytes;
	uint flowId;

	////////////////////////////////////////////////////////////////////////////
	/// Protocol stack options
	////////////////////////////////////////////////////////////////////////////

	/// L2: Link Layer
	protocol link_protocol;
	string mac_src;
	string mac_dst;

	/// L3: Network Layer
	uint network_ttl;
	protocol network_protocol;
	string network_dst_addr;
	string network_src_addr;
	int network_hostList_conter;

	///L4: Transport Layer
	uint transport_dst_port;
	uint transport_src_port;
	protocol transport_protocol;
	uint transport_sctp_association_id;
	uint transport_sctp_max_streams;

	/// L5: Application Layer
	protocol application_protocol;

	////////////////////////////////////////////////////////////////////////////
	/// Interperture time
	////////////////////////////////////////////////////////////////////////////

	/// Interarrival
	list<StochasticModelFit>* ptr_interArrivalModelList; //file interdeperture time
	//counter interDepertureTimeModel_counter = 0; //counter of for model get method
	/// Session on/off

	////////////////////////////////////////////////////////////////////////////
	/// Session model
	////////////////////////////////////////////////////////////////////////////
	vector<time_sec>* ptr_session_onTimes;
	vector<time_sec>* ptr_session_offTimes;
	vector<uint>* ptr_session_nPackets;
	vector<uint>* ptr_session_nBytes;
	//counter sessionOnTimes_counter = 0;
	counter sessionOnTimes_counter = -1;
	counter sessionOffTimes_counter = 0;

	////////////////////////////////////////////////////////////////////////////
	///Packet Size Model
	////////////////////////////////////////////////////////////////////////////

	list<StochasticModelFit>* ptr_psMode1;
	list<StochasticModelFit>* ptr_psMode2;
	long int nkbytes_mode1;
	long int nkbytes_mode2;
	long int npacket_mode1;
	long int npackets_mode2;
	//counter packetSizeModel1_counter;
	//counter packetSizeModel2_counter;

};

} // namespace core
} // namespace simitar

#endif /* NETWORKFLOW_H_ */
