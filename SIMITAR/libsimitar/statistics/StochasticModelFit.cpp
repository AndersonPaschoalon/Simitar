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

StochasticModelFit::StochasticModelFit()
{
	this->m_modelName = NO_MODEL;
	this->m_param1 = 0;
	this->m_param2 = 0;
	this->m_aic = datum::nan;
	this->m_bic = datum::nan;
}

StochasticModelFit::StochasticModelFit(stochastic_functions sf, double param1, double param2,
		double aic, double bic)
{
	this->set(sf, param1, param2, aic, bic);
}

StochasticModelFit::StochasticModelFit(char* modelStr, double param1, double param2, double aic,
		double bic)
{
	this->set(modelStr, param1, param2, aic, bic);
}

StochasticModelFit::StochasticModelFit(const std::string& modelStr, double param1, double param2,
		double aic, double bic)
{
	this->set(modelStr, param1, param2, aic, bic);
}

double StochasticModelFit::aic() const
{
	return (this->m_aic);
}

double StochasticModelFit::bic() const
{
	return (this->m_bic);
}

std::string StochasticModelFit::strModelName() const
{
	return (stochasticModelInfo(this->m_modelName).label);
}

void StochasticModelFit::strModelName(char* cStr) const
{
	strcpy(cStr, stochasticModelInfo(this->m_modelName).label);
}

stochastic_functions StochasticModelFit::modelName() const
{
	return (this->m_modelName);
}

double StochasticModelFit::param1() const
{
	return (this->m_param1);
}

double StochasticModelFit::param2() const
{
	return (this->m_param2);
}

void StochasticModelFit::set(stochastic_functions sf, double param1, double param2, double aic,
		double bic)
{
	this->m_modelName = sf;
	this->m_param1 = param1;
	this->m_param2 = param2;
	this->m_aic = aic;
	this->m_bic = bic;
}

int StochasticModelFit::set(char* modelStr, double param1, double param2, double aic,
		double bic)
{
	int setRet = this->set(std::string(modelStr), param1, param2, aic, bic);
	return (setRet);
}

int StochasticModelFit::set(const std::string& modelStr, double param1, double param2, double aic,
		double bic)
{
	const StochasticModelInfo* info = stochasticModelInfo(modelStr);
	if (info == NULL)
	{
		fprintf(stderr,
				"Error: No valid stochastic model name `%s`. Setting default value: `%s`\n",
				modelStr.c_str(), LABEL_NO_MODEL);
		this->set(NO_MODEL, param1, param2, aic, bic);
		return (-1);
	}
	this->set(info->id, param1, param2, aic, bic);
	return (0);
}

void StochasticModelFit::setInforCriterion(information_criterion infoCrit)
{
	this->m_infoCrit = infoCrit;
}

bool StochasticModelFit::operator <(const StochasticModelFit& smf) const
{
	if (this->m_infoCrit == AIC)
	{
		return (this->m_aic < smf.aic());
	}
	else
	{
		return (this->m_bic < smf.bic());
	}
}

bool StochasticModelFit::operator >(const StochasticModelFit& smf) const
{
	if (this->m_infoCrit == AIC)
	{
		return (this->m_aic > smf.aic());
	}
	else
	{
		return (this->m_bic > smf.bic());
	}
}

StochasticModelFit::StochasticModelFit(const StochasticModelFit& other)
{
	this->m_modelName = other.modelName();
	this->m_param1 = other.param1();
	this->m_param2 = other.param2();
	this->m_aic = other.aic();
	this->m_bic = other.bic();
}

StochasticModelFit& StochasticModelFit::operator=(const StochasticModelFit& other) noexcept
{
	if (this != &other)
	{
		//m_modelName = other.m_modelName;
		this->m_modelName = other.modelName();
		this->m_param1 = other.param1();
		this->m_param2 = other.param2();
		this->m_aic = other.aic();
		this->m_bic = other.bic();
		this->m_infoCrit = other.m_infoCrit;
	}
	else
	{
		cerr
				<< "Attempted assignment of a StochasticModelFit object to itself"
				<< endl;
	}

	return (*this);
}

void StochasticModelFit::print() const
{
	cout << this->strModelName() << "(" << this->m_param1 << ", " << this->m_param2 << ") "
			<< "aic=" << this->m_aic << ", bic=" << this->m_bic << endl;
}

double StochasticModelFit::getRandom()
{
	unsigned seed =
			std::chrono::system_clock::now().time_since_epoch().count();
	return (this->getRandom(seed));
}

double StochasticModelFit::getRandom(unsigned seed)
{
	// the draw itself is the one of the generators (StochasticSampler)
	std::mt19937_64 generator(seed);
	const DistributionFamily* family =
			stochasticModelInfo(this->m_modelName).family;
	return ((family == NULL) ? .0 :
					family->sample(generator, this->m_param1, this->m_param2));
}

void StochasticModelFit::unity_tests()
{
	RegressionTests rt;

	rt.printHeader("class StochasticModelFit");
	rt.printTestResult("set method", this->test_set());
	rt.printTestResult("getRandom method", this->test_ramdom());
}

bool StochasticModelFit::test_set()
{
	//MESSER_LOG_INIT(LOG_LEVEL_SF);

	cout << "*4 Error messages should appear now*" << endl;

	int rr = 0;
	double alpha = 1.2;
	double beta = 0.314;
	double aa = -15;
	double bb = -7;
	char charM1[100];
	char charM2[100];
	strcpy(charM1, LABEL_CAUCHY);
	strcpy(charM2, LABEL_NO_MODEL);
	char charM3[] = "Blind Guardian";
	char charM4[] = "NO_MODEL";
	std::string strM1 = LABEL_CAUCHY;
	std::string strM2 = LABEL_NO_MODEL;
	std::string strM3 = "Blind Guardian";
	std::string strM4 = "NO_MODEL";
	char charM5[100];
	char charM6[100];
	char charM7[100];
	char charM8[100];
	char charM9[100];
	char charM10[100];
	char charM11[100];
	char charM12[100];
	char charM13[100];
	char charM14[100];
	char charM15[100];
	char charM16[100];
	strcpy(charM5, LABEL_EXPONENTIAL);
	strcpy(charM6, LABEL_EXPONENTIAL_LINEAR_REGRESSION);
	strcpy(charM7, LABEL_EXPONENTIAL_MEAN);
	strcpy(charM8, LABEL_NORMAL);
	strcpy(charM9, LABEL_NO_MODEL);
	strcpy(charM10, LABEL_PARETO);
	strcpy(charM11, LABEL_PARETO_LINEAR_REGRESSION);
	strcpy(charM12, LABEL_PARETO_MAXIMUM_LIKEHOOD);
	strcpy(charM13, LABEL_SINGLE_PACKET);
	strcpy(charM14, LABEL_WEIBULL);
	strcpy(charM15, LABEL_CAUCHY);
	strcpy(charM16, LABEL_CONSTANT);

	//MESSER_DEBUG("charM1=%s  @<%s, %s>", charM1);

	/// char
	rr = this->set(charM1, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM1);
		return (false);
	}
	rr = this->set(charM2, alpha, beta, aa, bb);
	if (rr < 0)
	{
		return (false);
	}
	rr = this->set(charM3, alpha, beta, aa, bb);
	if (rr == 0)
	{
		return (false);
	}
	rr = this->set(charM4, alpha, beta, aa, bb);
	if (rr == 0)
	{
		return (false);
	}
	/// string
	rr = this->set(strM1, alpha, beta, aa, bb);
	if (rr < 0)
	{
		return (false);
	}
	rr = this->set(strM2, alpha, beta, aa, bb);
	if (rr < 0)
	{
		return (false);
	}
	rr = this->set(strM3, alpha, beta, aa, bb);
	if (rr == 0)
	{
		return (false);
	}
	rr = this->set(strM4, alpha, beta, aa, bb);
	if (rr == 0)
	{
		return (false);
	}
	rr = this->set(charM5, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM5);
		return (false);
	}
	rr = this->set(charM6, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM6);
		return (false);
	}
	rr = this->set(charM6, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM6);
		return (false);
	}
	rr = this->set(charM6, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM6);
		return (false);
	}
	rr = this->set(charM7, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM7);
		return (false);
	}
	rr = this->set(charM8, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM8);
		return (false);
	}
	rr = this->set(charM9, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM9);
		return (false);
	}
	rr = this->set(charM10, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM10);
		return (false);
	}
	rr = this->set(charM11, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM11);
		return (false);
	}
	rr = this->set(charM12, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM12);
		return (false);
	}
	rr = this->set(charM13, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM13);
		return (false);
	}
	rr = this->set(charM14, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM14);
		return (false);
	}
	rr = this->set(charM15, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM15);
		return (false);
	}
	rr = this->set(charM16, alpha, beta, aa, bb);
	if (rr < 0)
	{
		//MESSER_CRIT("Test error at %s  @<%s, %s>", charM16);
		return (false);
	}

	//MESSER_LOG_END();
	return (true);
}

bool StochasticModelFit::test_ramdom()
{
	cout << "getRandom: This is a just a visual test\n";

	const int nrolls = 1000; // number of experiments
	const int nstars = 500; // maximum number of stars to distribute

	this->set(WEIBULL, 2.0, 4.0, 0, 0);
	unsigned seed = 77;
	int pw[10] =
	{ };

	for (int i = 0; i < nrolls; ++i)
	{
		double number = this->getRandom(seed);
		seed++;
		if (number < 10)
			++pw[int(number)];
	}

	std::cout << "weibull_distribution (2.0,4.0):" << std::endl;

	for (int i = 0; i < 10; ++i)
	{
		std::cout << i << "-" << (i + 1) << ": ";
		std::cout << std::string(pw[i] * nstars / nrolls, '*') << std::endl;
	}

	this->set(EXPONENTIAL, 3.5, 0, 0, 0);

	const int nintervals = 20; // number of intervals

	int pe[nintervals] =
	{ };

	for (int i = 0; i < nrolls; ++i)
	{
		double number = this->getRandom();
		if (number < 1.0)
			++pe[int(nintervals * number)];
	}

	std::cout << "exponential_distribution (3.5):" << std::endl;
	std::cout << std::fixed;
	std::cout.precision(1);

	for (int i = 0; i < nintervals; ++i)
	{
		std::cout << float(i) / nintervals << "-"
				<< float(i + 1) / nintervals << ": ";
		std::cout << std::string(pe[i] * nstars / nrolls, '*') << std::endl;
	}

	this->set(NORMAL, 5.0, 2.0, 0, 0);

	int pn[10] =
	{ };

	for (int i = 0; i < nrolls; ++i)
	{
		double number = this->getRandom();
		if ((number >= 0.0) && (number < 10.0))
			++pn[int(number)];
	}

	std::cout << "normal_distribution (5.0,2.0):" << std::endl;

	for (int i = 0; i < 10; ++i)
	{
		std::cout << i << "-" << (i + 1) << ": ";
		std::cout << std::string(pn[i] * nstars / nrolls, '*') << std::endl;
	}

	this->set(CAUCHY, 5.0, 1.0, 0, 0);

	int pc[10] =
	{ };

	for (int i = 0; i < nrolls; ++i)
	{
		double number = this->getRandom();
		if ((number >= 0.0) && (number < 10.0))
			++pc[int(number)];
	}

	std::cout << "cauchy_distribution (5.0,1.0):" << std::endl;

	for (int i = 0; i < 10; ++i)
	{
		std::cout << i << "-" << (i + 1) << ": ";
		std::cout << std::string(pc[i] * nstars / nrolls, '*') << std::endl;
	}

	this->set(PARETO, 0.1, 0.5, 0, 0);

	int pp[10] =
	{ };

	for (int i = 0; i < nrolls; ++i)
	{
		double number = this->getRandom();
		if ((number >= 0.0) && (number < 10.0))
			++pp[int(number)];
	}

	std::cout << "pareto_distribution (0.1, 0.5):" << std::endl;

	for (int i = 0; i < 10; ++i)
	{
		std::cout << i << "-" << (i + 1) << ": ";
		std::cout << std::string(pp[i] * nstars / nrolls, '*') << std::endl;
	}

	return (true);
}

} // namespace statistics
} // namespace simitar
