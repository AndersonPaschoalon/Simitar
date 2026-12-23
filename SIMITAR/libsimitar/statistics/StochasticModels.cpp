/*
 * StochasticModels.cpp
 *
 * The distribution families (Strategy) and the model registry.
 */

#include <cmath>
#include <limits>

#include "statistics/StochasticModels.h"
#include "statistics/DistributionFamilies.h"

namespace simitar
{
namespace statistics
{

namespace
{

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

DistributionFamily::~DistributionFamily()
{
}

} // namespace statistics
} // namespace simitar
