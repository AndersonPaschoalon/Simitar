/*
 * StochasticModelFit.h
 *
 *  Created on: 6 de nov de 2016
 *      Author: apaschoalon
 */

#ifndef STOCHASTICMODELFIT_H_
#define STOCHASTICMODELFIT_H_

#include <cmath>
#include <cfloat>
#include <armadillo>
#include <string>
#include <string.h>
#include <math.h>
#include <random>
#include <chrono>

#include "core/Defines.h"
#include "statistics/StochasticModels.h"
#include "utils/RegressionTests.h"

using namespace arma;

namespace simitar
{
namespace statistics
{
using utils::RegressionTests;


/**
 *
 */
typedef enum information_criterion_enum
{
	AIC, BIC
} information_criterion;

/**
 *
 */
class StochasticModelFit
{
public:
	/**
	 * @brief Creates a not void stochastic model
	 */
	StochasticModelFit();

	/**
	 * @brief Create a stochastic model.
	 * Creates a stochastic model, with its name (enum stochastic_functions
	 * type, std::string or C string format), first and second parameters,
	 * and AIC and BIC criterion. If there is no second parameter, it should
	 * be filled with zero. Currently it supports the follow distributions:
	 *	- Weibull distribution
	 *		\f[
	 *		f(t) = \begin{cases}
	 *				\frac{\alpha}{\beta^\alpha}t^{\alpha - 1}e^{(t/\beta)^{\alpha}}; & t \geq 0 \\
		 *				0; & t < 0
	 *			\end{cases}
	 *		\f]
	 *	- Normal distribution
	 *		\f[
	 *		f(t) =  \frac{1}{\sqrt[]{2\sigma^2}\pi}e^{\frac{(t - \mu)^2}{2\sigma^2}}
	 *		\f]
	 *	- Exponential distribution
	 *		\f[
	 *		f(t) = 	\begin{cases}
	 *					\lambda e^{-\lambda t} ; & t \geq 0  \\
		 *					0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Pareto distibution
	 *		\f[ f(t) =	\begin{cases}
	 *				\frac{
	 *					\alpha t_{m}^\alpha}{t^{\alpha + 1}} ;& t \geq t_{m} \\
		 *					0;& t < t_{m}
	 *				\end{cases}
	 *		\f]
	 *	- Cauchy distribution
	 *		\f[ f(t) = \frac{1}{\pi \gamma}[\frac{\gamma^2}{(t - t_{0})^{2} + \gamma^{2}}] \f]
	 *	On each case, the parameter order follow its alphabetical order.
	 *	The current relationship between parameters are:
	 *
	 *	- Weibull: \f$ (\alpha, \beta ) = (shape, scale) = (param1, param2)\f$;
	 *
	 *	- Normal: \f$ (\mu, \sigma = (mean, standard deviation) = (param1, param2)\f$;
	 *
	 *	- Exponential \f$ (\lambda ) = (rate) = (param1)\f$;
	 *
	 *	- Pareto: \f$( \alpha, x_m) = (shape, scale) = (param1, param2) \f$;
	 *
	 *	- Cauchy: \f$(\gamma, x_0) =  (scale, location) = (param1, param2)\f$.
	 *
	 *  Notice that on Cauchy distribution the first parameter is the scale!
	 *
	 * @param sf stochastic function
	 * @param param1 first parameter (alphabetical order)
	 * @param param2 second parameter (alphabetical order)
	 * @param aic <a href="https://en.wikipedia.org/wiki/Akaike_information_criterion">
	 * 			Akaike information criterion</a>
	 * @param bic <a href="https://en.wikipedia.org/wiki/Bayesian_information_criterion">
	 * 			Bayesian information criterion</a>
	 */
	StochasticModelFit(stochastic_functions sf, double param1, double param2,
			double aic, double bic);

	StochasticModelFit(char* modelStr, double param1, double param2, double aic,
			double bic);

	StochasticModelFit(const std::string& modelStr, double param1, double param2,
			double aic, double bic);

	/**
	 *
	 * @return
	 */
	double aic() const;
	double bic() const;
	std::string strModelName() const;

	// <TESTED>
	void strModelName(char* cStr) const;
	stochastic_functions modelName() const;

	double param1() const;

	double param2() const;

	/**
	 * @brief Set and stochastic model.
	 * Set a stochastic model, with its name (enum stochastic_functions
	 * type, std::string or C string format), first and second parameters,
	 * and AIC and BIC criterion. If there is no second parameter, it should
	 * be filled with zero. Currently it supports the follow distributions:
	 *	- Weibull distribution
	 *		\f[
	 *		f(t) = \begin{cases}
	 *				\frac{\alpha}{\beta^\alpha}t^{\alpha - 1}e^{(t/\beta)^{\alpha}}; & t \geq 0 \\
		 *				0; & t < 0
	 *			\end{cases}
	 *		\f]
	 *	- Normal distribution
	 *		\f[
	 *		f(t) =  \frac{1}{\sqrt[]{2\sigma^2}\pi}e^{\frac{(t - \mu)^2}{2\sigma^2}}
	 *		\f]
	 *	- Exponential distribution
	 *		\f[
	 *		f(t) = 	\begin{cases}
	 *					\lambda e^{-\lambda t} ; & t \geq 0  \\
		 *					0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Pareto distibution
	 *		\f[ f(t) =	\begin{cases}
	 *				\frac{
	 *					\alpha t_{m}^\alpha}{t^{\alpha + 1}} ;& t \geq t_{m} \\
		 *					0;& t < t_{m}
	 *				\end{cases}
	 *		\f]
	 *	- Cauchy distribution
	 *		\f[ f(t) = \frac{1}{\pi \gamma}[\frac{\gamma^2}{(t - t_{0})^{2} + \gamma^{2}}] \f]
	 *	On each case, the parameter order follow its alphabetical order.
	 *	The current relationship between parameters are:
	 *
	 *	- Weibull: \f$ (\alpha, \beta ) = (shape, scale) = (param1, param2)\f$;
	 *
	 *	- Normal: \f$ (\mu, \sigma = (mean, standard deviation) = (param1, param2)\f$;
	 *
	 *	- Exponential \f$ (\lambda ) = (rate) = (param1)\f$;
	 *
	 *	- Pareto: \f$( \alpha, x_m) = (shape, scale) = (param1, param2) \f$;
	 *
	 *	- Cauchy: \f$(\gamma, x_0) =  (scale, location) = (param1, param2)\f$.
	 *
	 *  Notice that on Cauchy distribution the first parameter is the scale!
	 *
	 * @param sf stochastic function
	 * @param param1 first parameter (alphabetical order)
	 * @param param2 second parameter (alphabetical order)
	 * @param aic <a href="https://en.wikipedia.org/wiki/Akaike_information_criterion">
	 * 			Akaike information criterion</a>
	 * @param bic <a href="https://en.wikipedia.org/wiki/Bayesian_information_criterion">
	 * 			Bayesian information criterion</a>
	 */
	void set(stochastic_functions sf, double param1, double param2, double aic,
			double bic);

	/**
	 * @brief Set and stochastic model
	 * Set a stochastic model, with its name (enum stochastic_functions
	 * type, std::string or C string format), first and second parameters,
	 * and AIC and BIC criterion. If there is no second parameter, it should
	 * be filled with zero. Currently it supports the follow distributions:
	 *	- Weibull distribution
	 *		\f[
	 *		f(t) = \begin{cases}
	 *					\frac{\alpha}{\beta^\alpha}t^{\alpha - 1}e^{(t/\beta)^{\alpha}}; & t \geq 0 \\
	 *					0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Normal distribution
	 *		\f[
	 *		f(t) =  \frac{1}{\sqrt[]{2\sigma^2}\pi}e^{\frac{(t - \mu)^2}{2\sigma^2}}
	 *		\f]
	 *	- Exponential distribution
	 *		\f[
	 *		f(t) = 	\begin{cases}
	 *					\lambda e^{-\lambda t} ; & t \geq 0  \\
	 *					 0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Pareto distibution
	 *		\f[
	 *		f(t) =	\begin{cases}
	 *					\frac{\alpha t_{m}^\alpha}{t^{\alpha + 1}} ;& t \geq t_{m}
	 *					\\ 0;& t < t_{m}
	 *				\end{cases}
	 *		\f]
	 *	- Cauchy distribution
	 *		\f[
	 *		f(t) = \frac{1}{\pi \gamma}[\frac{\gamma^2}{(t - t_{0})^{2} + \gamma^{2}}]
	 *		\f]
	 *	On each case, the parameter order follow its alphabetical order.
	 *	The current relationship between parameters are:
	 *	- Weibull: \f$ (\alpha, \beta ) = (shape, scale) = (param1, param2)\f$
	 *	- Normal: \f$ (\mu, \sigma = (mean, standard deviation) = (param1, param2)\f$
	 *	- Exponential \f$ (\lambda ) = (rate) = (param1)\f$
	 *	- Pareto: (\f$ \alpha, x_m) = (shape, scale) = (param1, param2)\f$
	 *	- Cauchy: \f$(\gamma, x_0) =  (scale, location) = (param1, param2)\f$
	 *  Notice that on Cauchy distribution the first parameter is the scale!
	 *
	 * @param modelStr
	 * @param param1
	 * @param param2
	 * @param aic
	 * @param bic
	 * @return 	returns 0 in success, and -1 if the model's name string
	 * 			(modelStr) has a invalid name. In this case, the parameters are
	 * 			setted, and the model name is set to NO_MODEL.
	 */
	int set(char* modelStr, double param1, double param2, double aic,
			double bic);

	/**
	 * @brief Set and stochastic model
	 * Set a stochastic model, with its name (enum stochastic_functions
	 * type, std::string or C string format), first and second parameters,
	 * and AIC and BIC criterion. If there is no second parameter, it should
	 * be filled with zero. Currently it supports the follow distributions:
	 *	- Weibull distribution
	 *		\f[
	 *		f(t) = \begin{cases}
	 *					\frac{\alpha}{\beta^\alpha}t^{\alpha - 1}e^{(t/\beta)^{\alpha}}; & t \geq 0 \\
	 *					0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Normal distribution
	 *		\f[
	 *		f(t) =  \frac{1}{\sqrt[]{2\sigma^2}\pi}e^{\frac{(t - \mu)^2}{2\sigma^2}}
	 *		\f]
	 *	- Exponential distribution
	 *		\f[
	 *		f(t) = 	\begin{cases}
	 *					\lambda e^{-\lambda t} ; & t \geq 0  \\
	 *					 0; & t < 0
	 *				\end{cases}
	 *		\f]
	 *	- Pareto distibution
	 *		\f[
	 *		f(t) =	\begin{cases}
	 *					\frac{\alpha t_{m}^\alpha}{t^{\alpha + 1}} ;& t \geq t_{m}
	 *					\\ 0;& t < t_{m}
	 *				\end{cases}
	 *		\f]
	 *	- Cauchy distribution
	 *		\f[
	 *		f(t) = \frac{1}{\pi \gamma}[\frac{\gamma^2}{(t - t_{0})^{2} + \gamma^{2}}]
	 *		\f]
	 *	On each case, the parameter order follow its alphabetical order.
	 *	The current relationship between parameters are:
	 *	- Weibull: \f$ (\alpha, \beta ) = (shape, scale) = (param1, param2)\f$
	 *	- Normal: \f$ (\mu, \sigma = (mean, standard deviation) = (param1, param2)\f$
	 *	- Exponential \f$ (\lambda ) = (rate) = (param1)\f$
	 *	- Pareto: (\f$ \alpha, x_m) = (shape, scale) = (param1, param2)\f$
	 *	- Cauchy: \f$(\gamma, x_0) =  (scale, location) = (param1, param2)\f$
	 *  Notice that on Cauchy distribution the first parameter is the scale!
	 *
	 * @param modelStr
	 * @param param1
	 * @param param2
	 * @param aic
	 * @param bic
	 * @return 	returns 0 in success, and -1 if the model's name string
	 * 			(modelStr) has a invalid name. In this case, the parameters are
	 * 			setted, and the model name is set to NO_MODEL.
	 */
	int set(const std::string& modelStr, double param1, double param2, double aic,
			double bic);

	/**
	 * Define the information criterion to be uses as comparator ">" and "<"
	 * between models. So, the stochastic models are ordered according this
	 * value.
	 *
	 * @param infoCrit
	 */
	void setInforCriterion(information_criterion infoCrit);

	bool operator <(const StochasticModelFit& smf) const;

	bool operator >(const StochasticModelFit& smf) const;

	/**
	 * @brief
	 *
	 * @param other
	 */
	StochasticModelFit(const StochasticModelFit& other);

	/**
	 * @brief
	 *
	 * @param other
	 * @return
	 */
	StochasticModelFit& operator=(const StochasticModelFit& other) noexcept;

	/**
	 * @brief
	 */
	void print() const;

	/**
	 * @brief
	 *
	 * @return
	 */
	double getRandom();

	/**
	 * @brief
	 *
	 * @param seed
	 * @return
	 */
	double getRandom(unsigned seed);

	void unity_tests();

private:

	////////////////////////////////////////////////////////////////////////////
	/// Members
	////////////////////////////////////////////////////////////////////////////
	stochastic_functions m_modelName;
	double m_aic;
	double m_bic;
	double m_param1;
	double m_param2;
	information_criterion m_infoCrit = AIC;

	////////////////////////////////////////////////////////////////////////////
	/// Constants
	////////////////////////////////////////////////////////////////////////////
	static const char * LABEL_WEIBULL;
	static const char * LABEL_NORMAL;
	static const char * LABEL_EXPONENTIAL;
	static const char * LABEL_EXPONENTIAL_MEAN;
	static const char * LABEL_EXPONENTIAL_LINEAR_REGRESSION;
	static const char * LABEL_PARETO;
	static const char * LABEL_PARETO_LINEAR_REGRESSION;
	static const char * LABEL_PARETO_MAXIMUM_LIKEHOOD;
	static const char * LABEL_CAUCHY;
	static const char * LABEL_CONSTANT;
	static const char * LABEL_SINGLE_PACKET;
	static const char * LABEL_NO_MODEL;

	////////////////////////////////////////////////////////////////////////////
	/// Unity tests
	////////////////////////////////////////////////////////////////////////////
	bool test_set();

	bool test_ramdom();
};

//int compareBic(const void* a, const void* b);
//int compareAic(const void* a, const void* b);

} // namespace statistics
} // namespace simitar

#endif /* STOCHASTICMODELFIT_H_ */
