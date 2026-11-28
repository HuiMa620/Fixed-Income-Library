#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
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
		<< "Annuity: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::annuity(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Fixed leg present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::fixedLegPV(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Floating leg present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::floatingLegPV(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Par rate: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::parRate(Swap, *curve)
		<< std::endl;

	std::cout
		<< "Present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::presentValue(Swap, *curve)
		<< std::endl;

	double fixedRateOff = 0.045;
	InterestRateSwap SwapOff(
		notional,
		fixedRateOff,
		paymentTimes,
		accrualFactors);

	std::cout
		<< "      "
		<< std::endl;

	std::cout
		<< "Off market swap data"
		<< std::endl;

	std::cout
		<< "Annuity: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::annuity(SwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Fixed leg present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::fixedLegPV(SwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Floating leg present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::floatingLegPV(SwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Par rate: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::parRate(SwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< SwapPricer::presentValue(SwapOff, *curve)
		<< std::endl;


	return 0;
}