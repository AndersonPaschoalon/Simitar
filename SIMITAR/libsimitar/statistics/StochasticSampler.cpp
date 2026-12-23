/*
 * StochasticSampler.cpp
 */

#include <cmath>

#include "statistics/StochasticSampler.h"

namespace simitar
{
namespace statistics
{

namespace
{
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
	this->m_engine.seed(seed);
}

double StochasticSampler::sample(const StochasticModelFit& model)
{
	const DistributionFamily* family = stochasticModelInfo(model.modelName()).family;
	if (family == NULL)
	{
		return 0.0;
	}
	return sanitize(family->sample(this->m_engine, model.param1(), model.param2()));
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
	return dist(this->m_engine);
}

} // namespace statistics
} // namespace simitar
