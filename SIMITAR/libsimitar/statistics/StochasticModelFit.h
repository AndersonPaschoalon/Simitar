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
 * @brief Information criterion used to rank the fitted models (the lower,
 * the better).
 */
typedef enum information_criterion_enum
{
	AIC, BIC
} information_criterion;

/**
 * @brief A fitted stochastic model: its identifier (stochastic_functions),
 * its two parameters (p1, p2, as defined by its DistributionFamily) and its
 * AIC and BIC. Models compare by the selected information criterion.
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

	/**
	 * @brief Creates a stochastic model from its label (see set()).
	 *
	 * @param modelStr label of the model, as written in the Compact Trace
	 * Descriptor (e.g. "weibull"); NO_MODEL if unknown
	 * @param param1 first parameter
	 * @param param2 second parameter (zero if unused)
	 * @param aic Akaike information criterion
	 * @param bic Bayesian information criterion
	 */
	StochasticModelFit(char* modelStr, double param1, double param2, double aic,
			double bic);

	/**
	 * @brief Creates a stochastic model from its label (see set()).
	 *
	 * @param modelStr label of the model, as written in the Compact Trace
	 * Descriptor (e.g. "weibull"); NO_MODEL if unknown
	 * @param param1 first parameter
	 * @param param2 second parameter (zero if unused)
	 * @param aic Akaike information criterion
	 * @param bic Bayesian information criterion
	 */
	StochasticModelFit(const std::string& modelStr, double param1, double param2,
			double aic, double bic);

	/**
	 * @brief Akaike information criterion of the fit.
	 * @return the AIC (NaN for a default-constructed model)
	 */
	double aic() const;
	/**
	 * @brief Bayesian information criterion of the fit.
	 * @return the BIC (NaN for a default-constructed model)
	 */
	double bic() const;
	/**
	 * @return the label of the model, as written in the Compact Trace
	 * Descriptor (e.g. "weibull")
	 */
	std::string strModelName() const;

	// <TESTED>
	/**
	 * @brief Copies the label of the model into a C string.
	 * @param cStr output buffer, large enough for the label
	 */
	void strModelName(char* cStr) const;
	/**
	 * @return the identifier of the model
	 */
	stochastic_functions modelName() const;

	/**
	 * @return the first parameter (p1)
	 */
	double param1() const;

	/**
	 * @return the second parameter (p2; zero if unused)
	 */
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
	 * @param modelStr label of the model (e.g. "weibull")
	 * @param param1 first parameter
	 * @param param2 second parameter (zero if unused)
	 * @param aic Akaike information criterion
	 * @param bic Bayesian information criterion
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
	 * @param modelStr label of the model (e.g. "weibull")
	 * @param param1 first parameter
	 * @param param2 second parameter (zero if unused)
	 * @param aic Akaike information criterion
	 * @param bic Bayesian information criterion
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
	 * @param infoCrit AIC or BIC (the default is AIC)
	 */
	void setInforCriterion(information_criterion infoCrit);

	/**
	 * @brief Compares by the selected information criterion of this model.
	 * @param smf the other model
	 * @return true if this criterion is lower (better) than the one of smf
	 */
	bool operator <(const StochasticModelFit& smf) const;

	/**
	 * @brief Compares by the selected information criterion of this model.
	 * @param smf the other model
	 * @return true if this criterion is greater (worse) than the one of smf
	 */
	bool operator >(const StochasticModelFit& smf) const;

	/**
	 * @brief Copy constructor.
	 *
	 * @param other the model to copy
	 */
	StochasticModelFit(const StochasticModelFit& other);

	/**
	 * @brief Copy assignment, including the selected information criterion.
	 *
	 * @param other the model to copy
	 * @return this model
	 */
	StochasticModelFit& operator=(const StochasticModelFit& other) noexcept;

	/**
	 * @brief Prints the label, the parameters, the AIC and the BIC to stdout.
	 */
	void print() const;

	/**
	 * @brief Runs the unit tests of the class.
	 */
	void unity_tests();

private:

	/**
	 * @brief Draws one value from the model, seeded with the current time.
	 *
	 * @return the drawn value; zero for models without values
	 */
	double getRandom();

	/**
	 * @brief Draws one value from the model with a new engine.
	 *
	 * @param seed seed of the std::mt19937_64 engine
	 * @return the drawn value; zero for models without values
	 */
	double getRandom(unsigned seed);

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
	// unit test of set()
	bool test_set();

	// visual test of getRandom()
	bool test_ramdom();
};

//int compareBic(const void* a, const void* b);
//int compareAic(const void* a, const void* b);

} // namespace statistics
} // namespace simitar

#endif /* STOCHASTICMODELFIT_H_ */
