/*
 * IperfFlow.h
 *
 *  Created on: 13 de set de 2017
 *      Author: anderson
 */

#ifndef IPERFFLOW_H_
#define IPERFFLOW_H_

#include "flows/DummyFlow.h"

namespace simitar
{
namespace flows
{

/**
 * @brief Quantity that ends a transmission of Iperf. Not used by the code.
 */
typedef enum
{
	bits, on_time, packets
} enum_transmission_type;

/**
 * @brief Engine that runs the Iperf (version 2) client once per ON period.
 *
 * TCP flows are sent at the bit rate of the period; UDP flows at its packet
 * rate, with datagrams of its mean size. Use descriptors in seconds (.sec).
 */
class IperfFlow: public DummyFlow
{
public:
	/**
	 * Build the engine, with the time scale of the descriptor in seconds.
	 */
	IperfFlow();

	/**
	 * Destructor. It does nothing.
	 */
	virtual ~IperfFlow();

	/**
	 * Server mode: run an Iperf TCP server and an Iperf UDP server, each in
	 * its own thread, and wait for them.
	 * @param netInterface network interface (unused).
	 * @return 0, when both servers have exited.
	 */
	int server(const std::string& netInterface);

	/**
	 * Run the Iperf client for one ON period, and wait for it to finish.
	 * Nothing is sent if npackets is 0. The period ends at its duration, or,
	 * with a window extension limit k other than 1, after its bytes (stopped
	 * by timeout(1) at k times its duration when k is finite).
	 * @param flowId identifier of the flow, used in the log.
	 * @param onTime duration of the ON period, in seconds (the descriptor
	 * must be in seconds, .sec).
	 * @param npackets number of packets of the ON period.
	 * @param nbytes number of bytes of the ON period, counting whole frames.
	 * @param netInterface network interface of the generator.
	 */
	void flowGenerate(const counter& flowId, const time_sec& onTime,
			const uint& npackets, const uint& nbytes,
			const string& netInterface);

private:

	// header sizes, in bytes, subtracted from the frame sizes of the descriptor
	static constexpr unsigned int ETHERNET_HEADER = 14;
	static constexpr unsigned int IPV4_HEADER = 20;
	static constexpr unsigned int IPV6_HEADER = 40;
	static constexpr unsigned int UDP_HEADER = 8;
	static constexpr unsigned int TCP_HEADER = 20;
	// smallest payload given to --len: Iperf writes its own header in it
	static constexpr unsigned int MIN_PAYLOAD = 64;
	// smallest TCP write: Iperf 2.1.9 sends no data with a shorter --len
	static constexpr unsigned int MIN_TCP_PAYLOAD = 92;
	// shortest ON period, in seconds: Iperf takes --time 0 as its default, 10 s
	static constexpr double MIN_ON_TIME = 0.001;

	// the Iperf client command of an ON period
	std::string iperf_command(const time_sec& onTime, const uint& npackets,
			const uint& nbytes, const string& netInterface);

	// run the TCP server; it does not return
	static int iperf_server_tcp();
	// run the UDP server; it does not return
	static int iperf_server_udp();

};

} // namespace flows
} // namespace simitar

#endif /* IPERFFLOW_H_ */
