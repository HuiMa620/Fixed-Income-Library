#include "fixedincome/models/VasicekMonteCarlo.h"
#include "fixedincome/models/VasicekModel.h"
#include <iostream>
#include <cmath>
#include <iomanip>

int main()
{
	using namespace fixedincome;

	double r0 = 0.05;
	double kappa = 0.6;
	double theta = 0.04;
	double sigma = 0.015;
	double T = 1.0;

	std::size_t steps = 10'000;
	std::size_t paths = 100'000;
	std::uint64_t seed = 42;

	// analytical model
	VasicekModel model(
		kappa,
		theta,
		sigma);
	double analyticalPrice = model.zeroCouponBondPrice(0.0, T, r0);

	auto mcResult = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		16);

	double absError = std::abs(analyticalPrice - mcResult.price);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Analytical price: "
		<< analyticalPrice
		<< "\n"
		<< "Monte Carlo price (16 thread): "
		<< mcResult.price
		<< "\n"
		<< "Absolute error: "
		<< absError
		<< "\n"
		<< "Standard error: "
		<< mcResult.standardError
		<< "\n"
		<< "95% CI: [" << mcResult.ciLower << ", "
		<< mcResult.ciUpper << "]\n"
		<< std::endl;

	if (!std::isfinite(mcResult.price)
		|| !std::isfinite(mcResult.standardError)
		|| !std::isfinite(mcResult.ciLower)
		|| !std::isfinite(mcResult.ciUpper)
		|| !std::isfinite(absError) 
		|| absError > 1e-3)
	{
		std::cerr
			<< "Vasicek Monte Carlo Model test Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "Vasicek Monte Carlo model test passed.\n"
			<< std::endl;
	}

	auto mcSigma0 = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		0.0,
		T,
		steps,
		paths,
		seed,
		16);

	if (mcSigma0.standardError > 1e-8)
	{
		std::cerr
			<< "Sigma = 0 did not result in standard error = 0.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "Sigma = 0 result in standard error = 0.\n"
			<< std::endl;
	}


	auto mcResult0 = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		16);

	double absError0 = std::abs(analyticalPrice - mcResult0.price);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Analytical price: "
		<< analyticalPrice
		<< "\n"
		<< "Monte Carlo price: "
		<< mcResult0.price
		<< "\n"
		<< "Absolute error: "
		<< absError0
		<< "\n"
		<< "Standard error: "
		<< mcResult0.standardError
		<< "\n"
		<< "95% CI: [" << mcResult0.ciLower << ", "
		<< mcResult0.ciUpper << "]\n"
		<< std::endl;

	if (!std::isfinite(mcResult0.price)
		|| !std::isfinite(mcResult0.standardError)
		|| !std::isfinite(mcResult0.ciLower)
		|| !std::isfinite(mcResult0.ciUpper)
		|| !std::isfinite(absError0)
		|| absError0 > 1e-3)
	{
		std::cerr
			<< "Vasicek Monte Carlo Model test Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "Vasicek Monte Carlo model test passed.\n"
			<< std::endl;
	}


	auto mcResult1 = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		1);

	double absError1 = std::abs(analyticalPrice - mcResult1.price);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Analytical price: "
		<< analyticalPrice
		<< "\n"
		<< "Monte Carlo price (1 thread): "
		<< mcResult1.price
		<< "\n"
		<< "Absolute error: "
		<< absError1
		<< "\n"
		<< "Standard error: "
		<< mcResult1.standardError
		<< "\n"
		<< "95% CI: [" << mcResult1.ciLower << ", "
		<< mcResult1.ciUpper << "]\n"
		<< std::endl;

	if (!std::isfinite(mcResult1.price)
		|| !std::isfinite(mcResult1.standardError)
		|| !std::isfinite(mcResult1.ciLower)
		|| !std::isfinite(mcResult1.ciUpper)
		|| !std::isfinite(absError1)
		|| absError1 > 1e-3)
	{
		std::cerr
			<< "Vasicek Monte Carlo Model test Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "Vasicek Monte Carlo model test passed.\n"
			<< std::endl;
	}


	auto mcResult4 = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		r0,
		kappa,
		theta,
		sigma,
		T,
		steps,
		paths,
		seed,
		4);

	double absError4 = std::abs(analyticalPrice - mcResult4.price);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Analytical price: "
		<< analyticalPrice
		<< "\n"
		<< "Monte Carlo price (4 thread): "
		<< mcResult4.price
		<< "\n"
		<< "Absolute error: "
		<< absError4
		<< "\n"
		<< "Standard error: "
		<< mcResult4.standardError
		<< "\n"
		<< "95% CI: [" << mcResult4.ciLower << ", "
		<< mcResult4.ciUpper << "]\n"
		<< std::endl;

	if (!std::isfinite(mcResult4.price)
		|| !std::isfinite(mcResult4.standardError)
		|| !std::isfinite(mcResult4.ciLower)
		|| !std::isfinite(mcResult4.ciUpper)
		|| !std::isfinite(absError)
		|| absError4 > 1e-3)
	{
		std::cerr
			<< "Vasicek Monte Carlo Model test Failed.\n";
		return 1;
	}
	else
	{
		std::cout
			<< "Vasicek Monte Carlo model test passed.\n"
			<< std::endl;
	}


	

	return 0;
}