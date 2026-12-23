/*
 * DummyFlow.h
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#ifndef DUMMYFLOW_H_
#define DUMMYFLOW_H_

#include "core/NetworkFlow.h"

namespace simitar
{
namespace flows
{

/**
 * @brief Engine that does not send packets: for each ON period of the flow
 * it prints a line with the flow, its protocols and its models.
 *
 * It also provides to the other engines the ON/OFF loop of a flow
 * (flowThread() and flowStart()), the sleep between periods (fsleep()) and
 * runCommand(), used to run external tools.
 */
class DummyFlow: public core::NetworkFlow
{
public:
	/**
	 * Sleep method used between packet trains and for inter-pacekt times, provided
	 * by the fsleep() method (flow sleep).
	 * method_usleep: usleep(); method_pooling: polls the clock;
	 * method_select: select() with a timeout; method_precise: select()
	 * followed by polling of a monotonic clock (PreciseTimer), the default.
	 */
	typedef enum
	{
		method_usleep, method_pooling, method_select, method_precise
	} sleep_method;

	/**
	 * Build the engine, with the time scale of the descriptor in seconds.
	 */
	DummyFlow();

	/**
	 * Destructor. It does nothing.
	 */
	virtual ~DummyFlow();

	/**
	 * Server mode: the dummy engine has no receiver; it prints a message.
	 * @param netInterface network interface (unused).
	 * @return 0.
	 */
	int server(const std::string& netInterface);

	/**
	 * Print one line describing an ON period of the flow: its addresses,
	 * protocols and best models. No packet is sent.
	 * @param flowId identifier of the flow, used in the log.
	 * @param onTime duration of the ON period, in the time unit of the
	 * descriptor (seconds for .sec, milliseconds for .ms).
	 * @param npackets number of packets of the ON period.
	 * @param nbytes number of bytes of the ON period, counting whole frames.
	 * @param netInterface network interface of the generator.
	 */
	void flowGenerate(const counter& flowId, const time_sec& onTime,
			const uint& npackets, const uint& nbytes,
			const std::string& netInterface);

	/**
	 * @brief Start the flow in a new thread. The thread waits for the start
	 * delay of the flow, then calls flowGenerate() for each ON period and
	 * sleeps for each OFF period, until an OFF time of 0.
	 * @param netInterface network interface given to flowGenerate().
	 * @return the thread of the flow; the caller must join it.
	 */
	std::thread flowThread(const std::string& netInterface);

protected:

	/**
	 * @brief Run a shell command and copy its output to the standard
	 * output, a line at a time, under the output mutex of the generator.
	 * Used by the engines that call an external tool (Iperf, D-ITG).
	 * @param command the command line
	 * @return the exit status of the command, or -1 if it could not run
	 */
	static int runCommand(const std::string& command);

private:

	// the ON/OFF loop of the flow, run by the thread of flowThread()
	void flowStart(const std::string& netInterface);

	/**
	 * Sleep for a time with one of the methods of sleep_method.
	 * @param sleep_time the time to sleep, in seconds
	 * @param sleepMethod the method used to sleep
	 */
	void fsleep(time_sec sleep_time, sleep_method sleepMethod);

};

} // namespace flows
} // namespace simitar

#endif /* DUMMYFLOW_H_ */
