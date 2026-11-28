#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

int main()
{
	using namespace fixedincome;

	std::vector<DepositHelper> deposits = {
		DepositHelper(
		0.5,
		0.048,
		0.5)
	};

	std::vector<FRAHelper> fras = {
		FRAHelper(
			0.5,
			1.0,
			0.046,
			0.5)
	};

	std::vector<SwapHelper> swaps = {
		SwapHelper(
			2.0,
			0.05,
			{ 0.5, 1.0, 1.5, 2.0 },
			{ 0.5, 0.5, 0.5, 0.5 })
	};


	std::unique_ptr<DiscountCurve> curve = CurveBootstrapper::bootstrap(
		deposits,
		fras,
		swaps);

	double notional = 1000000.0;
	double fixedRate = 0.05;
	std::vector<double> paymentTimes = { 0.5, 1.0, 1.5, 2.0 };
	std::vector<double> accrualFactors = { 0.5, 0.5, 0.5, 0.5 };

	InterestRateSwap Swap(
		notional,
		fixedRate,
		paymentTimes,
		accrualFactors);

	std::cout
		<< "Single curve floating leg present value: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::floatingLegPV(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Multi curve (same curve) floating leg present value: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::floatingLegPV(Swap, *curve, *curve)
		<< std::endl;

	std::cout
		<< " "
		<< std::endl;

	std::cout
		<< "Single curve par rate: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::parRate(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Multi curve (same curve) par rate: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::parRate(Swap, *curve, *curve)
		<< std::endl;

	std::cout
		<< " "
		<< std::endl;

	std::cout
		<< "Single curve present value: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::presentValue(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Multi curve (same curve) present value: "
		<< std::setw(10)
		<< std::setprecision(10)
		<< SwapPricer::presentValue(Swap, *curve, *curve)
		<< std::endl;

	std::cout
		<< " "
		<< std::endl;

	// use two curves for multi curve framework pricing
	std::vector<double> times = { 0.0, 0.5, 1.0, 1.5, 2.0 };
	std::vector<double> discountFactors = { 1.0, 0.975, 0.950, 0.925, 0.900 };
	LogLinearDiscountCurve projectionCurve(
		times,
		discountFactors);
	
	std::cout
		<< "Multi curve floating leg PV: "
		<< SwapPricer::floatingLegPV(Swap, *curve, projectionCurve)
		<< "\n"
		<< "Multi curve par rate: "
		<< SwapPricer::parRate(Swap, *curve, projectionCurve)
		<< "\n"
		<< "Multi curve PV: "
		<< SwapPricer::presentValue(Swap, *curve, projectionCurve)
		<< std::endl;


	return 0;

}