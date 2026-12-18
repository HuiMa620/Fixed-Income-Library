#include "fixedincome/models/HullWhiteMonteCarlo.h"
#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/ZeroCurve.h"
#include <cmath>
#include <vector>
#include <iomanip>
#include <iostream>

int main()
{
	using namespace fixedincome;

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

	double a = 0.1;
	double sigma = 0.01;
	std::size_t steps = 10'000;
	std::size_t paths = 100'000;
	std::uint64_t seed = 42;
	
	std::vector<double> maturities = { 0.0, 0.5, 1.0, 1.5, 2.0, 5.0 };
	
	HullWhiteModel model(
		a,
		sigma,
		*discountCurve);

	std::size_t threadCount = 16;
	for (double T : maturities)
	{
		double analyticalPrice = discountCurve->discount(T);
		auto mcResult = HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
			model,
			T,
			steps,
			paths,
			seed,
			threadCount);

		double priceError = std::abs(analyticalPrice - mcResult.price);
		double stdError = mcResult.standardError;
		double ciUpper = mcResult.ciUpper;
		double ciLower = mcResult.ciLower;

		std::cout
			<< std::fixed
			<< std::setprecision(10)
			<< "Analytical price: " << analyticalPrice << "\n"
			<< "Monte Carlo price: " << mcResult.price << "\n"
			<< "Price error: " << priceError << "\n"
			<< "Standard error: " << stdError << "\n"
			<< "CI 95%: [" << ciLower << ", " << ciUpper << "]" << "\n"
			<< std::endl;

		if (priceError > 1e-3
			|| !std::isfinite(mcResult.price)
			|| !std::isfinite(priceError)
			|| !std::isfinite(stdError)
			|| !std::isfinite(ciUpper)
			|| !std::isfinite(ciLower))
		{
			throw std::invalid_argument(
				"Hull-Whilte Monte Carlo Model test Failed.\n");
		}
	}

	std::cout
		<< "Hull-Whilte Monte Carlo Model test passed.\n"
		<< std::endl;

	double T = 2.0;
	std::vector<std::size_t> stepsList = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10'000 };
	for (auto step : stepsList)
	{
		double analyticalPrice = discountCurve->discount(T);
		auto mcResult = HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
			model,
			T,
			step,
			paths,
			seed,
			threadCount);

		double priceError = std::abs(analyticalPrice - mcResult.price);

		std::cout
			<< "Steps: " << step
			<< " | Error: " << priceError
			<< " | SE: " << mcResult.standardError
			<< " | Error/SE: " << priceError / mcResult.standardError
			<< "\n";

		if (priceError > 1e-3
			|| !std::isfinite(mcResult.price)
			|| !std::isfinite(priceError))
		{
			throw std::invalid_argument(
				"Hull-Whilte Monte Carlo Model convergence test for steps FAILED.\n");
		}

	}

	std::cout
		<< "Hull-Whilte Monte Carlo Model convergence test for steps passed.\n"
		<< std::endl;

	std::vector<std::size_t> pathsList = { 1000, 5000, 10'000, 15'000, 20'000 };
	for (auto path : pathsList)
	{
		double analyticalPrice = discountCurve->discount(T);
		auto mcResult = HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
			model,
			T,
			steps,
			path,
			seed,
			threadCount);

		double priceError = std::abs(analyticalPrice - mcResult.price);

		std::cout
			<< "Paths: " << path
			<< " | Error: " << priceError
			<< " | SE: " << mcResult.standardError
			<< " | Error/SE: " << priceError / mcResult.standardError
			<< "\n";

		if (priceError > 1e-3
			|| !std::isfinite(mcResult.price)
			|| !std::isfinite(priceError))
		{
			throw std::invalid_argument(
				"Hull-Whilte Monte Carlo Model convergence test for paths FAILED.\n");
		}

	}

	std::cout
		<< "Hull-Whilte Monte Carlo Model convergence test for paths passed.\n"
		<< std::endl;


	
	HullWhiteModel modelSigma0(
		a,
		0.0,
		*discountCurve);

	T = 2.0;
	double analyticalPriceSigma0 = discountCurve->discount(T);
	
	auto mcResultSigma0 = HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
		modelSigma0,
		T,
		steps,
		paths,
		seed,
		threadCount);

	double mcPriceSigma0 = HullWhiteMonteCarlo::zeroCouponBondPrice(
		modelSigma0,
		T,
		steps,
		paths,
		seed,
		threadCount);

	if (!std::isfinite(mcResultSigma0.price)
		|| !std::isfinite(mcResultSigma0.standardError)
		|| !std::isfinite(mcPriceSigma0)
		|| std::abs(mcResultSigma0.price - mcPriceSigma0) > 1e-10
		|| std::abs(mcResultSigma0.price - analyticalPriceSigma0) > 1e-4
		|| mcResultSigma0.standardError > 1e-6)
	{
		throw std::runtime_error(
			"Hull-White sigma=0 test FAILED.");
	}
	else
	{
		std::cout
			<< "Hull-Whilte Monte Carlo Model test with sigma = 0 passed.\n"
			<< std::endl;
	}

	return 0;
}