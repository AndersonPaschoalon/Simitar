/*
 * StochasticSampler.h
 *
 * Draws random values from the stochastic models of a Compact Trace
 * Descriptor (StochasticModelFit), with a seedable engine so that a traffic
 * generation can be reproduced.
 */

#ifndef STOCHASTICSAMPLER_H_
#define STOCHASTICSAMPLER_H_

#include <cstdint>
#include <random>

#include "statistics/StochasticModelFit.h"

namespace simitar
{
namespace statistics
{

/**
 * @brief Draws values from fitted stochastic models (StochasticModelFit)
 * with its own seedable std::mt19937_64 engine, so that a traffic generation
 * can be reproduced from its seed.
 */
class StochasticSampler
{
public:
	/**
	 * @param seed seed of the pseudo-random engine (std::mt19937_64).
	 */
	explicit StochasticSampler(std::uint64_t seed = 0);

	/**
	 * Restart the engine with a new seed.
	 */
	void seed(std::uint64_t seed);

	/**
	 * Draw one value from the model, with the distribution family of the
	 * model (StochasticModels.h), whose parameters are the ones of the
	 * densities used to compute the AIC and BIC. The models describe
	 * non-negative quantities (times and sizes): the normal and Cauchy draws
	 * are truncated at zero by rejection, and any invalid result (NaN,
	 * infinite or negative) becomes zero.
	 * SINGLE_PACKET and NO_MODEL have no value and return zero.
	 */
	double sample(const StochasticModelFit& model);

	/**
	 * @return true with probability p.
	 */
	bool bernoulli(double p);

private:
	std::mt19937_64 m_engine;
};

} // namespace statistics
} // namespace simitar

#endif /* STOCHASTICSAMPLER_H_ */
