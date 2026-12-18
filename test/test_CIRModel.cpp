#include "fixedincome/models/CIRModel.h"
#include <cmath>
#include <vector>
#include <iomanip>
#include <iostream>

int main()
{
	using namespace fixedincome;

	double r0 = 0.04;
	double t = 0.5;
	double T = 1.0;
	double rt = 0.045;
	double kappa = 0.6;
	double theta = 0.04;
	double sigma = 0.15;

	CIRModel model(
		kappa,
		theta,
		sigma);

	double Et = model.expectedShortRate(
		r0,
		t);

	double Vt = model.shortRateVariance(
		r0,
		t);

	double price = model.zeroCouponBondPrice(
		t,
		T,
		rt);

	std::cout
		<< std::fixed
		<< std::setprecision(12)
		<< "Expected short rate: "
		<< Et
		<< "\n"
		<< "Short rate variance: "
		<< Vt
		<< "\n"
		<< "Zero coupon bond price: "
		<< price
		<< "\n"
		<< std::endl;

	if (std::abs(model.expectedShortRate(0.04, 0.5) - 0.04) > 1e-12)
	{
		std::cerr
			<< "CIR expected short rate test FAILED.\n";

			return 1;
	}
	else
	{
		std::cout
			<< "CIR expected short rate test passed.\n"
			<< std::endl;
	}

	if (std::abs(model.shortRateVariance(0.04, 0.5) - 0.00033839127292948024) > 1e-12
		|| std::abs(model.shortRateVariance(0.04, 0.0) - 0.0) > 1e-12)
	{
		std::cerr
			<< "CIR variance test FAILED.\n";

		return 1;
	}
	else
	{
		std::cout
			<< "CIR variance test passed.\n"
			<< std::endl;
	}

	if (std::abs(model.zeroCouponBondPrice(0.5, 0.5, 0.04) - 1.0) > 1e-12
		|| std::abs(model.zeroCouponBondPrice(0.5, 1.0, 0.04) - 0.98021342) > 1e-8)
	{
		std::cerr
			<< "CIR zero coupon bond price test FAILED.\n";

			return 1;
	}
	else
	{
		std::cout
			<< "CIR zero coupon bond price test passed.\n"
			<< std::endl;
	}


	CIRModel deterministicModel(0.6, 0.04, 0.0);

	double B = -std::expm1(-0.6 * 0.5) / 0.6;

	double expectedPrice = std::exp(-0.04 * 0.5 - (0.045 - 0.04) * B);

	double actualPrice = deterministicModel.zeroCouponBondPrice(0.5, 1.0, 0.045);

	if (!std::isfinite(actualPrice) 
		|| std::abs(actualPrice - expectedPrice) > 1e-12)
	{
		std::cerr << "CIR sigma=0 test FAILED.\n";
		return 1;
	}

	return 0;
}