/*
 * IperfFlow.cpp
 *
 *  Created on: 13 de set de 2017
 *      Author: anderson
 */

#include "flows/IperfFlow.h"

#include <algorithm>
#include <cmath>
#include <sstream>

namespace simitar
{
namespace flows
{
using namespace simitar::core;
using namespace simitar::utils;


IperfFlow::IperfFlow()
{
	this->setTimeScale(seconds);
}

IperfFlow::~IperfFlow()
{
	// nothing to do
}

int IperfFlow::server(const std::string& netInterface)
{
	printf(
			"NOTE: Use Compact Trace Descriptors parameterized in seconds (sufix .sec) in the client side.\n");

	std::thread th_server_1(IperfFlow::iperf_server_tcp);
	std::thread th_server_2(IperfFlow::iperf_server_udp);

	th_server_1.join();
	th_server_2.join();

	return (0);
}

int IperfFlow::iperf_server_tcp()
{
	return DummyFlow::runCommand("iperf -s");
}

int IperfFlow::iperf_server_udp()
{
	return DummyFlow::runCommand("iperf -s --udp");
}

void IperfFlow::flowGenerate(const counter& flowId, const time_sec& onTime,
		const uint& npackets, const uint& nbytes, const string& netInterface)
{
	if (npackets == 0)
	{
		return;
	}
	const std::string command = this->iperf_command(onTime, npackets, nbytes,
			netInterface);
	PLOG_INFO << "iperf flow[" << flowId << "]: " << command;
	DummyFlow::runCommand(command);
}

/**
 Usage: iperf [-s|-c host] [options]
 iperf [-h|--help] [-v|--version]

 Client/Server:
 u		-b, --bandwidth #[KMG | pps]  bandwidth to send at in bits/sec or packets per second
 x		-e, --enhancedreports    use enhanced reporting giving more tcp/udp and traffic information
 u 		-f, --format    [kmKM]   format to report: Kbits, Mbits, KBytes, MBytes
 x		-i, --interval  #        seconds between periodic bandwidth reports
 ?		-l, --len       #[KM]    length of buffer to read or write (default 8 KB)
 x		-m, --print_mss          print TCP maximum segment size (MTU - TCP/IP header)
 x		-o, --output    <filename> output the report or error message to this specified file
 ?		-p, --port      #        server port to listen on/connect to
 u		-u, --udp                use UDP rather than TCP
 ?		-w, --window    #[KM]    TCP window size (socket buffer size)
 u		-z, --realtime           request realtime scheduler
 ?		-B, --bind      <host>   bind to <host>, an interface or multicast address
 x		-C, --compatibility      for use with older versions does not sent extra msgs
 ?		-M, --mss       #        set TCP maximum segment size (MTU - 40 bytes)
 u		-N, --nodelay            set TCP no delay, disabling Nagle's Algorithm
 x		-V, --ipv6_domain        Set the domain to IPv6

 Server specific:
 u		-s, --server             run in server mode
 x		-U, --single_udp         run in single threaded UDP mode
 x		-D, --daemon             run the server as a daemon

 Client specific:
 u		-c, --client    <host>   run in client mode, connecting to <host>
 x		-d, --dualtest           Do a bidirectional test simultaneously
 u		-n, --num       #[KM]    number of bytes to transmit (instead of -t)
 x		-r, --tradeoff           Do a bidirectional test individually
 u		-t, --time      #        time in seconds to transmit for (default 10 secs)
 x		-B, --bind [<ip> | <ip:port>] bind src addr(s) from which to originate traffic
 ?		-F, --fileinput <name>   input the data to be transmitted from a file
 x		-I, --stdin              input the data to be transmitted from stdin
 x		-L, --listenport #       port to receive bidirectional tests back on
 ?		-P, --parallel  #        number of parallel client threads to run
 u		-T, --ttl       #        time-to-live, for multicast (default 1)
 -Z, --linux-congestion <algo>  set TCP congestion control algorithm (Linux only)

 Miscellaneous:
 -x, --reportexclude [CDMSV]   exclude C(connection) D(data) M(multicast) S(settings) V(server) reports
 -y, --reportstyle C      report as a Comma-Separated Values
 -h, --help               print this message and quit
 -v, --version            print version information and quit

 [KM] Indicates options that support a K or M suffix for kilo- or mega-

 The TCP window size option can be set by the environment variable
 TCP_WINDOW_SIZE. Most other options can be set by an environment variable
 IPERF_<long option name>, such as IPERF_BANDWIDTH.

 Source at <http://sourceforge.net/projects/iperf2/>
 Report bugs to <iperf-users@lists.sourceforge.net>

 **/
std::string IperfFlow::iperf_command(const time_sec& onTime,
		const uint& npackets, const uint& nbytes, const string& netInterface)
{
	const bool tcp = (this->getTransportProtocol() == PROTOCOL__TCP);
	const bool ipv6 = (this->getNetworkProtocol() == PROTOCOL__IPV6);
	// the descriptor counts whole frames; Iperf counts the payload
	const unsigned int headers = IperfFlow::ETHERNET_HEADER
			+ (ipv6 ? IperfFlow::IPV6_HEADER : IperfFlow::IPV4_HEADER)
			+ (tcp ? IperfFlow::TCP_HEADER : IperfFlow::UDP_HEADER);
	const double seconds = std::max(double(onTime), IperfFlow::MIN_ON_TIME);
	const double frameSize = double(nbytes) / double(npackets);
	const unsigned int payload = (unsigned int) std::max(
			double(tcp ? IperfFlow::MIN_TCP_PAYLOAD : IperfFlow::MIN_PAYLOAD),
			std::round(frameSize - headers));
	const double maxExtension = this->getMaxWindowExtension();

	std::ostringstream command;
	// Iperf has no option to stop at a time or a number of bytes, whichever
	// comes first: the limit k of the window is set with timeout(1)
	if (maxExtension > 1.0 && !std::isinf(maxExtension))
	{
		command << "timeout " << seconds * maxExtension << " ";
	}
	command << "iperf -c " << this->getNetworkDstAddr();
	if (ipv6)
	{
		command << " --ipv6_domain";
	}
	if (tcp)
	{
		// the rate in bits per second of the ON period, with writes of the
		// mean payload (Iperf 2.1 refuses a rate below the one of its 128 KB
		// default buffer, and a --len above the rate in bytes per second);
		// Nagle off, so that the writes are not merged
		const double bps = std::max(8.0 * payload, 8.0 * nbytes / seconds);
		command << " --len " << payload << " --bandwidth "
				<< (long) std::round(bps) << " --nodelay";
	}
	else
	{
		// packets per second, with datagrams of the mean size of the period
		const double pps = std::max(1.0, std::round(npackets / seconds));
		command << " --udp --len " << payload << " --bandwidth " << (long) pps
				<< "pps";
	}
	// the end of the ON period: its time (timeout) or its bytes (the others)
	if (maxExtension == 1.0)
	{
		command << " --time " << seconds;
	}
	else
	{
		command << " --num " << (unsigned long) npackets * payload;
	}
	command << " --format k --realtime";
	return command.str();
}

} // namespace flows
} // namespace simitar
