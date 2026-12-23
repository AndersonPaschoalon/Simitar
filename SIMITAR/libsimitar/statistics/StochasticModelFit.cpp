/*
 * StochasticModelFit.cpp
 *
 *  Created on: 1 de mai de 2017
 *      Author: anderson
 */

#include "statistics/StochasticModelFit.h"

namespace simitar
{
namespace statistics
{

const char * StochasticModelFit::LABEL_WEIBULL = "weibull";
const char * StochasticModelFit::LABEL_NORMAL = "normal";
const char * StochasticModelFit::LABEL_EXPONENTIAL = "exponential";
const char * StochasticModelFit::LABEL_EXPONENTIAL_MEAN = "exponential-me";
const char * StochasticModelFit::LABEL_EXPONENTIAL_LINEAR_REGRESSION =
		"exponential-lr";
const char * StochasticModelFit::LABEL_PARETO = "pareto";
const char * StochasticModelFit::LABEL_PARETO_LINEAR_REGRESSION = "pareto-lr";
const char * StochasticModelFit::LABEL_PARETO_MAXIMUM_LIKEHOOD = "pareto-ml";
const char * StochasticModelFit::LABEL_CAUCHY = "cauchy";
const char * StochasticModelFit::LABEL_CONSTANT = "constant";
const char * StochasticModelFit::LABEL_SINGLE_PACKET = "single-packet";
const char * StochasticModelFit::LABEL_NO_MODEL = "no-model-selected";

} // namespace statistics
} // namespace simitar
