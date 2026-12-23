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
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double alpha, double beta) const;
	double sample(std::mt19937_64& engine, double alpha, double beta) const;
};

/// p1 = mean mu, p2 = standard deviation sigma
class NormalFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double mu, double sigma) const;
	double sample(std::mt19937_64& engine, double mu, double sigma) const;
};

/// p1 = rate lambda
class ExponentialFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double lambda, double) const;
	double sample(std::mt19937_64& engine, double lambda, double) const;
};

/// p1 = shape alpha, p2 = scale xm
class ParetoFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double alpha, double xm) const;
	double sample(std::mt19937_64& engine, double alpha, double xm) const;
};

/// p1 = scale gamma, p2 = location x0 (note: the scale comes first)
class CauchyFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double gamma, double x0) const;
	double sample(std::mt19937_64& engine, double gamma, double x0) const;
};

/// p1 = mu, p2 = sigma, the mean and standard deviation of log(x)
class LognormalFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double mu, double sigma) const;
	double sample(std::mt19937_64& engine, double mu, double sigma) const;
};

/// p1 = shape k, p2 = scale theta
class GammaFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double x, double k, double theta) const;
	double sample(std::mt19937_64& engine, double k, double theta) const;
};

/// p1 = the value; it has no density
class ConstantFamily: public DistributionFamily
{
public:
	const char* name() const;
	const char* parameters() const;
	double pdf(double, double, double) const;
	double sample(std::mt19937_64&, double value, double) const;
};

} // namespace statistics
} // namespace simitar

#endif /* DISTRIBUTIONFAMILIES_H_ */
