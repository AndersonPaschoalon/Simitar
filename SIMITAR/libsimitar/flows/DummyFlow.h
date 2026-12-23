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

class DummyFlow: public core::NetworkFlow
{
public:
	/**
	 * Sleep method used between packet trains and for inter-pacekt times, provided
	 * by the fsleep() method (flow sleep).
	 * method_usleep:
	 */
	typedef enum
	{
		method_usleep, method_pooling, method_select, method_precise
	} sleep_method;

	/**
	 *
	 */
	DummyFlow();

	/**
	 *
	 */
	virtual ~DummyFlow();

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
			const std::string& netInterface);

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

	void flowStart(const std::string& netInterface);

	/**
	 *
	 * @param sleep_time
	 */
	void fsleep(time_sec sleep_time, sleep_method sleepMethod);

};

} // namespace flows
} // namespace simitar

#endif /* DUMMYFLOW_H_ */
