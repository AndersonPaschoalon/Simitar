/*
 * NetworkFlowFactory.cpp
 *
 *  Created on: 14 de set de 2017
 *      Author: anderson
 */

#include "flows/NetworkFlowFactory.h"

#include "utils/Engines.h"
#if SIMITAR_HAVE_IPERF
#include "flows/IperfFlow.h"
#endif
#if SIMITAR_HAVE_DITG
#include "flows/DitgFlow.h"
#endif
#if SIMITAR_HAVE_LIBTINS
#include "flows/TinsFlow.h"
#endif

namespace simitar
{
namespace flows
{

NetworkFlowFactory::NetworkFlowFactory()
{

}

NetworkFlowFactory::~NetworkFlowFactory()
{
	PLOG_VERBOSE << "~NetworkFlowFactory()";
}


namespace
{

/// An engine of the generator: its names, whether it was built, the system
/// package of its dependency, and how to create its flows.
struct Engine
{
	const char* name;
	const char* alias;
	bool built;
	const char* package;
	core::NetworkFlow* (*create)();
};

template<typename Flow>
core::NetworkFlow* create()
{
	return new Flow;
}

const Engine ENGINES[] =
{
{ "dummy", "", true, "", &create<DummyFlow> },
#if SIMITAR_HAVE_IPERF
{ "iperf", "", true, "iperf", &create<IperfFlow> },
#else
{ "iperf", "", false, "iperf", NULL },
#endif
#if SIMITAR_HAVE_DITG
{ "ditg", "", true, "d-itg", &create<DitgFlow> },
#else
{ "ditg", "", false, "d-itg", NULL },
#endif
#if SIMITAR_HAVE_LIBTINS
{ "tins", "libtins", true, "libtins-dev", &create<TinsFlow> },
#else
{ "tins", "libtins", false, "libtins-dev", NULL },
#endif
};

std::string lowerCase(const std::string& str)
{
	std::string lc = str;
	std::transform(lc.begin(), lc.end(), lc.begin(), ::tolower);
	return lc;
}

const Engine* findEngine(const std::string& name)
{
	const std::string lc = lowerCase(name);
	for (const Engine& e : ENGINES)
	{
		if (lc == e.name || (*e.alias != '\0' && lc == e.alias))
		{
			return &e;
		}
	}
	return NULL;
}

} // namespace

core::NetworkFlow* NetworkFlowFactory::make_flow(const std::string& choise)
{
	const Engine* engine = findEngine(choise);
	if (engine != NULL && engine->built)
	{
		PLOG_VERBOSE << "Creating a flow of the engine " << engine->name;
		return engine->create();
	}
	if (engine != NULL)
	{
		PLOG_ERROR << "The engine `" << engine->name
							<< "` was not built: install the package "
							<< engine->package << " and build SIMITAR again";
	}
	else
	{
		PLOG_WARN << ERRORMSG_BAD_VALUE << choise;
	}
	PLOG_INFO << "Instantiating DummyFlow as default";
	return new DummyFlow;
}

bool NetworkFlowFactory::is_available(const std::string& engine)
{
	const Engine* e = findEngine(engine);
	return (e != NULL && e->built);
}

std::string NetworkFlowFactory::package_of(const std::string& engine)
{
	const Engine* e = findEngine(engine);
	return ((e != NULL) ? e->package : "");
}

std::string NetworkFlowFactory::support_tools()
{
	std::string tools;
	for (const Engine& e : ENGINES)
	{
		if (e.built)
		{
			tools += (tools.empty() ? "" : ", ") + std::string(e.name);
		}
	}
	return (tools);
}

} // namespace flows
} // namespace simitar
