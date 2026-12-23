/*
 * SimitarWorkspace.h
 *
 *  Created on: 26 de jul de 2017
 *      Author: anderson
 */

#ifndef SIMITARWORKSPACE_H_
#define SIMITARWORKSPACE_H_

#include <iostream>
#include <cstdlib>
#include <string>
#include <thread>         // std::thread
#include <mutex>          // std::mutex

#include "core/Defines.h"
#include "utils/PlogMacros.h"

namespace simitar
{
namespace utils
{

/// Mutex that serializes writes to the standard streams across threads.
// generic iostream mutex
extern std::mutex simitar_iostream_mutex;
/// Mutex that serializes access to the Ethernet interface across threads.
// ethernet interface mutex
extern std::mutex simitar_eth_mutex;

/**
 * @brief Reads the SIMITAR environment variables (workspace, database, CTD XML
 * directory and test files) and gives access to their values. The program
 * exits with an error if any of them is not set.
 */
class SimitarWorkspace
{
public:
	/**
	 * Store environment variables of simitar framework.
	 * The env variables must be set before using this class
	 */
	SimitarWorkspace();

	/**
	 * @brief Destructor. Does nothing.
	 */
	virtual ~SimitarWorkspace();

	/**
	 * @brief Returns the directory where Compact Trace Descriptor XML files are stored.
	 * @return Value of SIMITAR_CTD_XML_DIR.
	 */
	std::string dir_xml();

	/**
	 * @brief Returns the database version selected by SIMITAR_DATABASE_VERSION.
	 * @return Value of SIMITAR_DATABASE_VERSION.
	 */
	std::string database_version();

	/**
	 * @brief Returns the path of the version 2 trace database.
	 * @return Value of SIMITAR_DATABASE_V2.
	 */
	std::string database_v2();

	/**
	 * @brief Returns the path of the database used by tests (the version 1 database).
	 * @return Value of SIMITAR_DATABASE_V1.
	 */
	std::string test_database();

	/***
	 * @brief Returns the path of the test file with IP/MAC addresses.
	 * @return Value of SIMITAR_TEST_IPMAC.
	 */
	std::string test_ipmac_file();

	/**
	 * @brief Returns the path of the test Compact Trace Descriptor XML file.
	 * @return Value of SIMITAR_TEST_CTD_XML.
	 */
	std::string test_ctd_xml();

	/**
	 * @brief Returns the path of the second test copy of the Compact Trace Descriptor XML file.
	 * @return Value of SIMITAR_TEST_COPY2_CTD_XML.
	 */
	std::string test_ctd_xml_copy2();

	/**
	 * @brief Returns the path of the test file with exponentially distributed times.
	 * @return Value of SIMITAR_TEST_EXPONENTIAL_TIMES.
	 */
	std::string test_exponential_times();

	/**
	 * @brief Returns the path of the test Compact Trace Descriptor XML file with IP/MAC addresses.
	 * @return Value of SIMITAR_TEST_CTD_XML_IPMAC.
	 */
	std::string test_ctd_ipmac();

	/**
	 * @return the version (e.g. v0.5.0.0), set in CMakeLists.txt
	 */
	std::string version_tag();

	/**
	 * @return the version name (a lemur species), set in CMakeLists.txt
	 */
	std::string version_name();

	/**
	 * @brief Prints most of the stored paths to stdout, for debugging.
	 */
	void test_();

private:

	/**
	 * Returns the workspace directory.
	 * @return Value of SIMITAR_WORKSPACE.
	 */
	std::string dir_workspace();

	/**
	 * Returns the test data directory.
	 * @return Value of SIMITAR_TEST_DATA_DIR.
	 */
	std::string dir_test();

	/**
	 * Returns the path of the version 1 trace database.
	 * @return Value of SIMITAR_DATABASE_V1.
	 */
	std::string database_v1();

	/**
	 * Returns the path of the first test copy of the Compact Trace Descriptor XML file.
	 * @return Value of SIMITAR_TEST_COPY_CTD_XML.
	 */
	std::string test_ctd_xml_copy();

	/**
	 * Returns the path of the test file with uniformly distributed times.
	 * @return Value of SIMITAR_TEST_UNIFORM_TIMES.
	 */
	std::string test_uniform_times();

	std::string _dir_workspace;
	std::string _dir_test;
	std::string _dir_xml;
	std::string _database_version;
	std::string _database_v1;
	std::string _database_v2;
	//char _test_database[CHAR_BUFFER];
	std::string _test_ipmac_file;
	std::string _test_ctd_xml;
	std::string _test_ctd_xml_copy;
	std::string _test_ctd_xml_copy2;
	std::string _test_exponential_times;
	std::string _test_uniform_times;
	std::string _test_ctd_ipmac_file;

	// Copies the environment variable varName into varDst; exits if it is not set.
	void get_env_var(std::string& varDst, const char varName[]);

};

} // namespace utils
} // namespace simitar

#endif /* SIMITARWORKSPACE_H_ */
