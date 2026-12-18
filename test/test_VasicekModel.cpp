#include "fixedincome/models/VasicekModel.h"
#include <cmath>
#include <vector>
#include <iomanip>
#include <iostream>

int main()
{
	using namespace fixedincome;

	double kappa = 0.6;
	double theta = 0.04;
	double sigma = 0.015;

	VasicekModel model(
		kappa,
		theta,
		sigma);

	double r1 = model.expectedShortRate(
		0.05, // r0
		0.0); // t

	double r2 = model.expectedShortRate(
		0.05,
		1.0);

	double v1 = model.shortRateVariance(0.0); // t

	double v2 = model.shortRateVariance(1.0);

	double p1 = model.zeroCouponBondPrice(
		1.0, // t
		1.0, // T
		0.05); // rt

	double p2 = model.zeroCouponBondPrice(
		0.0,
		1.0,
		0.05);

	if (!std::isfinite(r1)
		|| !std::isfinite(r2)
		|| !std::isfinite(v1)
		|| !std::isfinite(v2)
		|| !std::isfinite(p1)
		|| !std::isfinite(p2)
		|| std::abs(r1 - 0.05) > 1e-10
		|| std::abs(r2 - 0.04548811636) > 1e-10
		|| std::abs(v1) > 1e-12
		|| std::abs(v2 - 0.0001310260853) > 1e-10
		|| std::abs(p1 - 1.0) > 1e-12
		|| std::abs(p2 - 0.95361494) > 1e-8)
	{
		std::cerr
			<< "Vasicek Model test Failed.\n";
			return 1;
	}
	else
	{
		std::cout
			<< "Vasicek Model test passed.\n"
			<< std::endl;
	}

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Expected short rate 1: "
		<< r1
		<< "\n"
		<< "Expected short rate 2: "
		<< r2
		<< "\n"
		<< "Short rate variance 1: "
		<< v1
		<< "\n"
		<< "Short rate variance 2: "
		<< v2
		<< "\n"
		<< "Zero coupon bond price 1: "
		<< p1
		<< "\n"
		<< "Zero coupon bond price: "
		<< p2
		<< "\n"
		<< std::endl;

	VasicekModel modelSigma0(
		kappa,
		theta,
		0.0);

	double sigma0p1 = modelSigma0.zeroCouponBondPrice(
		0.5, // t
		1.0, // T
		0.05); // rt

	double sigma0p2 = modelSigma0.zeroCouponBondPrice(
		0.0,
		1.0,
		0.05);

	double tau1 = 1.0 - 0.5;
	double tau2 = 1.0;

	double B1 = -std::expm1(-kappa * tau1) / kappa;
	double B2 = -std::expm1(-kappa * tau2) / kappa;

	double expectedP1 = std::exp(
		-theta * tau1 - (0.05 - theta) * B1);

	double expectedP2 = std::exp(
		-theta * tau2 - (0.05 - theta) * B2);

	if (!std::isfinite(sigma0p1)
		|| !std::isfinite(sigma0p2)
		|| std::abs(sigma0p1 - expectedP1) > 1e-10
		|| std::abs(sigma0p2 - expectedP2) > 1e-10)
	{
		std::cerr
			<< "Zero volatility test FAILED.\n";
		return 1;
	}

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "sigma = 0, p1: "
		<< sigma0p1
		<< "\n"
		<< "sigma = 0, p2: "
		<< sigma0p2
		<< "\n"
		<< std::endl;


	double zeroMaturityP1 = model.zeroCouponBondPrice(
		0.5, // t
		0.5, // T
		0.05); // rt

	double zeroMaturityP2 = model.zeroCouponBondPrice(
		2.0,
		2.0,
		0.05);

	if (std::abs(zeroMaturityP1 - 1.0) > 1e-10 || std::abs(zeroMaturityP2 - 1.0) > 1e-10)
	{
		throw std::invalid_argument(
			"Zero maturity test FAILED.\n");
	}

	return 0;
}