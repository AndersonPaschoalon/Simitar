//============================================================================
// Name        : tests.cpp
// Author      : Anderson Paschoalon
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include "db/DatabaseInterface.h"
#include "core/DataProcessor.h"
#include "statistics/ModelFitter.h"
#include "flows/DummyFlow.h"
#include "core/NetworkTrace.h"
#include "core/Defines.h"
#include "core/Protocol.h"
#include "utils/cfunctions.h"
#include "utils/SimitarWorkspace.h"

using namespace simitar;
using namespace simitar::core;
using namespace simitar::db;
using namespace simitar::flows;
using namespace simitar::utils;
using namespace simitar::statistics;
using namespace std;

void unity_regression_tests();

int main() {
	unity_regression_tests();
	return (0);
}

void unity_regression_tests() {

	RegressionTests rt = RegressionTests();
	DataProcessor unity_data_processor = DataProcessor();
	ModelFitter unity_model_fitter = ModelFitter();
	SimitarWorkspace unity_simitarWorkspace = SimitarWorkspace();
	Protocol unity_protocol = Protocol();
	NetworkTrace unity_network_trace = NetworkTrace();
	StochasticModelFit unity_stochastic_model = StochasticModelFit();

	unity_data_processor.regression_tests();
	unity_model_fitter.regression_tests();
	unity_protocol.regression_tests();
	unity_stochastic_model.unity_tests();
	cfunctions_unitytests();
	unity_network_trace.regression_tests();
	unity_simitarWorkspace.test_();
	//unity_network_trace.regression_tests();
}
