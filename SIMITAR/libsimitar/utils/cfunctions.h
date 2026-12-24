/*
 * cfunctions.h
 *
 *  Created on: 25 de abr de 2017
 *      Author: anderson
 */

#ifndef CFUNCTIONS_H_
#define CFUNCTIONS_H_

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <assert.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <list>
#include <armadillo>
#include <vector>
#include <sys/wait.h>

#include "core/Defines.h"
#include "utils/RegressionTests.h"

using namespace arma;

namespace simitar
{
namespace utils
{

#define READ   0
#define WRITE  1

#define _TESTS_FLAG 1

/**
 * @brief Runs a shell command in a child process (via /bin/sh -c) connected
 * to the caller by a pipe, like popen(), and also returns the child PID.
 * @param command Shell command to run.
 * @param type "r" to read the command's standard output; any other value
 *             to write to its standard input.
 * @param pid Output: PID of the child process.
 * @return Stream connected to the pipe.
 */
FILE * popen2(string command, string type, int & pid);


/**
 * @brief Closes a stream opened by popen2() and waits for the child process.
 * @param fp Stream returned by popen2().
 * @param pid PID of the child process returned by popen2().
 * @return Exit status of the child as reported by waitpid(), or -1 on error.
 */
int pclose2(FILE * fp, pid_t pid);

/**
 * @brief Converts a vector of doubles into a comma-separated C string (8 decimal places).
 *
 * @param theVec Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void vector2str(std::vector<double> theVec, char* str);

/**
 * @brief Converts a vector of int into a comma-separated C string.
 *
 * @param theVec Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void vector2str(std::vector<int> theVec, char* str);

/**
 * @brief Converts a vector of long int into a comma-separated C string.
 *
 * @param theVec Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void vector2str(std::vector<long int> theVec, char* str);

/**
 * @brief Converts a vector of uint into a comma-separated C string.
 *
 * @param theVec Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void vector2str(std::vector<uint> theVec, char* str);

/**
 * @brief Converts a vector of unsigned long int into a comma-separated C string.
 *
 * @param theVec Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void vector2str(std::vector<unsigned long int> theVec, char* str);

/**
 * @brief Convert a string s to a C string vetc (char vector).
 * Convet a std::string to a C string. The C string must have been
 * instantiated. If the std::string s is larger than the C sting vetc, it is
 * truncated.
 *
 * @param s	 	std::string to be converted
 * @param vetc 	C string output
 */
void string2charvet(const std::string s, char* vetc);

/**
 * @brief Converts a list of doubles into a comma-separated C string (8 decimal places).
 *
 * @param theList Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void list2str(std::list<double> theList, char* str);

/**
 * @brief Converts a list of int into a comma-separated C string.
 *
 * @param theList Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void list2str(std::list<int> theList, char* str);

/**
 * @brief Converts a list of long int into a comma-separated C string.
 *
 * @param theList Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void list2str(std::list<long int> theList, char* str);

/**
 * @brief Converts a list of uint into a comma-separated C string.
 *
 * @param theList Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void list2str(std::list<uint> theList, char* str);

/**
 * @brief Converts a list of unsigned long int into a comma-separated C string.
 * @param theList Values to convert.
 * @param str Output C string; it must be large enough for the result.
 */
void list2str(std::list<unsigned long int> theList, char* str);

/**
 * @brief Converts a list into a comma-separated string, each value written
 * with operator<<.
 *
 * @param theList Values to convert.
 * @param str Output string.
 */
template<typename T>
void list2str(const std::list<T>& theList, std::string& str)
{
	std::ostringstream out;
	for (typename std::list<T>::const_iterator it = theList.begin();
			it != theList.end(); it++)
	{
		if (it != theList.begin())
		{
			out << ",";
		}
		out << *it;
	}
	str = out.str();
}

/**
 * @brief Convert a integer written in a C string format to int type.
 *
 * @param vetc 	C string integer
 * @param v 	integer output
 */
void charvet2type(const char* vetc, int& v);

/**
 * @brief Convert an integer written in a C string format to uint type.
 *
 * @param vetc C string integer
 * @param v uint integer output
 */
void charvet2type(const char* vetc, uint& v);

/**
 * @brief Convert a integer written in a C string format to long int type.
 *
 * @param vetc	C string integer
 * @param v		long int integer output
 */
void charvet2type(const char* vetc, long int& v);

/**
 * @brief Convert a integer written in a C string format to long int type.
 *
 * @param vetc	C string integer
 * @param v		long int integer output
 */
void charvet2type(const char* vetc, unsigned long int& v);

/**
 * @brief Convert a float number written in a C string format to double type.
 *
 * @param vetc		C string float
 * @param theList	double output
 */
void charvet2type(const char* vetc, double& v);

/**
 * @brief Convert a list of floats in CSV format to a std::std::list<double>
 * Takes as input a C string list of integers in CSV format (numbers separated
 * by comma ) and converts it to a std::std::list<double>
 *
 * @param vetc		C string of integers in CSV format
 * @param theList	an empty list in the format std::std::list<double>
 */
void charvet2type(const char* vetc, std::list<double>& theList);

/**
 * @brief Convert a list of integer in CSV format to a std::std::list<int>
 * Takes as input a C string list of integers in CSV format (numbers separated
 * by comma ) and converts it to a std::std::list<int>
 *
 * @param vetc		C string of integers in CSV format
 * @param theList	an empty list in the format std::std::list<int>
 */
void charvet2type(const char* vetc, std::list<int>& theList);

/**
 * @brief Convert a list of integer in CSV format to a std::std::list<long int>
 * Takes as input a C string list of integers in CSV format (numbers separated
 * by comma ) and converts it to a std::std::list<long int>
 *
 * @param vetc		C string of integers in CSV format
 * @param theList	an empty list in the format std::std::list<long int>
 */
void charvet2type(const char* vetc, std::list<long int>& theList);

/**
 * @brief Convert a list of integer in CSV format to a std::std::list<uint>
 * Takes as input a C string list of integers in CSV format (numbers separated
 * by comma ) and converts it to a std::std::list<unsigned  int>
 *
 * @param vetc		C string of integers in CSV format
 * @param theList	an empty list in the format std::std::list<long int>
 */
void charvet2type(const char* vetc, std::list<uint>& theList);

/**
 * @brief Converts a list of integers in CSV format to a std::vector<long int>.
 * @param vetc C string of integers separated by ',', ';' or ' '.
 * @param theVector Vector to which the values are appended.
 */
void charvet2type(const char* vetc, std::vector<long int>& theVector);
//void charvet2type(const char* vetc, std::vector<unsigned long int>& theVector);
/**
 * @brief Converts a list of integers in CSV format to a std::vector<int>.
 * @param vetc C string of integers separated by ',', ';' or ' '.
 * @param theVector Vector to which the values are appended.
 */
void charvet2type(const char* vetc, std::vector<int>& theVector);
/**
 * @brief Converts a list of integers in CSV format to a std::vector<uint>.
 * @param vetc C string of integers separated by ',', ';' or ' '.
 * @param theVector Vector to which the values are appended.
 */
void charvet2type(const char* vetc, std::vector<uint>& theVector);
//void charvet2type(const char* vetc, std::vector<uint>& theVector);
/**
 * @brief Converts a list of floats in CSV format to a std::vector<double>.
 * @param vetc C string of numbers separated by ',', ';' or ' '.
 * @param theVector Vector to which the values are appended.
 */
void charvet2type(const char* vetc, std::vector<double>& theVector);

/**
 * @brief Pint a list of any type in the standard output.
 * @param theList List to print; the current implementation only compiles for std::list<int>.
 */
template<typename T>
void printList(std::list<T>& theList);

/**
 * @brief Prints a list of doubles to standard output, with 10 significant digits.
 * @param theList List to print.
 */
void printList(std::list<double>& theList);

/**
 * @brief check if the character c is a delimiter. Delimiters default are ',',
 * ';' and ' '(white space).
 * @param c char to be tested
 * @return true if it is a delimiter
 */
bool delimiter(char c);

/**
 * @brief Check if the character c is a delimiter.Demilimiter is specified as
 * second argument.
 * @param c 	char to be tested
 * @param d 	true if it is a delimiter
 * @return True if c equals d.
 */
bool delimiter(char c, const char& d);

/**
 * @brief Calc a cumulative distribution of a dataset
 * @param dataSample
 * @param cumulativeDat
 */
//template<typename T> void cumulativeDistribution(std::list<T>& dataSample,
//		std::list<T>* cumulativeDat);
/**
 * @brief Computes the cumulative sum of a dataset: the i-th output element
 * is the sum of the first i+1 input elements.
 * @param dataSample Input values.
 * @param cumulativeDat Output list; the cumulative values are appended to it.
 */
void cumulativeDistribution(std::list<double>& dataSample,
		std::list<double>* cumulativeDat);

/**
 * @brief Test if the text file being read is empty
 *
 * @param pFile text file
 * @return true if it is empty, false otherwise
 */
bool isFileEmpty(std::ifstream& pFile);

/**
 * @brief  Split a C string into tokens
 * @param a_str String to split; it is modified (strtok).
 * @param a_delim Delimiter character.
 * @return Null-terminated array of newly allocated tokens (malloc/strdup);
 *         the caller must free each token and the array.
 */
char** str_split(char* a_str, const char a_delim);

/**
 * @brief Multiplies every element of a list by a scalar, in place.
 * @param theList List to scale.
 * @param scalar Multiplication factor.
 */
void scalar_product(std::list<double>& theList, double scalar);

/**
 * @brief Compares two doubles with an absolute tolerance.
 * @param a First value.
 * @param b Second value.
 * @param epsilon Absolute tolerance.
 * @return True if |a - b| < epsilon.
 */
bool isEquals(double a, double b, double epsilon = 0.001);

//void printList(std::list<double>& theList, uint precision = 10);

#ifdef _TESTS_FLAG
////////////////////////////////////////////////////////////////////////////////
/// Tests
////////////////////////////////////////////////////////////////////////////////

/**
 * @brief execute unity tests
 */
void cfunctions_unitytests();

/**
 * Uniy test function
 * @return true if succed
 */
bool test_delimiter();

/**
 * Unity test function
 * @return true if succed
 */
bool test_charvet2type();

/**
 * Unity test function
 * @return true if succed
 */
bool test_cumulativeDistribution();

/**
 * Unity test function
 * @return true if succed
 */
bool test_list2str();

/**
 * Unity test function
 * @return true if succed
 */
bool test_scalar_prod();

#endif // _TESTS_FLAG

} // namespace utils
} // namespace simitar

#endif /* CFUNCTIONS_H_ */
