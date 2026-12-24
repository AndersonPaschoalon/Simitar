/*
 * ModelFitter.cpp
 */

#include "statistics/ModelFitter.h"
#include "statistics/StochasticModels.h"
#include "utils/ListUtils.h"
#include "utils/RegressionTests.h"

namespace simitar
{
namespace statistics
{
using namespace simitar::utils;
using std::cout;
using std::cerr;
using std::endl;
using std::string;

ModelFitter::ModelFitter()
{
}

void ModelFitter::configure(double timeScale, int minimumAmountOfPackets,
		const std::string& criterion)
{
	this->min_time = 5e-8 * timeScale;
	this->minimumAmountOfPackets = minimumAmountOfPackets;
	this->informationCriterionParam = criterion;
}

void ModelFitter::regression_tests()
{
	RegressionTests rt = RegressionTests();
	this->min_time = 5e-7;
	rt.printHeader("class ModelFitter");
	rt.printTestResult("Empirical CDF", this->test_empiricalCdf());
	rt.printTestResult("Linear regression", this->test_linearRegression());
	rt.printTestResult("Weibull PDF", this->test_pdf_weibull());
	rt.printTestResult("Weibull CDF", this->test_cdf_weibull());
	rt.printTestResult("Information Criterion", this->test_informationCriterion());
	rt.printTestResult("Exponential PDF", this->test_pdf_exponential());
	rt.printTestResult("Exponential CDF", this->test_cdf_exponential());
	rt.printTestResult("PDF Pareto", this->test_pdf_pareto());
	rt.printTestResult("Pareto CDF", this->test_cdf_pareto());
	rt.printTestResult("PDF Cauchy", this->test_pdf_cauchy());
	rt.printTestResult("CDF Cauchy", this->test_cdf_cauchy());
	rt.printTestResult("All fitting", this->test_fitModelsInterArrival());
	rt.printTestResult("Weighted, lognormal and gamma fitting",
			this->test_newFittings());
	rt.printTestResult("Model selection", this->test_modelSelection());
}

list<StochasticModelFit>* ModelFitter::fitModelsInterArrival(
		list<double>& empiricalData, const string& criterion)
{

	const int m = empiricalData.size(); //empirical data-size
//vars
	int counter = 0;
	list<StochasticModelFit>* modelList = new list<StochasticModelFit>;
	StochasticModelFit smf = StochasticModelFit();
	vec paramVec = zeros<vec>(2);
	vec infoCriterion = zeros<vec>(2);

	if (m == 0)
	{
		smf.set(SINGLE_PACKET, 0, 0, datum::inf, datum::inf);
		modelList->push_back(smf);

	}
	else if (m == 1)
	{
		smf.set(CONSTANT, *empiricalData.begin(), 0, datum::inf, datum::inf);
		modelList->push_back(smf);

	}
	else if (m < this->minimumAmountOfPackets)
	{
		//Inter-arrival vec
		vec interArrival = zeros<vec>(m);
		counter = 0;
		for (list<double>::iterator it = empiricalData.begin();
				it != empiricalData.end(); it++)
		{
			interArrival(counter) = *it + this->min_time;
			counter++;
		}

		//Constant
		this->constantFitting(interArrival, paramVec, infoCriterion);
		smf.set(CONSTANT, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));

		modelList->push_back(smf);
	}
	else
	{
		//Inter-arrival vec
		vec interArrival = zeros<vec>(m);
		counter = 0;
		for (list<double>::iterator it = empiricalData.begin();
				it != empiricalData.end(); it++)
		{
			interArrival(counter) = *it + this->min_time;
			counter++;
		}

		// The empirical CDF is computed on the sorted samples, so the samples
		// must be sorted too: the linearized fits pair the i-th smallest
		// sample with the i-th CDF value. The list comes in time order.
		interArrival = sort(interArrival);

		//Empirical CDF of interArrival
		vec* interArrivalCdf = this->empiricalCdf(empiricalData);

		//Weibull
		this->weibullFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
		smf.set(WEIBULL, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//normal
		this->normalFitting(interArrival, paramVec, infoCriterion);
		smf.set(NORMAL, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//exponential mean
		this->exponentialMeFitting(interArrival, paramVec, infoCriterion);
		smf.set(EXPONENTIAL_MEAN, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//exponential Linear Regression (LR)
		this->exponentialLrFitting(interArrival, *interArrivalCdf, paramVec,
				infoCriterion);
		smf.set(EXPONENTIAL_LINEAR_REGRESSION, paramVec(0), paramVec(1),
				infoCriterion(0), infoCriterion(1));
		modelList->push_back(smf);

		//pareto linear regression
		this->paretoLrFitting(interArrival, *interArrivalCdf, paramVec,
				infoCriterion);
		smf.set(PARETO_LINEAR_REGRESSION, paramVec(0), paramVec(1),
				infoCriterion(0), infoCriterion(1));
		modelList->push_back(smf);

		//pareto maximum likehood
		this->paretoMlhFitting(interArrival, *interArrivalCdf, paramVec,
				infoCriterion);
		smf.set(PARETO_MAXIMUM_LIKEHOOD, paramVec(0), paramVec(1),
				infoCriterion(0), infoCriterion(1));
		modelList->push_back(smf);

		//Cauchy
		this->cauchyFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
		smf.set(CAUCHY, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		// Weighted least squares
		this->weightedLinearizedFitting(this->weibullModel(), interArrival, paramVec,
				infoCriterion);
		smf.set(WEIBULL_WEIGHTED, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);
		this->weightedLinearizedFitting(this->exponentialModel(), interArrival, paramVec,
				infoCriterion);
		smf.set(EXPONENTIAL_WEIGHTED, paramVec(0), paramVec(1),
				infoCriterion(0), infoCriterion(1));
		modelList->push_back(smf);
		this->weightedLinearizedFitting(this->paretoModel(interArrival.min()),
				interArrival, paramVec, infoCriterion);
		smf.set(PARETO_WEIGHTED, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);
		this->weightedLinearizedFitting(this->cauchyModel(), interArrival, paramVec,
				infoCriterion);
		smf.set(CAUCHY_WEIGHTED, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		// Lognormal and gamma, maximum likelihood
		this->lognormalFitting(interArrival, paramVec, infoCriterion);
		smf.set(LOGNORMAL, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);
		this->gammaFitting(interArrival, paramVec, infoCriterion);
		smf.set(GAMMA, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//Constant
		this->constantFitting(interArrival, paramVec, infoCriterion);
		smf.set(CONSTANT, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		if (criterion == "bic")
		{
			for (list<StochasticModelFit>::iterator it = modelList->begin();
					it != modelList->end(); it++)
			{
				it->setInforCriterion(BIC);
			}
		}
		else if (criterion != "aic")
		{
			cerr
					<< "Error @ ModelFitter::fitModelsInterArrival -> Invalid criterion argument: "
					<< criterion << endl;
			cerr << "AIC set as default" << endl;
		}

		delete interArrivalCdf;

		modelList->sort();
	}

//modelList->sort();

	return (modelList);
}

list<StochasticModelFit>* ModelFitter::fitModelsPsSize(
		list<double>& empiricalData)
{
//constants
//const int numberOfModels = 3;
	const int m = empiricalData.size(); //empirical data-size
//vars
	int counter = 0;
//StochasticModelFit* modelVet = NULL;
	vec paramVec = zeros<vec>(2);
	vec infoCriterion = zeros<vec>(2);

	StochasticModelFit smf = StochasticModelFit();
	list<StochasticModelFit>* modelList = new list<StochasticModelFit>;

	if (m == 0)
	{
		smf.set(NO_MODEL, 0, 0, datum::inf, datum::inf);
		modelList->push_back(smf);
	}
	else if (m == 1)
	{
		smf.set(CONSTANT, *empiricalData.begin(), 0, datum::inf, datum::inf);
		modelList->push_back(smf);
	}
	else
	{
		//Inter-arrival vec
		vec psList = zeros<vec>(m);
		counter = 0;
		for (list<double>::iterator it = empiricalData.begin();
				it != empiricalData.end(); it++)
		{
			psList(counter) = *it;
			counter++;
		}

		//Constant
		this->constantFitting(psList, paramVec, infoCriterion);
		smf.set(CONSTANT, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//normal
		this->normalFitting(psList, paramVec, infoCriterion);
		smf.set(NORMAL, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		//exponential mean
		this->exponentialMeFitting(psList, paramVec, infoCriterion);
		smf.set(EXPONENTIAL_MEAN, paramVec(0), paramVec(1), infoCriterion(0),
				infoCriterion(1));
		modelList->push_back(smf);

		// sort by the same information criterion as the inter-packet times,
		// so that position 0 is the best model (CONSTANT has an infinite
		// criterion and goes last)
		if (this->informationCriterionParam == "bic")
		{
			for (list<StochasticModelFit>::iterator it = modelList->begin();
					it != modelList->end(); it++)
			{
				it->setInforCriterion(BIC);
			}
		}
		modelList->sort();

	}

	return (modelList);
}

ModelFitter::LinearizedModel ModelFitter::weibullModel()
{
	// F = 1 - exp(-(t/beta)^alpha)  =>  log(-log(1 - F)) = alpha*log(t) - alpha*log(beta)
	LinearizedModel model;
	model.family = "weibull";
	model.x = [](const vec& t) { return vec(log(t)); };
	model.y = [this](const vec& F)
	{	return vec(log(-log(1.0 + this->diferential - F)));};
	model.dy = [](const vec& F)
	{	return vec(-1.0 / ((1.0 - F) % log(1.0 - F)));};
	model.parameters = [](const vec& theta, const vec&, vec& p)
	{
		p(0) = theta(1);					// alpha
		p(1) = exp(-theta(0) / theta(1));	// beta
		return (p(0) > 0 && p(1) > 0);
	};
	model.defaults = { this->default_weibullAlpha, this->default_weibullBeta };
	return (model);
}

inline void ModelFitter::weibullFitting(const vec& interArrival,
		const vec& interArrivalCdf, vec& paramVec, vec& infoCriterion)
{
	this->linearizedFitting(this->weibullModel(), interArrival, interArrivalCdf, paramVec,
			infoCriterion);
}

inline void ModelFitter::normalFitting(const vec& interArrival, vec& paramVec,
		vec& infoCriterion)
{
	double sigma = stddev(interArrival);
	double mu = mean(interArrival);
	paramVec(0) = mu;
	paramVec(1) = sigma;

//information criterion
	double aic = this->informationCriterion(interArrival, "normal", paramVec, "aic");
	double bic = this->informationCriterion(interArrival, "normal", paramVec, "bic");
	infoCriterion(0) = aic;
	infoCriterion(1) = bic;
}

ModelFitter::LinearizedModel ModelFitter::exponentialModel()
{
	// F = 1 - exp(-lambda*t)  =>  log(1 - F) = -lambda*t
	LinearizedModel model;
	model.family = "exponential";
	model.x = [](const vec& t) { return t; };
	model.y = [this](const vec& F) { return vec(log(1.0 + this->diferential - F)); };
	model.dy = [](const vec& F) { return vec(-1.0 / (1.0 - F)); };
	model.parameters = [](const vec& theta, const vec&, vec& p)
	{
		p(0) = -theta(1);	// lambda
		p(1) = 0;
		return (p(0) > 0);
	};
	model.defaults = { this->default_exponentialLambda, 0 };
	return (model);
}

inline void ModelFitter::exponentialLrFitting(const vec& interArrival,
		const vec& interArrivalCdf, vec& paramVec, vec& infoCriterion)
{
	this->linearizedFitting(this->exponentialModel(), interArrival, interArrivalCdf,
			paramVec, infoCriterion);
}

inline void ModelFitter::exponentialMeFitting(const vec& interArrival,
		vec& paramVec, vec& infoCriterion)
{
	paramVec(0) = 1.0 / mean(interArrival);
	paramVec(1) = 0;

//information criterion
	double aic = this->informationCriterion(interArrival, "exponential", paramVec,
			"aic");
	double bic = this->informationCriterion(interArrival, "exponential", paramVec,
			"bic");
	infoCriterion(0) = aic;
	infoCriterion(1) = bic;
}

ModelFitter::LinearizedModel ModelFitter::paretoModel(double xm)
{
	// F = 1 - (xm/t)^alpha  =>  log(1 - F) = -alpha*log(t) + alpha*log(xm);
	// xm is the smallest sample, as in the maximum likelihood fit
	LinearizedModel model;
	model.family = "pareto";
	model.x = [](const vec& t) { return vec(log(t)); };
	model.y = [this](const vec& F) { return vec(log(1.0 + this->diferential - F)); };
	model.dy = [](const vec& F) { return vec(-1.0 / (1.0 - F)); };
	model.parameters = [xm](const vec& theta, const vec&, vec& p)
	{
		p(0) = -theta(1);	// alpha
		p(1) = xm;
		return (p(0) > 0);
	};
	model.defaults = { this->default_paretoAlpha, xm };
	return (model);
}

inline void ModelFitter::paretoLrFitting(const vec& interArrival,
		const vec& interArrivalCdf, vec& paramVec, vec& infoCriterion)
{
	this->linearizedFitting(this->paretoModel(interArrival.min()), interArrival,
			interArrivalCdf, paramVec, infoCriterion);
}

inline void ModelFitter::paretoMlhFitting(const vec& interArrival,
		const vec& interArrivalCdf, vec& paramVec, vec& infoCriterion)
{
	double pareto_xm = interArrival.min();
	int m = interArrival.size();
//vec logDiff = log(interArrival) - log(ones<vec>(m) * pareto_xm);
	vec logDiff = log(interArrival) - log(pareto_xm);
	double pareto_alpha = double(m) / (sum(logDiff));
	if (this->isRealPositive(pareto_alpha))
	{
		paramVec(0) = pareto_alpha;
	}
	else
	{
		paramVec(0) = this->default_paretoAlpha;
	}
	paramVec(1) = pareto_xm;

//information criterion
	double aic = this->informationCriterion(interArrival, "pareto", paramVec, "aic");
	double bic = this->informationCriterion(interArrival, "pareto", paramVec, "bic");
	infoCriterion(0) = aic;
	infoCriterion(1) = bic;
}

ModelFitter::LinearizedModel ModelFitter::cauchyModel()
{
	// F = 1/2 + atan((t - x0)/gamma)/pi  =>  tan(pi*(F - 1/2)) = t/gamma - x0/gamma;
	// F is clamped away from 0 and 1, where the tangent diverges
	LinearizedModel model;
	model.family = "cauchy";
	model.x = [](const vec& t) { return t; };
	model.y = [this](const vec& F)
	{	return vec(tan(datum::pi * (clamp(F, this->almost_zero, this->almost_one) - 0.5)));};
	model.dy = [](const vec& F)
	{	return vec(datum::pi / square(cos(datum::pi * (F - 0.5))));};
	model.parameters = [](const vec& theta, const vec&, vec& p)
	{
		p(0) = 1.0 / theta(1);			// gamma
		p(1) = -theta(0) / theta(1);	// x0
		return (p(0) > 0);
	};
	model.defaults = { this->default_cauchyGamma, this->default_cauchyX0 };
	return (model);
}

inline void ModelFitter::cauchyFitting(const vec& interArrival,
		const vec& interArrivalCdf, vec& paramVec, vec& infoCriterion)
{
	this->linearizedFitting(this->cauchyModel(), interArrival, interArrivalCdf, paramVec,
			infoCriterion);
}

bool ModelFitter::linearRegression(const vec& x, const vec& y, vec& theta)
{
	return (this->linearRegression(x, y, ones<vec>(x.n_elem), theta));
}

bool ModelFitter::linearRegression(const vec& x, const vec& y, const vec& w,
		vec& theta)
{
	theta = zeros<vec>(2);
	if (x.n_elem < 2 || x.n_elem != y.n_elem || x.n_elem != w.n_elem
			|| !x.is_finite() || !y.is_finite() || !w.is_finite()
			|| any(w <= 0.0))
	{
		return (false);
	}
	const double sw = sum(w);
	const double meanX = dot(w, x) / sw;
	const double meanY = dot(w, y) / sw;
	const vec dx = x - meanX;
	const double sxx = dot(w, square(dx));
	if (!(sxx > 0.0))
	{
		return (false); // constant x: the slope is undefined
	}
	theta(1) = dot(w % dx, y - meanY) / sxx;
	theta(0) = meanY - theta(1) * meanX;
	return (theta.is_finite());
}

void ModelFitter::linearizedFitting(const LinearizedModel& model,
		const vec& interArrival, const vec& interArrivalCdf, vec& paramVec,
		vec& infoCriterion)
{
	vec theta;
	bool valid = this->linearRegression(model.x(interArrival),
			model.y(interArrivalCdf), theta)
			&& model.parameters(theta, interArrival, paramVec)
			&& paramVec.is_finite();
	if (!valid)
	{
		// the defaults compete like any other fit: the information
		// criteria decide whether they survive
		paramVec(0) = model.defaults(0);
		paramVec(1) = model.defaults(1);
	}
	infoCriterion(0) = this->informationCriterion(interArrival, model.family,
			paramVec, "aic");
	infoCriterion(1) = this->informationCriterion(interArrival, model.family,
			paramVec, "bic");
}

void ModelFitter::weightedLinearizedFitting(const LinearizedModel& model,
		const vec& interArrival, vec& paramVec, vec& infoCriterion)
{
	const double n = interArrival.n_elem;
	// Bernard's median ranks
	const vec F = (regspace<vec>(1, n) - 0.3) / (n + 0.4);
	// 1/Var(g(F)), up to the factor n
	const vec w = 1.0 / (square(model.dy(F)) % F % (1.0 - F));
	vec theta;
	bool valid = this->linearRegression(model.x(interArrival), model.y(F), w, theta)
			&& model.parameters(theta, interArrival, paramVec)
			&& paramVec.is_finite();
	if (!valid)
	{
		paramVec(0) = model.defaults(0);
		paramVec(1) = model.defaults(1);
	}
	infoCriterion(0) = this->informationCriterion(interArrival, model.family,
			paramVec, "aic");
	infoCriterion(1) = this->informationCriterion(interArrival, model.family,
			paramVec, "bic");
}

namespace
{

/// digamma, by recurrence up to x >= 6 and the asymptotic series
double digamma(double x)
{
	double r = 0.0;
	for (; x < 6.0; x += 1.0)
	{
		r -= 1.0 / x;
	}
	const double f = 1.0 / (x * x);
	return (r + log(x) - 0.5 / x
			- f * (1.0 / 12 - f * (1.0 / 120 - f * (1.0 / 252 - f * (1.0 / 240
					- f / 132)))));
}

/// trigamma, by recurrence up to x >= 6 and the asymptotic series
double trigamma(double x)
{
	double r = 0.0;
	for (; x < 6.0; x += 1.0)
	{
		r += 1.0 / (x * x);
	}
	const double f = 1.0 / (x * x);
	return (r + 1.0 / x + f / 2
			+ f / x * (1.0 / 6 - f * (1.0 / 30 - f * (1.0 / 42 - f / 30))));
}

}


void ModelFitter::lognormalFitting(const vec& interArrival, vec& paramVec,
		vec& infoCriterion)
{
	const vec logT = log(interArrival);
	const double mu = mean(logT);
	const double sigma = sqrt(mean(square(logT - mu)));
	if (std::isfinite(mu) && sigma > 0.0 && std::isfinite(sigma))
	{
		paramVec(0) = mu;
		paramVec(1) = sigma;
	}
	else
	{
		paramVec(0) = this->default_lognormalMu;
		paramVec(1) = this->default_lognormalSigma;
	}
	infoCriterion(0) = this->informationCriterion(interArrival, "lognormal",
			paramVec, "aic");
	infoCriterion(1) = this->informationCriterion(interArrival, "lognormal",
			paramVec, "bic");
}

void ModelFitter::gammaFitting(const vec& interArrival, vec& paramVec,
		vec& infoCriterion)
{
	const double m = mean(interArrival);
	const double s = log(m) - mean(log(interArrival));
	double k = datum::nan;
	if (s > 0.0 && std::isfinite(s))
	{
		// Minka's approximation, then Newton's method on
		// log(k) - digamma(k) - s = 0
		k = (3.0 - s + sqrt((s - 3.0) * (s - 3.0) + 24.0 * s)) / (12.0 * s);
		for (int i = 0; i < 20; i++)
		{
			const double step = (log(k) - digamma(k) - s)
					/ (1.0 / k - trigamma(k));
			const double next = k - step;
			k = (next > 0.0) ? next : k / 2.0;
			if (std::fabs(step) < 1e-12 * k)
			{
				break;
			}
		}
	}
	if (k > 0.0 && std::isfinite(k))
	{
		paramVec(0) = k;
		paramVec(1) = m / k;
	}
	else
	{
		paramVec(0) = this->default_gammaK;
		paramVec(1) = this->default_gammaTheta;
	}
	infoCriterion(0) = this->informationCriterion(interArrival, "gamma", paramVec,
			"aic");
	infoCriterion(1) = this->informationCriterion(interArrival, "gamma", paramVec,
			"bic");
}

void ModelFitter::constantFitting(const vec& interArrival, vec& paramVec,
		vec& informationCriterion)
{
	paramVec(0) = mean(interArrival);
	paramVec(1) = 0;
	informationCriterion(0) = datum::inf;
	informationCriterion(1) = datum::inf;
}

inline vec* ModelFitter::empiricalCdf(list<double>& empiricalData)
{
	double* cvet_empiricalData = list_to_cvector(&empiricalData);
	int data_size = empiricalData.size();
	quickSort(cvet_empiricalData, 0, data_size - 1);
	double x = cvet_empiricalData[0]; // anchor - fist element;
	int i1 = 0; // fist index
	int i2 = 0;
	double prob = 0;
	vec* interArrivalCdf = new vec(zeros<vec>(data_size));

	for (int i = 0; i < data_size; i++)
	{
		if (cvet_empiricalData[i] > x)
		{
			i2 = i - 1;
			prob = double(i) / data_size;
			for (int j = i1; j <= i2; j++)
			{
				(*interArrivalCdf)(j) = prob;
			}
			i1 = i;
			x = cvet_empiricalData[i];
		}
	}
//last position == 1
	(*interArrivalCdf)(data_size - 1) = 1;

	delete_cvector(cvet_empiricalData);
	return (interArrivalCdf);
}

inline double ModelFitter::informationCriterion(const vec& data,
		const string& functionName, const vec& paramVet,
		const string& criterion)
{
	double criterionVal = .0;
	double nEstimatedParameters = double(paramVet.size());
	double likehoodLogVal = this->logLikehood(data, functionName, paramVet);
	double logDataLen = log(double(data.size()));

	if (criterion == "aic")
	{
		criterionVal = 2 * nEstimatedParameters - 2 * likehoodLogVal;
	}
	else if (criterion == "bic")
	{
		criterionVal = nEstimatedParameters * logDataLen - 2 * likehoodLogVal;
	}
	else
	{
		cerr << "\nInvalid criterion or no criterion selected: " << criterion
				<< endl << "Selecting default criterion: AIC\n";
		criterionVal = 2 * nEstimatedParameters - 2 * likehoodLogVal;
	}

//check if it is a valid number
	if (isnan(criterionVal))
	{
		criterionVal = datum::inf;
	}

	return (criterionVal);

}

inline double ModelFitter::logLikehood(const vec& data,
		const string& functionName, const vec& paramVet)
{
	const DistributionFamily* family = distributionFamily(functionName);
	if (family == NULL)
	{
		cerr << "Warning, no valid stochastic function selected: "
				<< functionName << endl
				<< "Likehood logarithm seted to -Inf (worst as possible)\n";
		return (-datum::inf);
	}

	double L = .0;
	for (uword i = 0; i < data.n_elem; i++)
	{
		L += log(family->pdf(data(i), paramVet(0), paramVet(1)));
	}
	return (L);
}

inline double ModelFitter::pdf_weibull(double x, double alpha, double betha)
{
	return (distributionFamily("weibull")->pdf(x, alpha, betha));
}

inline double ModelFitter::cdf_weibull(double x, double alpha, double betha)
{
	if (x >= 0)
		return (1.0 - exp(-pow(x / betha, alpha)));
	else
		return (.0);
}

inline double ModelFitter::pdf_exponential(double x, double lambda)
{
	return (distributionFamily("exponential")->pdf(x, lambda, 0));
}

inline double ModelFitter::cdf_exponential(double x, double lambda)
{
	if (x >= 0)
		return (1.0 - exp(-lambda * x));
	else
		return (.0);
}

inline double ModelFitter::pdf_pareto(double x, double alpha, double xm)
{
	return (distributionFamily("pareto")->pdf(x, alpha, xm));
}

inline double ModelFitter::cdf_pareto(double x, double alpha, double xm)
{
	if (x >= xm)
		return (1.0 - pow(xm / x, alpha));
	else
		return (.0);
}

inline double ModelFitter::pdf_cauchy(double x, double gamma, double x0)
{
	return (distributionFamily("cauchy")->pdf(x, gamma, x0));
}

inline double ModelFitter::cdf_cauchy(double x, double gamma, double x0)
{
	return ((1 / datum::pi) * atan((x - x0) / (gamma)) + 0.5);
}

inline double ModelFitter::pdf_normal(double x, double mu, double sigma)
{
	return (distributionFamily("normal")->pdf(x, mu, sigma));
}

inline double ModelFitter::cdf_normal(double x, double mu, double sigma)
{
	return (0.5 * (1 + erf((x - mu) / (sigma * sqrt(2)))));
}

inline double ModelFitter::cdf_uniform(double x, double x_min, double x_max)
{
	if (x < x_min)
		return (0);
	else if (x > x_max)
		return (1);
	else
		return ((x - x_min) / (x_max - x_min));
}

bool ModelFitter::isRealPositive(double val)
{
	if (val < 0)
		return (false);
	if (isnan(val))
		return (false);
	if (isinf(val))
		return (false);
	return (true);
}

bool ModelFitter::isRealPositive(double val1, double val2)
{
	if (val1 < 0)
		return (false);
	if (val2 < 0)
		return (false);
	if (isnan(val1))
		return (false);
	if (isinf(val1))
		return (false);
	if (isnan(val2))
		return (false);
	if (isinf(val2))
		return (false);
	return (true);
}

bool ModelFitter::test_empiricalCdf()
{
	list<double> interArrival_sample =
	{ 5.0000e-07, 1.5000e-06, 1.5000e-06, 2.5000e-06, 2.5000e-06, 3.5000e-06,
			4.5000e-06, 7.5000e-06, 1.2500e-05, 1.9500e-05, 3.1500e-05,
			4.3500e-05, 6.0500e-05, 7.6500e-05, 1.1050e-04, 1.4050e-04,
			1.8150e-04, 2.1150e-04, 2.3350e-04, 2.4350e-04, 2.5650e-04,
			3.0350e-04, 4.1250e-04, 1.3655e-03, 1.1593e-02, 3.2483e-02,
			8.1235e-02, 2.0939e-01, 5.0755e-01, 1.7351e+00 };
	vec emCdf_octave =
	{ 0.033333, 0.100000, 0.100000, 0.166667, 0.166667, 0.200000, 0.233333,
			0.266667, 0.300000, 0.333333, 0.366667, 0.400000, 0.433333,
			0.466667, 0.500000, 0.533333, 0.566667, 0.600000, 0.633333,
			0.666667, 0.700000, 0.733333, 0.766667, 0.800000, 0.833333,
			0.866667, 0.900000, 0.933333, 0.966667, 1.000000 };
//emCdf_octave = emCdf_octave.t();

	vec* emCdf_cpp = this->empiricalCdf(interArrival_sample);

	int list_size = interArrival_sample.size();
	for (int i = 0; i < list_size; i++)
	{
		if (!RegressionTests::compareDouble(emCdf_octave(i), (*emCdf_cpp)(i), 1e-6))
		{
			cout << "cdf error @ " << "i:" << i << " res:" << (*emCdf_cpp)(i, 0)
					<< " expected:" << emCdf_octave(i, 0) << endl;
			return (false);
		}
	}

	delete emCdf_cpp;
	return (true);
}

bool ModelFitter::test_linearRegression()
{
	// exact line: y = 1.5 - 2x
	vec x = { 0.1, 0.5, 1.0, 2.0, 7.5 };
	vec y = 1.5 - 2.0 * x;
	vec theta;
	if (!this->linearRegression(x, y, theta) || !RegressionTests::compareDouble(theta(0), 1.5)
			|| !RegressionTests::compareDouble(theta(1), -2.0))
	{
		return (false);
	}
	// least squares of (0,0), (1,1), (2,1): slope 1/2, intercept 1/6
	vec x2 = { 0.0, 1.0, 2.0 };
	vec y2 = { 0.0, 1.0, 1.0 };
	if (!this->linearRegression(x2, y2, theta) || !RegressionTests::compareDouble(theta(0), 1.0 / 6.0)
			|| !RegressionTests::compareDouble(theta(1), 0.5))
	{
		return (false);
	}
	// undefined lines: constant x, non-finite y
	vec xc = { 3.0, 3.0, 3.0 };
	vec yinf = { 0.0, datum::inf, 1.0 };
	if (this->linearRegression(xc, y2, theta) || this->linearRegression(x2, yinf, theta))
	{
		return (false);
	}
	return (true);
}

bool ModelFitter::test_informationCriterion()
{
//mat M;
//M.load("CppAlgorithms/data_sample.txt");
//vec interArrival = sort(M.col(3)) + min_time;
	vec interArrival = sort(this->interArrivalSample) + this->min_time;

	int m = interArrival.size();
	list<double> list_interArrival;
	vec* interArrivalCdf;
	for (int i = 0; i < m; i++)
	{
		list_interArrival.push_back(interArrival(i));
	}
	interArrivalCdf = this->empiricalCdf(list_interArrival);

// Weibull parameters of the Octave prototype for this sample (intercept
// and slope of its linearization), so that this test depends only on the
// information criteria, not on the fitting method
	double ex_bic = -33712.7042;
	double ex_aic = -33724.6567;
	vec theta = { 1.660453, 0.248811 };

	double weibull_alpha = theta(1);
	double weibull_betha = exp(-theta(0) / theta(1));
	vec paramVec =
	{ weibull_alpha, weibull_betha };
	double weibull_bic = this->informationCriterion(interArrival, "weibull", paramVec,
			"bic");
	double weibull_aic = this->informationCriterion(interArrival, "weibull", paramVec,
			"aic");

//cout << "BIC: " << weibull_bic << " x " << ex_bic << endl;
//cout << "AIC: " << weibull_aic << " x " << ex_aic << endl;
	if (!RegressionTests::compareDouble(weibull_bic, ex_bic, 0.001))
		return (false);
	else if (!RegressionTests::compareDouble(weibull_aic, ex_aic, 0.001))
		return (false);

	return (true);
}

bool ModelFitter::test_pdf_weibull()
{
	double alpha = 1.5000;
	double betha = 0.3;
	vec data =
	{ 0.010000, 2.300000, 0.500000 };
	vec dataprob_eval1 =
	{ 9.0733e-01, 8.3571e-09, 7.5066e-01 };
	vec dataprob_test = zeros(3);

	dataprob_test(0) = this->pdf_weibull(data(0), alpha, betha);
	dataprob_test(1) = this->pdf_weibull(data(1), alpha, betha);
	dataprob_test(2) = this->pdf_weibull(data(2), alpha, betha);

	if (RegressionTests::compareDouble(dataprob_test(0), dataprob_eval1(0))
			&& RegressionTests::compareDouble(dataprob_test(1), dataprob_eval1(1))
			&& RegressionTests::compareDouble(dataprob_test(2), dataprob_eval1(2)))
	{
		return (true);
	}

	return (false);
}

bool ModelFitter::test_cdf_weibull()
{
	double alpha = 0.5;
	double betha = 1.5;
	vec data =
	{ 0.010000, 2.300000, 0.500000 };
	vec dataprob_eval1 =
	{ 0.078405, 0.710117, 0.438616 };
	vec dataprob_test = zeros(3);

	dataprob_test(0) = this->cdf_weibull(data(0), alpha, betha);
	dataprob_test(1) = this->cdf_weibull(data(1), alpha, betha);
	dataprob_test(2) = this->cdf_weibull(data(2), alpha, betha);
//cout << dataprob_test(0) << " : " << dataprob_test(1) << " : " << dataprob_test(2) << endl;

	if (RegressionTests::compareDouble(dataprob_test(0), dataprob_eval1(0))
			&& RegressionTests::compareDouble(dataprob_test(1), dataprob_eval1(1))
			&& RegressionTests::compareDouble(dataprob_test(2), dataprob_eval1(2)))
	{
		return (true);
	}

	return (false);
}

bool ModelFitter::test_pdf_exponential()
{
	vec data =
	{ 0.010000, 2.300000, 0.500000 };

	double lambda1 = 0.50000;
	vec val1 =
	{ 0.49751, 0.15832, 0.38940 };
	vec res1 = zeros<vec>(3);

	double lambda2 = 3.0;
	vec val2 =
	{ 2.9113366, 0.0030234, 0.6693905 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->pdf_exponential(data(i), lambda1);
		res2(i) = this->pdf_exponential(data(i), lambda2);

		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}

	}

	return (true);
}

bool ModelFitter::test_cdf_exponential()
{
	vec data =
	{ 0.010000, 2.300000, 0.500000 };

	double lambda1 = 0.50000;
	vec val1 =
	{ 0.0049875, 0.6833632, 0.2211992 };
	vec res1 = zeros<vec>(3);

	double lambda2 = 3.0;
	vec val2 =
	{ 0.029554, 0.998992, 0.776870 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->cdf_exponential(data(i), lambda1);
		res2(i) = this->cdf_exponential(data(i), lambda2);

		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}
	}

	return (true);
}

bool ModelFitter::test_pdf_pareto()
{

	vec data =
	{ 0.010000, 2.300000, 0.500000 };

	double alpha1 = 0.50000;
	double xm1 = 1.0;
	vec val1 =
	{ 0, 0.14334, 0 };
	vec res1 = zeros<vec>(3);
	double xm2 = 0.00001;
	double alpha2 = 3.0;
	vec val2 =
	{ 3.0000e-07, 1.0720e-16, 4.8000e-14 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->pdf_pareto(data(i), alpha1, xm1);
		res2(i) = this->pdf_pareto(data(i), alpha2, xm2);

		//cout << "res1(i) " << res1(i) << ", res2(i) " << res2(i) << endl;
		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}
	}

	return (true);
}

bool ModelFitter::test_cdf_pareto()
{

	vec data =
	{ 0.010000, 2.300000, 0.500000 };

	double alpha1 = 0.50000;
	double xm1 = 0.001;
	vec val1 =
	{ 0.68377, 0.97915, 0.95528 };
	vec res1 = zeros<vec>(3);
	double xm2 = 0.2;
	double alpha2 = 1;
	vec val2 =
	{ 0, 0.91304, 0.60000 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->cdf_pareto(data(i), alpha1, xm1);
		res2(i) = this->cdf_pareto(data(i), alpha2, xm2);

		//cout << "res1(i) " << res1(i) << ", res2(i) " << res2(i) << endl;
		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}
	}
	return (true);
}

bool ModelFitter::test_pdf_cauchy()
{

	vec data =
	{ 0.010000, 2.300000, 0.500000 };
	double gamma1 = 0.50000;
	double x01 = 0.001;

	vec val1 =
	{ 0.636414, 0.028752, 0.318947 };
	vec res1 = zeros<vec>(3);
	double x02 = 2;
	double gamma2 = 2;

	vec val2 =
	{ 0.079976, 0.155653, 0.101859 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->pdf_cauchy(data(i), gamma1, x01);
		res2(i) = this->pdf_cauchy(data(i), gamma2, x02);

		//cout << "res1(i) " << res1(i) << ", res2(i) " << res2(i) << endl;
		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}
	}
	return (true);
}

bool ModelFitter::test_cdf_cauchy()
{

	vec data =
	{ 0.010000, 2.300000, 0.500000 };
	double gamma1 = 0.50000;
	double x01 = 0.001;

	vec val1 =
	{ 0.50573, 0.93183, 0.74968 };
	vec res1 = zeros<vec>(3);
	double x02 = 2;
	double gamma2 = 2;

	vec val2 =
	{ 0.25080, 0.54739, 0.29517 };
	vec res2 = zeros<vec>(3);

	for (int i = 0; i < 3; i++)
	{
		//exponential
		res1(i) = this->cdf_cauchy(data(i), gamma1, x01);
		res2(i) = this->cdf_cauchy(data(i), gamma2, x02);

		//cout << "res1(i) " << res1(i) << ", res2(i) " << res2(i) << endl;
		if (!RegressionTests::compareDouble(res1(i), val1(i)))
		{
			return (false);
		}
		if (!RegressionTests::compareDouble(res2(i), val2(i)))
		{
			return (false);
		}
	}
	return (true);
}

bool ModelFitter::test_newFittings()
{
	// Expected values from independent implementations on the same sample:
	// numpy.polyfit with weights (weighted least squares) and
	// scipy.stats lognorm.fit / gamma.fit with floc=0 (maximum likelihood,
	// by numerical optimization).
	vec interArrival = sort(this->interArrivalSample) + this->min_time;
	const double acErr = 1e-6;
	const ExpectedFit expected[] =
	{
	{ "weibull-wls", 0.22331529, 0.00071097885 },
	{ "exponential-wls", 7.9540363, 0 },
	{ "pareto-wls", 0.13831571, interArrival.min() },
	{ "cauchy-wls", 0.035208549, 0.00089262169 },
	{ "lognormal", -8.6836798, 3.6961963 },
	{ "gamma", 0.13500314, 0.40585848 } };

	vec paramVec = zeros<vec>(2);
	vec infoCriterion = zeros<vec>(2);
	bool ok = true;
	for (const ExpectedFit& e : expected)
	{
		const std::string name = e.name;
		if (name == "weibull-wls")
			this->weightedLinearizedFitting(this->weibullModel(), interArrival, paramVec,
					infoCriterion);
		else if (name == "exponential-wls")
			this->weightedLinearizedFitting(this->exponentialModel(), interArrival,
					paramVec, infoCriterion);
		else if (name == "pareto-wls")
			this->weightedLinearizedFitting(this->paretoModel(interArrival.min()),
					interArrival, paramVec, infoCriterion);
		else if (name == "cauchy-wls")
			this->weightedLinearizedFitting(this->cauchyModel(), interArrival, paramVec,
					infoCriterion);
		else if (name == "lognormal")
			this->lognormalFitting(interArrival, paramVec, infoCriterion);
		else
			this->gammaFitting(interArrival, paramVec, infoCriterion);

		// relative error: the parameters span several orders of magnitude
		for (int i = 0; i < 2; i++)
		{
			const double want = (i == 0) ? e.p1 : e.p2;
			const double tol = acErr * std::max(std::fabs(want), 1e-6);
			if (std::fabs(paramVec(i) - want) > tol)
			{
				cout << e.name << " param" << i + 1 << ": " << paramVec(i)
						<< " != " << want << endl;
				ok = false;
			}
		}
	}
	return (ok);
}

bool ModelFitter::test_fitModelsInterArrival()
{
//mat M;
//M.load("CppAlgorithms/data_sample.txt");
//vec interArrival = sort(M.col(3)) + min_time;
	vec interArrival = sort(this->interArrivalSample) + this->min_time;

	int m = interArrival.size();
	list<double> list_interArrival;
	vec* interArrivalCdf;
	for (int i = 0; i < m; i++)
	{
		list_interArrival.push_back(interArrival(i));
	}
	interArrivalCdf = this->empiricalCdf(list_interArrival);

//list of expected values. The linear-regression fits (Weibull, Exponential
//LR, Pareto LR, Cauchy) are the exact least-squares lines, checked against
//numpy.polyfit on the same sample; the former values came from 1500 steps of
//a gradient descent that had not converged.
	double weibull_alpha = 0.267363;
	double weibull_betha = 0.000987;
	double normal_mu = 0.054792;
	double normal_sigma = 0.205602;
	double exponentialMe_lambda = 18.250783;
	double exponentialLr_lambda = 4.251719;
	double paretoLr_alpha = 0.257896;
	double paretoLr_xm = 0.000000;
	double paretoMlh_alpha = 0.171674;
	double paretoMlh_xm = 0.000000;
	double cauchy_gamma = 0.000196;
	double cauchy_x0 = 0.033056;
	double acErr = 0.001;

	vec paramVec = zeros<vec>(2);
	vec infoCriterion = zeros<vec>(2);

	this->weibullFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), weibull_alpha, acErr))
	{
		cout << "weibullFitting alpha" << endl;
		return (false);
	}
	if (!RegressionTests::compareDouble(paramVec(1), weibull_betha, acErr))
	{
		cout << "weibullFitting betha" << endl;
		return (false);
	}

	this->normalFitting(interArrival, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), normal_mu, acErr))
	{
		cout << "normalFitting mu" << endl;
		return (false);
	}
	if (!RegressionTests::compareDouble(paramVec(1), normal_sigma, acErr))
	{
		cout << "normalFitting sigma" << endl;
		return (false);
	}

	this->exponentialMeFitting(interArrival, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), exponentialMe_lambda, acErr))
	{
		cout << "exponentialLrFitting lambda" << endl;
		return (false);
	}

	this->exponentialLrFitting(interArrival, *interArrivalCdf, paramVec,
			infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), exponentialLr_lambda, acErr))
	{
		cout << exponentialLr_lambda << ":" << paramVec(0) << endl;
		cout << "exponentialLrFitting lambda" << endl;
		return (false);
	}

	this->paretoLrFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), paretoLr_alpha, acErr))
	{
		cout << "paretoLrFitting alpha" << endl;
		return (false);
	}
	if (!RegressionTests::compareDouble(paramVec(1), paretoLr_xm, acErr))
	{
		cout << "paretoLrFitting xm" << endl;
		return (false);
	}

	this->paretoMlhFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), paretoMlh_alpha, acErr))
	{
		cout << "paretoMlhFitting alpha" << endl;
		return (false);
	}
	if (!RegressionTests::compareDouble(paramVec(1), paretoMlh_xm, acErr))
	{
		cout << "paretoMlhFitting xm" << endl;
		return (false);
	}

	this->cauchyFitting(interArrival, *interArrivalCdf, paramVec, infoCriterion);
	if (!RegressionTests::compareDouble(paramVec(0), cauchy_gamma, acErr))
	{
		cout << "cauchyFitting gamma " << paramVec(0) << endl;
		return (false);
	}
	if (!RegressionTests::compareDouble(paramVec(1), cauchy_x0, acErr))
	{
		cout << "cauchyFitting x0 " << paramVec(1) << "::" << cauchy_x0 << endl;
		return (false);
	}

	delete interArrivalCdf;

	return (true);
}

bool ModelFitter::test_modelSelection()
{

//mat M;
//M.load("CppAlgorithms/data_sample.txt");
//vec interArrival = sort(M.col(3)) + min_time;
	vec interArrival = sort(this->interArrivalSample) + this->min_time;
	int m = interArrival.size();

	list<double> list_interArrival;
	vec* interArrivalCdf;
	for (int i = 0; i < m; i++)
	{
		list_interArrival.push_back(interArrival(i));
	}
	interArrivalCdf = this->empiricalCdf(list_interArrival);

	list<StochasticModelFit>* modelList = NULL;
	modelList = this->fitModelsInterArrival(list_interArrival, "aic");

//int numberOfModels = modelVet[0].size;
//for (int i = 0; i < numberOfModels; i++)
//	cout << modelVet[i].modelName << " " << "modelVet[" << i << "] = "
//			<< modelVet[i].aic << endl;

	delete interArrivalCdf;
	delete modelList;
	return (true);
}

} // namespace statistics
} // namespace simitar
