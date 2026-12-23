/*
 * StochasticSampler.cpp
 */

#include <cmath>
#include <limits>

#include "core/StochasticSampler.h"

namespace simitar
{
namespace core
{

namespace
{
// Rejection attempts for the models truncated at zero, before giving up.
const int MAX_REJECTIONS = 64;

double sanitize(double value)
{
	if (std::isnan(value) || std::isinf(value) || value < 0.0)
	{
		return 0.0;
	}
	return value;
}
}

StochasticSampler::StochasticSampler(std::uint64_t seed) :
		m_engine(seed)
{
}

void StochasticSampler::seed(std::uint64_t seed)
{
	m_engine.seed(seed);
}

double StochasticSampler::uniformOpen()
{
	// uniform on the open interval (0, 1): safe for log() and pow(u, -1/a)
	std::uniform_real_distribution<double> unif(
			std::numeric_limits<double>::min(), 1.0);
	return unif(m_engine);
}

double StochasticSampler::drawNormal(double mu, double sigma)
{
	std::normal_distribution<double> dist(mu, std::fabs(sigma));
	return dist(m_engine);
}

double StochasticSampler::drawCauchy(double gamma, double x0)
{
	std::cauchy_distribution<double> dist(x0, std::fabs(gamma));
	return dist(m_engine);
}

double StochasticSampler::positiveDraw(
		double (StochasticSampler::*draw)(double, double), double p1,
		double p2)
{
	for (int i = 0; i < MAX_REJECTIONS; i++)
	{
		double value = (this->*draw)(p1, p2);
		if (value >= 0.0 && !std::isinf(value))
		{
			return value;
		}
	}
	return 0.0;
}

double StochasticSampler::sample(const StochasticModelFit& model)
{
	const double p1 = model.param1();
	const double p2 = model.param2();
	double value = 0.0;

	switch (model.modelName())
	{
	case WEIBULL:
		if (p1 > 0.0 && p2 > 0.0)
		{
			// inverse CDF of 1 - exp(-(x/beta)^alpha)
			value = p2 * std::pow(-std::log(uniformOpen()), 1.0 / p1);
		}
		break;
	case NORMAL:
		value = (p2 == 0.0) ? p1 : positiveDraw(&StochasticSampler::drawNormal,
										p1, p2);
		break;
	case EXPONENTIAL:
	case EXPONENTIAL_MEAN:
	case EXPONENTIAL_LINEAR_REGRESSION:
		if (p1 > 0.0)
		{
			value = -std::log(uniformOpen()) / p1;
		}
		break;
	case PARETO:
	case PARETO_LINEAR_REGRESSION:
	case PARETO_MAXIMUM_LIKEHOOD:
		if (p1 > 0.0 && p2 > 0.0)
		{
			// inverse CDF of 1 - (xm/x)^alpha
			value = p2 / std::pow(uniformOpen(), 1.0 / p1);
		}
		break;
	case CAUCHY:
		value = positiveDraw(&StochasticSampler::drawCauchy, p1, p2);
		break;
	case CONSTANT:
		value = p1;
		break;
	case SINGLE_PACKET:
	case NO_MODEL:
	default:
		value = 0.0;
		break;
	}

	return sanitize(value);
}

bool StochasticSampler::bernoulli(double p)
{
	if (p <= 0.0)
	{
		return false;
	}
	if (p >= 1.0)
	{
		return true;
	}
	std::bernoulli_distribution dist(p);
	return dist(m_engine);
}

} // namespace core
} // namespace simitar
