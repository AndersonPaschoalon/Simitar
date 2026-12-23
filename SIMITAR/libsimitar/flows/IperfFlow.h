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

typedef enum
{
	bits, on_time, packets
} enum_transmission_type;

class IperfFlow: public DummyFlow
{
public:
	/**
	 *
	 */
	IperfFlow();

	/**
	 *
	 */
	virtual ~IperfFlow();

	/**
	 *
	 * @return
	 */
	int server(const std::string& netInterface);

	/**
	 *
	 * @param flowId
	 * @param onTime
	 * @param npackets
	 * @param nbytes
	 * @param netInterface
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
