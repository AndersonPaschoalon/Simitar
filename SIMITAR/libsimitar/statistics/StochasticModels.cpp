/*
 * StochasticModels.cpp
 *
 * The distribution families (Strategy) and the model registry.
 */

#include <cmath>
#include <limits>

#include "statistics/StochasticModels.h"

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

/// p1 = shape alpha, p2 = scale beta
class WeibullFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "weibull";
	}
	const char* parameters() const
	{
		return "shape alpha, scale beta";
	}
	double pdf(double x, double alpha, double beta) const
	{
		if (x < 0)
		{
			return 0.0;
		}
		return (alpha / std::pow(beta, alpha)) * std::pow(x, alpha - 1.0)
				* std::exp(-(std::pow(x / beta, alpha)));
	}
	double sample(std::mt19937_64& engine, double alpha, double beta) const
	{
		if (!(alpha > 0.0 && beta > 0.0))
		{
			return 0.0;
		}
		// inverse CDF of 1 - exp(-(x/beta)^alpha)
		return beta * std::pow(-std::log(uniformOpen(engine)), 1.0 / alpha);
	}
};

/// p1 = mean mu, p2 = standard deviation sigma
class NormalFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "normal";
	}
	const char* parameters() const
	{
		return "mean mu, standard deviation sigma";
	}
	double pdf(double x, double mu, double sigma) const
	{
		return 1 / (std::sqrt(2 * PI) * sigma)
				* std::exp(-0.5 * std::pow((x - mu) / sigma, 2));
	}
	double sample(std::mt19937_64& engine, double mu, double sigma) const
	{
		if (sigma == 0.0)
		{
			return mu;
		}
		return positiveDraw<std::normal_distribution<double> >(engine, mu,
				std::fabs(sigma));
	}
};

/// p1 = rate lambda
class ExponentialFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "exponential";
	}
	const char* parameters() const
	{
		return "rate lambda";
	}
	double pdf(double x, double lambda, double) const
	{
		return (x >= 0) ? lambda * std::exp(-lambda * x) : 0.0;
	}
	double sample(std::mt19937_64& engine, double lambda, double) const
	{
		return (lambda > 0.0) ? -std::log(uniformOpen(engine)) / lambda : 0.0;
	}
};

/// p1 = shape alpha, p2 = scale xm
class ParetoFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "pareto";
	}
	const char* parameters() const
	{
		return "shape alpha, scale xm";
	}
	double pdf(double x, double alpha, double xm) const
	{
		return (x >= xm) ? alpha * std::pow(xm, alpha) / std::pow(x, alpha + 1.0) :
							0.0;
	}
	double sample(std::mt19937_64& engine, double alpha, double xm) const
	{
		if (!(alpha > 0.0 && xm > 0.0))
		{
			return 0.0;
		}
		// inverse CDF of 1 - (xm/x)^alpha
		return xm / std::pow(uniformOpen(engine), 1.0 / alpha);
	}
};

/// p1 = scale gamma, p2 = location x0 (note: the scale comes first)
class CauchyFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "cauchy";
	}
	const char* parameters() const
	{
		return "scale gamma, location x0";
	}
	double pdf(double x, double gamma, double x0) const
	{
		return 1 / (PI * gamma)
				* (std::pow(gamma, 2) / (std::pow(x - x0, 2) + std::pow(gamma, 2)));
	}
	double sample(std::mt19937_64& engine, double gamma, double x0) const
	{
		return positiveDraw<std::cauchy_distribution<double> >(engine, x0,
				std::fabs(gamma));
	}
};

/// p1 = mu, p2 = sigma, the mean and standard deviation of log(x)
class LognormalFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "lognormal";
	}
	const char* parameters() const
	{
		return "mu and sigma of log(x)";
	}
	double pdf(double x, double mu, double sigma) const
	{
		if (!(x > 0.0))
		{
			return 0.0;
		}
		double z = (std::log(x) - mu) / sigma;
		return std::exp(-0.5 * z * z) / (x * sigma * std::sqrt(2 * PI));
	}
	double sample(std::mt19937_64& engine, double mu, double sigma) const
	{
		if (!(sigma > 0.0))
		{
			return std::exp(mu);
		}
		std::lognormal_distribution<double> dist(mu, sigma);
		return dist(engine);
	}
};

/// p1 = shape k, p2 = scale theta
class GammaFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "gamma";
	}
	const char* parameters() const
	{
		return "shape k, scale theta";
	}
	double pdf(double x, double k, double theta) const
	{
		if (!(x > 0.0))
		{
			return 0.0;
		}
		return std::exp(
				(k - 1.0) * std::log(x) - x / theta - std::lgamma(k)
						- k * std::log(theta));
	}
	double sample(std::mt19937_64& engine, double k, double theta) const
	{
		if (!(k > 0.0 && theta > 0.0))
		{
			return 0.0;
		}
		std::gamma_distribution<double> dist(k, theta);
		return dist(engine);
	}
};

/// p1 = the value; it has no density
class ConstantFamily: public DistributionFamily
{
public:
	const char* name() const
	{
		return "constant";
	}
	const char* parameters() const
	{
		return "value";
	}
	double pdf(double, double, double) const
	{
		return std::numeric_limits<double>::quiet_NaN();
	}
	double sample(std::mt19937_64&, double value, double) const
	{
		return value;
	}
};

const WeibullFamily weibull;
const NormalFamily normal;
const ExponentialFamily exponential;
const ParetoFamily pareto;
const CauchyFamily cauchy;
const LognormalFamily lognormal;
const GammaFamily gamma_;
const ConstantFamily constant;

/// The model registry: one row per model.
const StochasticModelInfo REGISTRY[] =
{
{ WEIBULL, "weibull", &weibull },
{ WEIBULL_WEIGHTED, "weibull-wls", &weibull },
{ NORMAL, "normal", &normal },
{ EXPONENTIAL, "exponential", &exponential },
{ EXPONENTIAL_MEAN, "exponential-me", &exponential },
{ EXPONENTIAL_LINEAR_REGRESSION, "exponential-lr", &exponential },
{ EXPONENTIAL_WEIGHTED, "exponential-wls", &exponential },
{ PARETO, "pareto", &pareto },
{ PARETO_LINEAR_REGRESSION, "pareto-lr", &pareto },
{ PARETO_WEIGHTED, "pareto-wls", &pareto },
{ PARETO_MAXIMUM_LIKEHOOD, "pareto-ml", &pareto },
{ CAUCHY, "cauchy", &cauchy },
{ CAUCHY_WEIGHTED, "cauchy-wls", &cauchy },
{ LOGNORMAL, "lognormal", &lognormal },
{ GAMMA, "gamma", &gamma_ },
{ CONSTANT, "constant", &constant },
{ SINGLE_PACKET, "single-packet", NULL },
{ NO_MODEL, "no-model-selected", NULL } };

const size_t REGISTRY_SIZE = sizeof(REGISTRY) / sizeof(REGISTRY[0]);

} // namespace

const StochasticModelInfo& stochasticModelInfo(stochastic_functions id)
{
	for (size_t i = 0; i < REGISTRY_SIZE; i++)
	{
		if (REGISTRY[i].id == id)
		{
			return REGISTRY[i];
		}
	}
	return stochasticModelInfo(NO_MODEL);
}

const StochasticModelInfo* stochasticModelInfo(const std::string& label)
{
	for (size_t i = 0; i < REGISTRY_SIZE; i++)
	{
		if (label == REGISTRY[i].label)
		{
			return &REGISTRY[i];
		}
	}
	return NULL;
}

const DistributionFamily* distributionFamily(const std::string& name)
{
	for (size_t i = 0; i < REGISTRY_SIZE; i++)
	{
		if (REGISTRY[i].family != NULL && name == REGISTRY[i].family->name())
		{
			return REGISTRY[i].family;
		}
	}
	return NULL;
}

} // namespace statistics
} // namespace simitar
