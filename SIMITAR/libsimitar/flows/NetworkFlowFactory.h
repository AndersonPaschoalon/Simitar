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
 * @brief Creates the flows of the generator for an engine chosen by name
 * (dummy, iperf, ditg, tins), and tells which engines were built.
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

	/**
	 * Constructor. It does nothing: the methods of the factory are static.
	 */
	NetworkFlowFactory();
	/**
	 * Destructor. It does nothing.
	 */
	virtual ~NetworkFlowFactory();

	/**
	 * @brief An engine of the generator: its names, whether it was built,
	 * the system package of its dependency, and how to create its flows.
	 */
	struct Engine
	{
		/// name of the engine, as given to --tool
		const char* name;
		/// another accepted name, or ""
		const char* alias;
		/// true if the engine was built (see utils/Engines.h)
		bool built;
		/// system package of its dependency, or ""
		const char* package;
		/// creates a flow of the engine; NULL if it was not built
		core::NetworkFlow* (*create)();
	};

private:

	// the engines, one row each, built or not
	static const Engine ENGINES[];

	// the engine named `name` (or its alias), case insensitive; NULL if none
	static const Engine* findEngine(const std::string& name);
};

} // namespace flows
} // namespace simitar

#endif /* NETWORKFLOWFACTORY_H_ */
