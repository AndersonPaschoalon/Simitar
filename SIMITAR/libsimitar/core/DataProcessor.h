/*
 * DataProcessor.h
 *
 *  Created on: 14 de jun de 2016
 *      Author: apaschoalon
 */

#ifndef DATAPROCESSOR_H_
#define DATAPROCESSOR_H_

//external libs
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>
#include <malloc.h>
#include <err.h>
#include <errno.h>
#include <iostream>
#include <fstream>
#include <list>
#include <vector>
#include <array>
#include <cstdlib>
#include <cmath>
#include <cfloat>
#include <armadillo>
#include <functional>

//local libs
#include "core/Defines.h"
#include "db/DatabaseInterface.h"
#include "db/TraceDbManager.h"
#include "core/NetworkTrace.h"
#include "statistics/StochasticModelFit.h"
#include "statistics/ModelFitter.h"
#include "utils/ListUtils.h"
#include "utils/RegressionTests.h"
#include "flows/NetworkFlowFactory.h"

//namespaces
using std::string;
using std::cerr;
using std::isnan;
using std::sort;
using namespace arma;

namespace simitar
{
namespace core
{
using db::DatabaseInterface;
using db::TraceDbManager;

/**
 * @brief Computes the parameters of a network trace from captured data.
 *
 * Reads the packets of each flow from the database, computes the
 * flow-level options, the protocol stack, the ON/OFF session times and the
 * stochastic models (inter-departure times and packet sizes), and stores
 * them in the flows of a NetworkTrace, which can then be written as a
 * Compact Trace Descriptor.
 */
class DataProcessor
{
public:

	/**
	 * Default constructor
	 */
	DataProcessor();

	/**
	 * @brief
	 *
	 * @param timeScale
	 * @param minOnTime
	 * @param sessionCutTime
	 * @param criterion
	 */
	DataProcessor(time_scale timeScale, time_sec minOnTime,
			time_sec sessionCutTime, uint minNumberOfPackets, const std::string& criterion);

	/**
	 * Destructor. Clean any allocated memory
	 */
	virtual ~DataProcessor();

	/**
	 * @brief This method parameterize a network trace.
	 * Through the database interface class, this method retrieves all desired
	 * data from the database, in order to calculate and set parameters in a
	 * NetworkTrace class instance. This method knows all the labels and types
	 * of each database column, and how to deal with them correctly. So this
	 * method should be up to date with the database. After calculating all
	 * parameters, this class should save the data on the Network trace
	 * object and on its flows through netTrace.set() and netTace.flow[n].set()
	 * methods.
	 *
	 * @param experimentName experiment name string
	 * @param databaseInterface class interface to the database
	 * @param netTrace network trace class, which will be parameterized
	 * @return returns 0 in success
	 */
	int calculate(const std::string& experimentName,
			DatabaseInterface* databaseInterface, NetworkTrace* netTrace);

	/**
	 * @brief This method parameterize a network trace. It uses the trace
	 * version 2.
	 * Through the database interface class, this method retrieves all desired
	 * data from the database, in order to calculate and set parameters in a
	 * NetworkTrace class instance. This method knows all the labels and types
	 * of each database column, and how to deal with them correctly. So this
	 * method should be up to date with the database. After calculating all
	 * parameters, this class should save the data on the Network trace
	 * object and on its flows through netTrace.set() and netTace.flow[n].set()
	 * methods.
	 *
	 * @param experimentName experiment name string
	 * @param TraceDbManager class interface to the database
	 * @param netTrace network trace class, which will be parameterized
	 * @return returns 0 in success
	 */
	int calculate_v2(const std::string& experimentName,
			TraceDbManager* dbManager, NetworkTrace* netTrace);

	/**
	 * Run regression tests for the methods of this class
	 */
	void regression_tests();

private:

	/**
	 * @brief
	 *
	 * @param timeScale
	 * @param minOnTime
	 * @param sessionCutTime
	 * @param criterion
	 */
	void getConfiguration(time_scale timeScale, std::string& timeScaleStr, time_sec& minOnTime,
			time_sec& sessionCutTime, std::string& criterion);

	/**
	 * Information Criterion used in the DataProcessor. May be AIC
	 * (string "aic") or BIC (string "bic"). The default value is "aic".
	 */
	std::string informationCriterionParam = "aic";

	/**
	 * Fits the stochastic models of the flows.
	 */
	statistics::ModelFitter m_fitter;

	/**
	 * Minimum value possible on Session On/Off times
	 */
	double m_min_on_time;

	/**
	 * Default value of cut time (SESSION_CUT_TIME) for sections
	 */
	double m_session_cut_time;
	//double m_session_cut_time = 30;

	//double m_session_cut_time = DEFAULT_SESSION_CUT_TIME;

	double m_time_scale;

	/**
	 * @brief Set the information criterion.
	 * May be setted as "aic" or "bic". If any other string is used as input,
	 * it prints an error message, and set "aic" as default.
	 *
	 * @param criterion
	 */
	//void setInformationCriterion(const string& criterion);

	/**
	 * @brief Returns the information criterion.
	 * Returns the information criterion string setted in the DataProcessor
	 * class. The default value is "aic".
	 *
	 * @return
	 */
	const std::string& getInformationCriterion();

	/**
	 * @brief
	 * @param timeScale
	 * @param minOnTime
	 * @param sessionCutTime
	 */
	//void configure(time_scale timeScale, time_sec minOnTime,
	//		time_sec sessionCutTime);

	/**
	 * @brief
	 *
	 * @param timeScale
	 * @param minOnTime
	 * @param sessionCutTime
	 * @param criterion
	 */
	//void configure(time_scale timeScale, time_sec minOnTime,
	//		time_sec sessionCutTime, const string& criterion);

	/**
	 * calculate the most frequent element from a list
	 * @param thelist
	 * @return
	 */
	//long int mode(list<long int>& thelist);

	/**
	 * Guess the application protocol, based on the transport protocol and
	 * port numbers
	 *
	 * @param transportProtocol
	 * @param srcPort
	 * @param dstPort
	 * @return
	 */
	protocol aplicationProtocol(protocol transportProtocol, port_number srcPort,
			port_number dstPort);

	/**
	 * @brief
	 *
	 * @param arrivalVet
	 * @param cut_time
	 * @param min_on_time
	 * @param onTimes
	 * @param offTimes
	 */
	void calcOnOff(list<time_sec>& deltaVet, const time_sec cut_time,
			const time_sec min_on_time, vector<time_sec>* onTimes,
			vector<time_sec>* offTimes);

	/**
	 * @brief
	 *
	 * @param deltaVet
	 * @param cut_time
	 * @param min_on_time
	 * @param onTimes
	 * @param offTimes
	 */
	void calcOnOff(list<time_sec>& deltaVet, list<packet_size>& psList,
			const time_sec cut_time, const time_sec min_on_time,
			vector<time_sec>* onTimes, vector<time_sec>* offTimes,
			vector<unsigned int>* pktCounter, vector<double>* fileSize);

	/**
	 * @brief
	 *
	 * @param deltaVet
	 * @param cut_time
	 * @param min_on_time
	 * @param onTimes
	 * @param offTimes
	 */
	void calcOnOff(list<time_sec>& deltaVet, list<unsigned int>& psList,
			const time_sec cut_time, const time_sec min_on_time,
			vector<time_sec>* onTimes, vector<time_sec>* offTimes,
			vector<unsigned int>* pktCounter, vector<unsigned int>* fileSize);

	/**
	 * Not implemented (empty body).
	 *
	 * @param interArrivalTimes inter-arrival times of the packets
	 */
	void setSessionOnOffTimes(list<time_sec>& interArrivalTimes);

	// Writes two vectors as two columns to the file fileName.txt.
	void save_data_on_file(const std::string& fileName, const mat& vet1,
			const mat& vet2);
	// Writes a list of values, one per line, to the file fileName.txt.
	void save_data_on_file(const std::string& fileName, std::list<double>& theList);
	// Prints the name of a test and "ok" or "failed".
	void printTestResult(std::string testName, bool result);
	// Compares two matrices element by element, with a tolerance of 1e-5.
	bool compareMat(mat& mat1, mat& mat2);
	// Test of the quick sort.
	bool test_QuickSort();
	// Test of the mode computation.
	bool test_Mode();
	// Test of the list to C-vector conversion.
	bool test_list_tocvector();
	// Test of calcOnOff().
	bool test_calcOnOff();
	// Second test of calcOnOff().
	bool test_calcOnOff2();
};

} // namespace core
} // namespace simitar

#endif /* DATAPROCESSOR_H_ */
