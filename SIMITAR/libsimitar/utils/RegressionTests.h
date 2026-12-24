/*
 * RegressionTests.h
 *
 *  Created on: 4 de abr de 2017
 *      Author: anderson
 */

#ifndef REGRESSIONTESTS_H_
#define REGRESSIONTESTS_H_

#define HLINE "----------"
#define TAB "::"

#include <string>
#include <iostream>
#include <cmath>
#include <list>

using std::string;
using std::endl;
using std::cout;
using std::cin;
using std::list;

namespace simitar
{
namespace utils
{

/**
 * @brief Formats a log message, preceded by the local date and time.
 * @param msg Message text.
 * @return The message as "YYYY-MM-DD HH:MM:SS msg".
 */
string strLog(const string& msg);
/**
 * @brief Prints a value on the standard output, followed by a new line.
 * @param output Value to print.
 */
template<typename T>
void printLog(T output)
{
	cout << output << endl;
}

/**
 * @brief Helpers for the regression tests of the library classes: headers,
 * pass/fail lines and tolerant comparison of floating-point values.
 */
class RegressionTests
{
public:
	/**
	 * @brief Default constructor.
	 */
	RegressionTests();
	/**
	 * @brief Destructor.
	 */
	virtual ~RegressionTests();
	/**
	 * @brief Prints a test header (the test name between two horizontal lines) to stdout.
	 * @param testName Name of the test or class under test.
	 */
	void printHeader(string testName);
	/**
	 * @brief Prints a test name followed by "ok" or "failed" to stdout.
	 * @param testName Name of the test.
	 * @param result Test result.
	 */
	void printTestResult(string testName, bool result);
	/**
	 * @brief Compares two doubles with an absolute tolerance of 1e-5.
	 * @param val1 First value.
	 * @param val2 Second value.
	 * @return True if |val1 - val2| <= 1e-5.
	 */
	static bool compareDouble(double val1, double val2);
	/**
	 * @brief Compares two doubles with a given absolute tolerance.
	 * @param val1 First value.
	 * @param val2 Second value.
	 * @param acErr Accepted absolute error.
	 * @return True if |val1 - val2| <= acErr.
	 */
	static bool compareDouble(double val1, double val2, double acErr);

private:

	// Returns true if the first size elements of both arrays are equal.
	template<typename T> bool isEqual(const T* vet1, const T* vet2,
			const int size);

	// Returns true if both values are equal.
	template<typename T> bool isEqual(const T val1, const T val2);

	// Prints msg and waits for the user to type something.
	void wait_int(string msg);

	// Waits for the user to type something, with a default message.
	void wait_int();

	// Prints a list of doubles to stdout.
	void print(list<double>& theList);

	// Prints a list of integers to stdout.
	void print(list<int>& theList);

};

/**
 * @brief Prints a value followed by " @ " and the name of the calling function.
 * @param output Value to print.
 * @param pretty_function Name of the calling function (e.g. __PRETTY_FUNCTION__).
 */
template<typename T>
void printLog(T output, const string& pretty_function)
{
	cout << output << " @ " << pretty_function << endl;
}

//string strLog(const string& msg, const string& pretty_function)
//{
//	string strf = pretty_function;
//	string strout = msg + " @ " + strf;
//	return (strout);
//}

} // namespace utils
} // namespace simitar

#endif /* REGRESSIONTESTS_H_ */
