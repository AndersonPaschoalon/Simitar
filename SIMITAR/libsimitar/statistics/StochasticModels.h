/*
 * StochasticModels.h
 *
 * The stochastic models of a Compact Trace Descriptor, in one place.
 *
 * - A DistributionFamily (Strategy) holds the behavior of a probability
 *   distribution: its density, used by the information criteria, and the
 *   way to draw a value from it, used by the traffic generators.
 * - The model registry is a table with one row per model: its identifier,
 *   the label written in the XML, and its family. Several models share a
 *   family when they differ only by the fitting method (e.g. pareto-lr,
 *   pareto-wls and pareto-ml are all Pareto distributions).
 *
 * Adding a model is adding a row to the table (and, for a new
 * distribution, one DistributionFamily); no code elsewhere needs a new
 * branch.
 */

#ifndef STOCHASTICMODELS_H_
#define STOCHASTICMODELS_H_

#include <random>
#include <string>

namespace simitar
{
namespace statistics
{

/**
 * The stochastic models. The parameters of each one follow the convention
 * of its DistributionFamily.
 */
typedef enum stochastic_functions_enum
{
	WEIBULL,                       //!< Weibull, linear regression
	NORMAL,                        //!< Normal, moments
	EXPONENTIAL,                   //!< Exponential (generic)
	EXPONENTIAL_MEAN,              //!< Exponential, mean
	EXPONENTIAL_LINEAR_REGRESSION, //!< Exponential, linear regression
	PARETO,                        //!< Pareto (generic)
	PARETO_LINEAR_REGRESSION,      //!< Pareto, linear regression
	PARETO_MAXIMUM_LIKEHOOD,       //!< Pareto, maximum likelihood
	CAUCHY,                        //!< Cauchy, linear regression
	CONSTANT,                      //!< a constant value
	SINGLE_PACKET,                 //!< flow of one packet: no interval
	NO_MODEL,                      //!< no model
	WEIBULL_WEIGHTED,              //!< Weibull, weighted least squares
	EXPONENTIAL_WEIGHTED,          //!< Exponential, weighted least squares
	PARETO_WEIGHTED,               //!< Pareto, weighted least squares
	CAUCHY_WEIGHTED,               //!< Cauchy, weighted least squares
	LOGNORMAL,                     //!< Lognormal, maximum likelihood
	GAMMA                          //!< Gamma, maximum likelihood
} stochastic_functions;

/**
 * Strategy: one probability distribution, with two parameters (p1, p2).
 */
class DistributionFamily
{
public:
	/**
	 * @brief Virtual destructor, for deletion through a base pointer.
	 */
	virtual ~DistributionFamily();

	/**
	 * @return the name of the family (e.g. "weibull")
	 */
	virtual const char* name() const = 0;

	/**
	 * @return a description of the parameters (e.g. "shape, scale")
	 */
	virtual const char* parameters() const = 0;

	/**
	 * Probability density at x.
	 */
	virtual double pdf(double x, double p1, double p2) const = 0;

	/**
	 * Draw one value. The models describe non-negative quantities (times
	 * and sizes): families with support on the whole real line draw from
	 * the distribution truncated at zero, by rejection.
	 */
	virtual double sample(std::mt19937_64& engine, double p1,
			double p2) const = 0;
};

/**
 * A row of the model registry.
 */
struct StochasticModelInfo
{
	/// identifier of the model
	stochastic_functions id;
	/// label written in the Compact Trace Descriptor
	const char* label;
	/// distribution; NULL for the models without values (SINGLE_PACKET,
	/// NO_MODEL)
	const DistributionFamily* family;
};

/**
 * @return the row of a model; the NO_MODEL row for an unknown identifier
 */
const StochasticModelInfo& stochasticModelInfo(stochastic_functions id);

/**
 * @return the row of the model with this label, or NULL if there is none
 */
const StochasticModelInfo* stochasticModelInfo(const std::string& label);

/**
 * @return the distribution family with this name (e.g. "weibull"), or NULL
 * if there is none
 */
const DistributionFamily* distributionFamily(const std::string& name);

} // namespace statistics
} // namespace simitar

#endif /* STOCHASTICMODELS_H_ */
