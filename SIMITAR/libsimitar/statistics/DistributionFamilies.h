/*
 * DistributionFamilies.h
 *
 * The distribution families of the stochastic models (Strategy, see
 * StochasticModels.h): the density of each distribution, used by the
 * information criteria, and the way to draw a value from it, used by the
 * traffic generators.
 */

#ifndef DISTRIBUTIONFAMILIES_H_
#define DISTRIBUTIONFAMILIES_H_

#include <random>

#include "statistics/StochasticModels.h"

namespace simitar
{
namespace statistics
{

/// p1 = shape alpha, p2 = scale beta
class WeibullFamily: public DistributionFamily
{
public:
	/// @return the family name, "weibull"
	const char* name() const;
	/// @return the parameter description, "shape alpha, scale beta"
	const char* parameters() const;
	/**
	 * @brief Weibull density; zero for x < 0.
	 * @param x the value (same unit as the scale)
	 * @param alpha shape (p1)
	 * @param beta scale (p2)
	 * @return the density at x
	 */
	double pdf(double x, double alpha, double beta) const;
	/**
	 * @brief Draws one value by inversion of the CDF 1 - exp(-(x/beta)^alpha).
	 * Returns zero if alpha or beta is not positive.
	 * @param engine the pseudo-random engine
	 * @param alpha shape (p1)
	 * @param beta scale (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double alpha, double beta) const;
};

/// p1 = mean mu, p2 = standard deviation sigma
class NormalFamily: public DistributionFamily
{
public:
	/// @return the family name, "normal"
	const char* name() const;
	/// @return the parameter description, "mean mu, standard deviation sigma"
	const char* parameters() const;
	/**
	 * @brief Normal density.
	 * @param x the value
	 * @param mu mean (p1)
	 * @param sigma standard deviation (p2)
	 * @return the density at x
	 */
	double pdf(double x, double mu, double sigma) const;
	/**
	 * @brief Draws one value from the normal distribution truncated at zero,
	 * by rejection (|sigma| is used; zero after 64 rejected attempts).
	 * Returns mu when sigma is zero.
	 * @param engine the pseudo-random engine
	 * @param mu mean (p1)
	 * @param sigma standard deviation (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double mu, double sigma) const;
};

/// p1 = rate lambda
class ExponentialFamily: public DistributionFamily
{
public:
	/// @return the family name, "exponential"
	const char* name() const;
	/// @return the parameter description, "rate lambda"
	const char* parameters() const;
	/**
	 * @brief Exponential density; zero for x < 0. The second parameter (p2)
	 * is unused.
	 * @param x the value (inverse unit of the rate)
	 * @param lambda rate (p1)
	 * @return the density at x
	 */
	double pdf(double x, double lambda, double) const;
	/**
	 * @brief Draws one value by inversion of the CDF. Returns zero if lambda
	 * is not positive. The second parameter (p2) is unused.
	 * @param engine the pseudo-random engine
	 * @param lambda rate (p1)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double lambda, double) const;
};

/// p1 = shape alpha, p2 = scale xm
class ParetoFamily: public DistributionFamily
{
public:
	/// @return the family name, "pareto"
	const char* name() const;
	/// @return the parameter description, "shape alpha, scale xm"
	const char* parameters() const;
	/**
	 * @brief Pareto density; zero for x < xm.
	 * @param x the value
	 * @param alpha shape (p1)
	 * @param xm scale, the minimum value (p2)
	 * @return the density at x
	 */
	double pdf(double x, double alpha, double xm) const;
	/**
	 * @brief Draws one value by inversion of the CDF 1 - (xm/x)^alpha.
	 * Returns zero if alpha or xm is not positive.
	 * @param engine the pseudo-random engine
	 * @param alpha shape (p1)
	 * @param xm scale, the minimum value (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double alpha, double xm) const;
};

/// p1 = scale gamma, p2 = location x0 (note: the scale comes first)
class CauchyFamily: public DistributionFamily
{
public:
	/// @return the family name, "cauchy"
	const char* name() const;
	/// @return the parameter description, "scale gamma, location x0"
	const char* parameters() const;
	/**
	 * @brief Cauchy density.
	 * @param x the value
	 * @param gamma scale (p1)
	 * @param x0 location (p2)
	 * @return the density at x
	 */
	double pdf(double x, double gamma, double x0) const;
	/**
	 * @brief Draws one value from the Cauchy distribution truncated at zero,
	 * by rejection (|gamma| is used; zero after 64 rejected attempts).
	 * @param engine the pseudo-random engine
	 * @param gamma scale (p1)
	 * @param x0 location (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double gamma, double x0) const;
};

/// p1 = mu, p2 = sigma, the mean and standard deviation of log(x)
class LognormalFamily: public DistributionFamily
{
public:
	/// @return the family name, "lognormal"
	const char* name() const;
	/// @return the parameter description, "mu and sigma of log(x)"
	const char* parameters() const;
	/**
	 * @brief Lognormal density; zero for x <= 0.
	 * @param x the value
	 * @param mu mean of log(x) (p1)
	 * @param sigma standard deviation of log(x) (p2)
	 * @return the density at x
	 */
	double pdf(double x, double mu, double sigma) const;
	/**
	 * @brief Draws one value from the lognormal distribution. Returns exp(mu)
	 * if sigma is not positive.
	 * @param engine the pseudo-random engine
	 * @param mu mean of log(x) (p1)
	 * @param sigma standard deviation of log(x) (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double mu, double sigma) const;
};

/// p1 = shape k, p2 = scale theta
class GammaFamily: public DistributionFamily
{
public:
	/// @return the family name, "gamma"
	const char* name() const;
	/// @return the parameter description, "shape k, scale theta"
	const char* parameters() const;
	/**
	 * @brief Gamma density; zero for x <= 0.
	 * @param x the value
	 * @param k shape (p1)
	 * @param theta scale (p2)
	 * @return the density at x
	 */
	double pdf(double x, double k, double theta) const;
	/**
	 * @brief Draws one value from the gamma distribution. Returns zero if k
	 * or theta is not positive.
	 * @param engine the pseudo-random engine
	 * @param k shape (p1)
	 * @param theta scale (p2)
	 * @return the drawn value
	 */
	double sample(std::mt19937_64& engine, double k, double theta) const;
};

/// p1 = the value; it has no density
class ConstantFamily: public DistributionFamily
{
public:
	/// @return the family name, "constant"
	const char* name() const;
	/// @return the parameter description, "value"
	const char* parameters() const;
	/**
	 * @brief A constant has no density.
	 * @return always NaN
	 */
	double pdf(double, double, double) const;
	/**
	 * @brief Returns the constant value; the engine and p2 are unused.
	 * @param value the constant (p1)
	 * @return value
	 */
	double sample(std::mt19937_64&, double value, double) const;
};

} // namespace statistics
} // namespace simitar

#endif /* DISTRIBUTIONFAMILIES_H_ */
