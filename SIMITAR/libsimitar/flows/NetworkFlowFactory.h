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
#include "flows/IperfFlow.h"
#include "flows/DitgFlow.h"
#include "flows/TinsFlow.h"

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
	 *
	 * @param choise
	 * @return
	 */
	static core::NetworkFlow* make_flow(const string& choise);


	std::string support_tools();

	/**
	 *
	 */
	NetworkFlowFactory();

	/**
	 *
	 */
	virtual ~NetworkFlowFactory();

private:

};

} // namespace flows
} // namespace simitar

#endif /* NETWORKFLOWFACTORY_H_ */
