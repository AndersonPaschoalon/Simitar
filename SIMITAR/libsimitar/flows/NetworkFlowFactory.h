/*
 * NetworkFlowFactory.h
 *
 *  Created on: 14 de set de 2017
 *      Author: anderson
 */

#ifndef NETWORKFLOWFACTORY_H_
#define NETWORKFLOWFACTORY_H_

// Dependencies
#include <algorithm>
#include <iostream>
#include <string>
// Simitar classes
#include "utils/PlogMacros.h"
#include "core/NetworkFlow.h"
// TrafficGen tools
#include "flows/DummyFlow.h"

namespace simitar
{
namespace flows
{

/**
 *
 */
class NetworkFlowFactory
{
public:
	/**
	 * Create a flow of the engine `choise` (case insensitive). An unknown
	 * engine, or an engine that was not built (see utils/Engines.h), gives
	 * a DummyFlow, with an error in the log: check is_available() first.
	 *
	 * @param choise engine name: dummy, iperf, ditg, tins or libtins
	 * @return a new flow, owned by the caller
	 */
	static core::NetworkFlow* make_flow(const string& choise);

	/**
	 * @return true if `engine` is known and was built
	 */
	static bool is_available(const string& engine);

	/**
	 * @return the system package that provides the dependency of `engine`,
	 * or "" for an unknown engine or one with no dependency
	 */
	static std::string package_of(const string& engine);

	/**
	 * @return the engines built, separated by commas
	 */
	static std::string support_tools();

	NetworkFlowFactory();
	virtual ~NetworkFlowFactory();
};

} // namespace flows
} // namespace simitar

#endif /* NETWORKFLOWFACTORY_H_ */
