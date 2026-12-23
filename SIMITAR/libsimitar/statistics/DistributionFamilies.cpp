/*
 * DistributionFamilies.cpp
 */

#include <cmath>
#include <limits>

#include "statistics/DistributionFamilies.h"

namespace simitar
{
namespace statistics
{

namespace
{

const double PI = 3.14159265358979323846;

// Rejection attempts for the families truncated at zero, before giving up.
const int MAX_REJECTIONS = 64;

/// uniform on the open interval (0, 1): safe for log() and pow(u, -1/a)
double uniformOpen(std::mt19937_64& engine)
{
	std::uniform_real_distribution<double> unif(
			std::numeric_limits<double>::min(), 1.0);
	return unif(engine);
}

/// Draw from a distribution truncated at zero, by rejection. A new
/// distribution object is made at each attempt: std::normal_distribution
/// keeps the second value of each pair it draws, and the generators have
/// always drawn this way, so a seed keeps giving the same traffic.
template<typename Distribution>
double positiveDraw(std::mt19937_64& engine, double a, double b)
{
	for (int i = 0; i < MAX_REJECTIONS; i++)
	{
		Distribution dist(a, b);
		double value = dist(engine);
		if (value >= 0.0 && !std::isinf(value))
		{
			return value;
		}
	}
	return 0.0;
}

} // namespace

const char* WeibullFamily::name() const
{
	return "weibull";
}

const char* WeibullFamily::parameters() const
{
	return "shape alpha, scale beta";
}

double WeibullFamily::pdf(double x, double alpha, double beta) const
{
	if (x < 0)
	{
		return 0.0;
	}
	return (alpha / std::pow(beta, alpha)) * std::pow(x, alpha - 1.0)
			* std::exp(-(std::pow(x / beta, alpha)));
}

double WeibullFamily::sample(std::mt19937_64& engine, double alpha, double beta) const
{
	if (!(alpha > 0.0 && beta > 0.0))
	{
		return 0.0;
	}
	// inverse CDF of 1 - exp(-(x/beta)^alpha)
	return beta * std::pow(-std::log(uniformOpen(engine)), 1.0 / alpha);
}

const char* NormalFamily::name() const
{
	return "normal";
}

const char* NormalFamily::parameters() const
{
	return "mean mu, standard deviation sigma";
}

double NormalFamily::pdf(double x, double mu, double sigma) const
{
	return 1 / (std::sqrt(2 * PI) * sigma)
			* std::exp(-0.5 * std::pow((x - mu) / sigma, 2));
}

double NormalFamily::sample(std::mt19937_64& engine, double mu, double sigma) const
{
	if (sigma == 0.0)
	{
		return mu;
	}
	return positiveDraw<std::normal_distribution<double> >(engine, mu,
			std::fabs(sigma));
}

const char* ExponentialFamily::name() const
{
	return "exponential";
}

const char* ExponentialFamily::parameters() const
{
	return "rate lambda";
}

double ExponentialFamily::pdf(double x, double lambda, double) const
{
	return (x >= 0) ? lambda * std::exp(-lambda * x) : 0.0;
}

double ExponentialFamily::sample(std::mt19937_64& engine, double lambda, double) const
{
	return (lambda > 0.0) ? -std::log(uniformOpen(engine)) / lambda : 0.0;
}

const char* ParetoFamily::name() const
{
	return "pareto";
}

const char* ParetoFamily::parameters() const
{
	return "shape alpha, scale xm";
}

double ParetoFamily::pdf(double x, double alpha, double xm) const
{
	return (x >= xm) ? alpha * std::pow(xm, alpha) / std::pow(x, alpha + 1.0) :
						0.0;
}

double ParetoFamily::sample(std::mt19937_64& engine, double alpha, double xm) const
{
	if (!(alpha > 0.0 && xm > 0.0))
	{
		return 0.0;
	}
	// inverse CDF of 1 - (xm/x)^alpha
	return xm / std::pow(uniformOpen(engine), 1.0 / alpha);
}

const char* CauchyFamily::name() const
{
	return "cauchy";
}

const char* CauchyFamily::parameters() const
{
	return "scale gamma, location x0";
}

double CauchyFamily::pdf(double x, double gamma, double x0) const
{
	return 1 / (PI * gamma)
			* (std::pow(gamma, 2) / (std::pow(x - x0, 2) + std::pow(gamma, 2)));
}

double CauchyFamily::sample(std::mt19937_64& engine, double gamma, double x0) const
{
	return positiveDraw<std::cauchy_distribution<double> >(engine, x0,
			std::fabs(gamma));
}

const char* LognormalFamily::name() const
{
	return "lognormal";
}

const char* LognormalFamily::parameters() const
{
	return "mu and sigma of log(x)";
}

double LognormalFamily::pdf(double x, double mu, double sigma) const
{
	if (!(x > 0.0))
	{
		return 0.0;
	}
	double z = (std::log(x) - mu) / sigma;
	return std::exp(-0.5 * z * z) / (x * sigma * std::sqrt(2 * PI));
}

double LognormalFamily::sample(std::mt19937_64& engine, double mu, double sigma) const
{
	if (!(sigma > 0.0))
	{
		return std::exp(mu);
	}
	std::lognormal_distribution<double> dist(mu, sigma);
	return dist(engine);
}

const char* GammaFamily::name() const
{
	return "gamma";
}

const char* GammaFamily::parameters() const
{
	return "shape k, scale theta";
}

double GammaFamily::pdf(double x, double k, double theta) const
{
	if (!(x > 0.0))
	{
		return 0.0;
	}
	return std::exp(
			(k - 1.0) * std::log(x) - x / theta - std::lgamma(k)
					- k * std::log(theta));
}

double GammaFamily::sample(std::mt19937_64& engine, double k, double theta) const
{
	if (!(k > 0.0 && theta > 0.0))
	{
		return 0.0;
	}
	std::gamma_distribution<double> dist(k, theta);
	return dist(engine);
}

const char* ConstantFamily::name() const
{
	return "constant";
}

const char* ConstantFamily::parameters() const
{
	return "value";
}

double ConstantFamily::pdf(double, double, double) const
{
	return std::numeric_limits<double>::quiet_NaN();
}

double ConstantFamily::sample(std::mt19937_64&, double value, double) const
{
	return value;
}

} // namespace statistics
} // namespace simitar
