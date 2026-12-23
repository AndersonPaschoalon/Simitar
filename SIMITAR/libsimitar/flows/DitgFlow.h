/*
 * DitgFlow.h
 *
 *  Created on: 15 de set de 2017
 *      Author: anderson
 */

#ifndef DITGFLOW_H_
#define DITGFLOW_H_

#include <random>

#include "flows/DummyFlow.h"

namespace simitar
{
namespace flows
{
using statistics::stochastic_functions;
using statistics::StochasticModelFit;

/**
 * @brief Engine that runs the D-ITG sender (ITGSend) once per ON period.
 *
 * The inter-departure times are drawn by ITGSend from the best model of the
 * flow that D-ITG supports (else a constant rate), and the payload is the
 * mean frame size of the period less the headers. Use descriptors in
 * milliseconds (.ms).
 */
class DitgFlow: public DummyFlow
{
public:

	/**
	 * Build the engine, with the time scale of the descriptor in milliseconds.
	 */
	DitgFlow();

	/**
	 * Destructor. It does nothing.
	 */
	virtual ~DitgFlow();

	/**
	 * Server mode: run the D-ITG receiver (ITGRecv), and start it again each
	 * time it exits.
	 * @param netInterface network interface (unused).
	 * @return it does not return.
	 */
	int server(const std::string& netInterface);

	/**
	 * Run ITGSend for one ON period, and wait for it to finish. Nothing is
	 * sent if npackets is 0. ITGSend sends npackets packets, within the
	 * duration of the period extended by the window extension limit k.
	 * @param flowId identifier of the flow, used in the log.
	 * @param onTime duration of the ON period, in the time unit of the
	 * descriptor (seconds for .sec, milliseconds for .ms).
	 * @param npackets number of packets of the ON period.
	 * @param nbytes number of bytes of the ON period, counting whole frames.
	 * @param netInterface network interface of the generator.
	 */
	void flowGenerate(const counter& flowId, const time_sec& onTime,
			const uint& npackets, const uint& nbytes,
			const string& netInterface);

private:

	// conversion of the first parameter of a D-ITG option
	enum DitgConversion
	{
		NONE,         // the parameters as they are (times in ms)
		RATE_OF_RATE, // a rate per ms to packets per second
		RATE_OF_TIME  // a time in ms to packets per second
	};

	/**
	 * @brief A D-ITG inter-departure option: the distribution family it
	 * draws from, and how the parameters of the model become its arguments.
	 */
	struct DitgIdtOption
	{
		/// the name of the distribution family (see DistributionFamily)
		const char* family;
		/// the option of ITGSend, with spaces around it
		const char* option;
		/// 1 or 2 parameters
		int nParameters;
		/// true if ITGSend takes param2 before param1
		bool reversed;
		/// conversion of the first parameter
		DitgConversion conversion;
	};

	// header sizes, in bytes, subtracted from the frame sizes of the descriptor
	static constexpr unsigned int ETHERNET_HEADER = 14;
	static constexpr unsigned int IPV4_HEADER = 20;
	static constexpr unsigned int IPV6_HEADER = 40;
	static constexpr unsigned int UDP_HEADER = 8;
	static constexpr unsigned int TCP_HEADER = 20;
	// smallest payload given to -c
	static constexpr unsigned int MIN_PAYLOAD = 1;
	// -t of a packet-count ON period (k infinite): one day, in ms; without
	// -t, ITGSend stops after its default of 10 s
	static constexpr double UNBOUNDED_DURATION_MS = 86400000.0;

	// the models D-ITG can draw inter-departure times from
	static const DitgIdtOption DITG_IDT_OPTIONS[];

	// the D-ITG option for the model, or "" if D-ITG has none
	std::string ditgInterDepartureOption(const StochasticModelFit& model);

	// draws the seed of ITGSend of each ON period, from the seed of the flow
	std::mt19937_64 m_seedEngine;
	// true once m_seedEngine was seeded with the seed of the flow
	bool m_seedEngineSeeded = false;

	// the seed of ITGSend (-s) of the next ON period, in (0, 1)
	double nextDitgSeed();

	// the ITGSend command of an ON period
	std::string ditg_command(const time_sec& onTime, const uint& npackets,
			const uint& nbytes, const string& netInterface);
};

} // namespace flows
} // namespace simitar

#endif /* DITGFLOW_H_ */
