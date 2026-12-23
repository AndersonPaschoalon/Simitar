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

#include "core/StochasticModelFit.h"

namespace simitar
{
namespace core
{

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
	 * Draw one value from the model. The parameters follow the convention of
	 * DataProcessor (the same probability density functions used to compute
	 * the AIC and BIC):
	 * - WEIBULL: param1 = shape (alpha), param2 = scale (beta);
	 * - NORMAL: param1 = mean (mu), param2 = standard deviation (sigma);
	 * - EXPONENTIAL*: param1 = rate (lambda);
	 * - PARETO*: param1 = shape (alpha), param2 = scale (xm);
	 * - CAUCHY: param1 = scale (gamma), param2 = location (x0);
	 * - CONSTANT: param1 = the value.
	 * The models describe non-negative quantities (times and sizes): the
	 * normal and Cauchy draws are truncated at zero by rejection, and any
	 * invalid result (NaN, infinite or negative) becomes zero.
	 * SINGLE_PACKET and NO_MODEL have no value and return zero.
	 */
	double sample(const StochasticModelFit& model);

	/**
	 * @return true with probability p.
	 */
	bool bernoulli(double p);

private:
	double uniformOpen();
	double positiveDraw(double (StochasticSampler::*draw)(double, double),
			double p1, double p2);
	double drawNormal(double mu, double sigma);
	double drawCauchy(double gamma, double x0);

	std::mt19937_64 m_engine;
};

} // namespace core
} // namespace simitar

#endif /* STOCHASTICSAMPLER_H_ */
