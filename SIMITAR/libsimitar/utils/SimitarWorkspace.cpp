/*
 * SimitarWorkspace.cpp
 *
 *  Created on: 27 de jul de 2017
 *      Author: anderson
 */

#include "utils/SimitarWorkspace.h"
#include "utils/Version.h"

namespace simitar
{
namespace utils
{

// generic iostream mutex
std::mutex simitar_iostream_mutex;
// ethernet interface mutex
std::mutex simitar_eth_mutex;

SimitarWorkspace::SimitarWorkspace()
{
	this->get_env_var(this->_dir_workspace, "SIMITAR_WORKSPACE");
	this->get_env_var(this->_dir_test, "SIMITAR_TEST_DATA_DIR");
	this->get_env_var(this->_dir_xml, "SIMITAR_CTD_XML_DIR");
	this->get_env_var(this->_database_version, "SIMITAR_DATABASE_VERSION");
	this->get_env_var(this->_database_v1, "SIMITAR_DATABASE_V1");
	this->get_env_var(this->_database_v2, "SIMITAR_DATABASE_V2");
	this->get_env_var(this->_test_ctd_xml, "SIMITAR_TEST_CTD_XML");
	this->get_env_var(this->_test_ctd_xml_copy, "SIMITAR_TEST_COPY_CTD_XML");
	this->get_env_var(this->_test_ctd_xml_copy2, "SIMITAR_TEST_COPY2_CTD_XML");
	this->get_env_var(this->_test_exponential_times, "SIMITAR_TEST_EXPONENTIAL_TIMES");
	this->get_env_var(this->_test_uniform_times, "SIMITAR_TEST_UNIFORM_TIMES");
	this->get_env_var(this->_test_ipmac_file, "SIMITAR_TEST_IPMAC");
	this->get_env_var(this->_test_ctd_ipmac_file, "SIMITAR_TEST_CTD_XML_IPMAC");
}

SimitarWorkspace::~SimitarWorkspace()
{
	// Nothing to do
}

void SimitarWorkspace::get_env_var(std::string& varDst, const char varName[])
{
	if (const char* env_p = std::getenv(varName))
	{
		varDst = env_p;
	}
	else
	{
		PLOG_ERROR << ERRORMSG_CANNOT_READ_ENVIMENMENT_VARIABLE << varName;
		exit(ERROR_CANNOT_READ_ENVIMENMENT_VARIABLE);
	}
}

std::string SimitarWorkspace::dir_workspace()
{
	return std::string(this->_dir_workspace);
}

std::string SimitarWorkspace::dir_test()
{
	return std::string(this->_dir_test);
}

std::string SimitarWorkspace::dir_xml()
{
	return std::string(this->_dir_xml);
}

std::string SimitarWorkspace::database_v1()
{
	return std::string(this->_database_v1);
}

std::string SimitarWorkspace::database_v2()
{
	return std::string(this->_database_v2);
}

std::string SimitarWorkspace::test_database()
{
	return std::string(this->_database_v1);
}

std::string SimitarWorkspace::test_ipmac_file()
{
	return std::string(this->_test_ipmac_file);
}

std::string SimitarWorkspace::test_ctd_xml()
{
	return std::string(this->_test_ctd_xml);
}

std::string SimitarWorkspace::test_ctd_xml_copy()
{
	return std::string(this->_test_ctd_xml_copy);
}

std::string SimitarWorkspace::test_ctd_xml_copy2()
{
	return std::string(this->_test_ctd_xml_copy2);
}

std::string SimitarWorkspace::test_exponential_times()
{
	return std::string(this->_test_exponential_times);
}

std::string SimitarWorkspace::test_uniform_times()
{
	return std::string(this->_test_uniform_times);
}

std::string SimitarWorkspace::test_ctd_ipmac()
{
	return std::string(this->_test_ctd_ipmac_file);
}

std::string SimitarWorkspace::version_tag()
{
	return std::string(SIMITAR_VERSION);
}

std::string SimitarWorkspace::version_name()
{
	return std::string(SIMITAR_VERSION_NAME);
}

std::string SimitarWorkspace::database_version()
{
	return std::string(this->_database_version);
}

void SimitarWorkspace::test_()
{
	std::cout << "_dir_workspace:" << this->_dir_workspace << std::endl;
	std::cout << "_dir_test:" << this->_dir_test << std::endl;
	std::cout << "_dir_xml:" << this->_dir_xml << std::endl;
	std::cout << "_database_v1:" << this->_database_v1 << std::endl;
	std::cout << "_database_v2:" << this->_database_v2 << std::endl;
	std::cout << "_test_ipmac_file:" << this->_test_ipmac_file << std::endl;
	std::cout << "_test_ctd_xml:" << this->_test_ctd_xml << std::endl;
	std::cout << "_test_ctd_xml_copy:" << this->_test_ctd_xml_copy << std::endl;
	std::cout << "_test_ctd_xml_copy2:" << this->_test_ctd_xml_copy2 << std::endl;
	std::cout << "_test_exponential_times:" << this->_test_exponential_times
			<< std::endl;
	std::cout << "_test_uniform_times:" << this->_test_uniform_times << std::endl;

}

} // namespace utils
} // namespace simitar
