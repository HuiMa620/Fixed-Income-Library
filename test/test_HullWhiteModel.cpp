#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/ZeroCurve.h"
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <vector>
#include <iostream>

int main()
{
	using namespace fixedincome;

	double a = 0.04;
	double sigma = 0.01;

	std::vector<double> times = {
		0.0, 0.25, 0.5, 1.0,
		2.0, 3.0, 5.0, 7.0,
		10.0, 15.0, 20.0, 30.0
	};

	std::vector<double> discountRates = {
		0.0400, 0.0398, 0.0395, 0.0390,
		0.0380, 0.0375, 0.0370, 0.0365,
		0.0360, 0.0355, 0.0350, 0.0345
	};

	auto discountCurve =
		std::make_shared<ZeroCurve>(times, discountRates);

	HullWhiteModel analyticalModel(
		a,
		sigma,
		*discountCurve);

	std::vector<double> t = { 0.5, 1.0, 1.5, 2.0, 5.0, 10.0 };

	for (auto tValue : t)
	{
		double T = tValue * 2;
		double f = analyticalModel.expectedShortRate(tValue);
		double Er = analyticalModel.shortRateVariance(tValue);
		double p = analyticalModel.zeroCouponBondPrice(
			tValue,
			T,
			analyticalModel.expectedShortRate(tValue));

		std::cout
			<< std::fixed
			<< std::setprecision(10)
			<< "t: " << tValue << ", " << "T: " << T << "\n"
			<< "Expected short rate: " << f << "\n"
			<< "Short rate variance: " << Er << "\n"
			<< "Price: " << p << "\n"
			<< std::endl;
	}

	std::vector<double> T = { 0.5, 1.0, 2.0, 5.0, 10.0 };

	for (double TValue : T)
	{
		double r0 = analyticalModel.instantaneousForward(0.0);

		double modelPrice = analyticalModel.zeroCouponBondPrice(0.0, TValue, r0);

		double marketPrice = discountCurve->discount(TValue);

		if (!std::isfinite(modelPrice) || std::abs(modelPrice - marketPrice) > 1e-10)
		{
			std::cerr
				<< "Market curve fitting FAILED.\n";
			return 1;
		}
	}

	for (double tValue : t)
	{
		double r0 = analyticalModel.instantaneousForward(0.0);
		double modelPrice = analyticalModel.zeroCouponBondPrice(
			tValue,
			tValue,
			r0);

		if (!std::abs(modelPrice) || std::abs(modelPrice - 1.0) > 1e-10)
		{
			std::cerr
				<< "t = T test FAILED.\n";
			return 1;
		}

		double thetaValue = analyticalModel.theta(tValue);

		if (!std::isfinite(thetaValue))
		{
			std::cerr
				<< "Theta test FAILED.\n";
			return 1;
		}

	}

	double price = analyticalModel.zeroCouponBondPrice(1.0, 1.0, 0.04);

	if (!std::isfinite(price) || std::abs(price - 1.0) > 1e-12)
	{
		std::cerr
			<< "Maturity test FAILED.\n";

		return 1;
	}

	for (double tValue : {0.1, 0.75, 1.5, 4.0, 8.0})
	{
		double thetaValue = analyticalModel.theta(tValue);

		if (!std::isfinite(thetaValue))
		{
			std::cerr
				<< "Theta test FAILED.\n";
			return 1;
		}
	}

	HullWhiteModel analyticalModelSigma0(
		a,
		0.0,
		*discountCurve);

	for (auto tValue : t)
	{
		double T = 2 * tValue;

		double sigma0Variance = analyticalModelSigma0.shortRateVariance(tValue);
		double rt = analyticalModelSigma0.expectedShortRate(tValue);

		double modelPrice = analyticalModelSigma0.zeroCouponBondPrice(
			tValue,
			T,
			rt);

		double expectedPrice = discountCurve->discount(T) / discountCurve->discount(tValue);

		if (!std::isfinite(modelPrice) || std::abs(modelPrice - expectedPrice) > 1e-10)
		{
			std::cerr
				<< "Sigma = 0 bond price test FAILED.\n";
			return 1;
		}


		if (!std::isfinite(sigma0Variance) || sigma0Variance > 1e-10)
		{
			std::cerr
				<< "Variance with sigma = 0 test FAILED.\n";

			return 1;
		}
	}

	

	return 0;
}