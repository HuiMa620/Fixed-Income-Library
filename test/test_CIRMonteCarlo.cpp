#include "fixedincome/models/CIRMonteCarlo.h"
#include "fixedincome/models/CIRmodel.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <algorithm>
#include <thread>
#include <iomanip>


int main()
{
	using namespace fixedincome;

	double r0 = 0.04;
	double kappa = 0.6;
	double theta = 0.04;
	double sigma = 0.15;
	double T = 1.0;

	std::size_t steps = 10'000;
	std::size_t paths = 100'000;
	std::uint64_t seed = 42;
	std::size_t threadCount = 16;

	CIRModel analyticalModel(
		kappa,
		theta,
		sigma);

	double analyticalPrice = analyticalModel.zeroCouponBondPrice(
		0.0,
		T,
		r0);
	
	auto mcResult = CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		threadCount);

	double priceError = std::abs(analyticalPrice - mcResult.price);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Analytical price: " << analyticalPrice << "\n"
		<< "Monte Carlo price: " << mcResult.price << "\n"
		<< "Absolute error: " << priceError << "\n"
		<< "Standard error: " << mcResult.standardError << "\n"
		<< "95% CI: [" << mcResult.ciLower << ", " << mcResult.ciUpper << "]" << "\n"
		<< std::endl;

	if (!std::isfinite(mcResult.price)
		|| !std::isfinite(mcResult.standardError)
		|| !std::isfinite(mcResult.ciLower)
		|| !std::isfinite(mcResult.ciUpper)
		|| priceError > 1e-3)
	{
		std::cerr
			<< "CIR Monte Carlo Model test Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "CIR Monte Carlo model test passed.\n"
			<< std::endl;
	}

	auto mcResult0 = CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		0);

	double priceError0 = std::abs(analyticalPrice - mcResult0.price);

	if (!std::isfinite(mcResult0.price)
		|| !std::isfinite(mcResult0.standardError)
		|| !std::isfinite(mcResult0.ciLower)
		|| !std::isfinite(mcResult0.ciUpper)
		|| priceError0 > 1e-3)
	{
		std::cerr
			<< "CIR Monte Carlo Model test (threadcount = 0) Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "CIR Monte Carlo model test (threadcount = 0) passed.\n"
			<< std::endl;
	}

	auto mcResult1 = CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		1);

	double priceError1 = std::abs(analyticalPrice - mcResult1.price);

	if (!std::isfinite(mcResult1.price)
		|| !std::isfinite(mcResult1.standardError)
		|| !std::isfinite(mcResult1.ciLower)
		|| !std::isfinite(mcResult1.ciUpper)
		|| priceError1 > 1e-3)
	{
		std::cerr
			<< "CIR Monte Carlo Model test (threadcount = 1) Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "CIR Monte Carlo model test (threadcount = 1) passed.\n"
			<< std::endl;
	}

	auto mcResult4 = CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		4);

	double priceError4 = std::abs(analyticalPrice - mcResult4.price);

	if (!std::isfinite(mcResult4.price)
		|| !std::isfinite(mcResult4.standardError)
		|| !std::isfinite(mcResult4.ciLower)
		|| !std::isfinite(mcResult4.ciUpper)
		|| priceError4 > 1e-3)
	{
		std::cerr
			<< "CIR Monte Carlo Model test (threadcount = 4) Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "CIR Monte Carlo model test (threadcount = 4) passed.\n"
			<< std::endl;
	}

	auto mcResult10 = CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		10);

	double priceError10 = std::abs(analyticalPrice - mcResult10.price);

	if (!std::isfinite(mcResult10.price)
		|| !std::isfinite(mcResult10.standardError)
		|| !std::isfinite(mcResult10.ciLower)
		|| !std::isfinite(mcResult10.ciUpper)
		|| priceError10 > 1e-3)
	{
		std::cerr
			<< "CIR Monte Carlo Model test (threadcount = 10) Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "CIR Monte Carlo model test (threadcount = 10) passed.\n"
			<< std::endl;
	}


	return 0;
}