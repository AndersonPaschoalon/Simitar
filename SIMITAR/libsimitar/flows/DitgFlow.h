/*
 * DitgFlow.h
 *
 *  Created on: 15 de set de 2017
 *      Author: anderson
 */

#ifndef DITGFLOW_H_
#define DITGFLOW_H_

#include "flows/DummyFlow.h"

namespace simitar
{
namespace flows
{
using statistics::stochastic_functions;
using statistics::StochasticModelFit;

/**
 *
 */
class DitgFlow: public DummyFlow
{
public:

	/**
	 *
	 */
	DitgFlow();

	/**
	 *
	 */
	virtual ~DitgFlow();

	/**
	 *
	 * @param netInterface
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

	/**
	 * @brief A D-ITG inter-departure option: the option of a model D-ITG
	 * can draw from, and whether D-ITG takes its two parameters in the
	 * reverse order.
	 */
	struct DitgIdtOption
	{
		/// the model
		stochastic_functions model;
		/// the option of ITGSend, with spaces around it
		const char* option;
		/// 1 or 2 parameters
		int nParameters;
		/// true if ITGSend takes param2 before param1
		bool reversed;
	};

	// the models D-ITG can draw inter-departure times from
	static const DitgIdtOption DITG_IDT_OPTIONS[];

	// the D-ITG option for the model, or "" if D-ITG has none
	std::string ditgInterDepartureOption(const StochasticModelFit& model);

	std::string ditg_command(const time_sec& onTime, const uint& npackets,
			const uint& nbytes, const string& netInterface);
};

} // namespace flows
} // namespace simitar

#endif /* DITGFLOW_H_ */
