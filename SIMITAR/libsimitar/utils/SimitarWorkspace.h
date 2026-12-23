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

// generic iostream mutex
extern std::mutex simitar_iostream_mutex;
// ethernet interface mutex
extern std::mutex simitar_eth_mutex;

class SimitarWorkspace
{
public:
	/**
	 * Store environment variables of simitar framework.
	 * The env variables must be set before using this class
	 */
	SimitarWorkspace();

	/**
	 *
	 */
	virtual ~SimitarWorkspace();

	/**
	 *
	 * @return
	 */
	std::string dir_workspace();

	/**
	 *
	 * @return
	 */
	std::string dir_test();

	/**
	 *
	 * @return
	 */
	std::string dir_xml();

	std::string database_version();

	/**
	 *
	 * @return
	 */
	std::string database_v1();

	/**
	 *
	 * @return
	 */
	std::string database_v2();

	/**
	 *
	 * @return
	 */
	std::string test_database();

	/***
	 *
	 * @return
	 */
	std::string test_ipmac_file();

	/**
	 *
	 * @return
	 */
	std::string test_ctd_xml();

	/**
	 *
	 * @return
	 */
	std::string test_ctd_xml_copy();

	/**
	 *
	 * @return
	 */
	std::string test_ctd_xml_copy2();

	/**
	 *
	 * @return
	 */
	std::string test_exponential_times();

	/**
	 *
	 * @return
	 */
	std::string test_uniform_times();

	/**
	 *
	 * @return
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
	 *
	 */
	void test_();

private:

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

	void get_env_var(std::string& varDst, const char varName[]);

};

} // namespace utils
} // namespace simitar

#endif /* SIMITARWORKSPACE_H_ */
