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

	std::vector<double> forwardPaymentTimes = { 1.0, 1.5, 2.0 };
	std::vector<double> forwardAccrualFactors = { 0.5, 0.5, 0.5 };
	double forwardStartTime = 0.5;

	InterestRateSwap forwardSwap(
		notional,
		fixedRate,
		forwardStartTime,
		forwardPaymentTimes,
		forwardAccrualFactors);

	double forwardSwapPV = SwapPricer::presentValue(
		forwardSwap,
		*curve,
		*curve);

	double expectedPV = forwardSwap.notional()
		* SwapPricer::annuity(forwardSwap, *curve)
		* (SwapPricer::parRate(forwardSwap, *curve, *curve) - forwardSwap.fixedRate());

	double error = std::abs(forwardSwapPV - expectedPV);

	if (error < 1e-6)
	{
		std::cout
			<< "Forward-starting IRS parity test passed.\n";
	}
	else
	{
		std::cerr
			<< "Forward-starting IRS parity test FAILED.\n";
		return 1;
	}

	double floatingPV = SwapPricer::floatingLegPV(
		forwardSwap,
		*curve,
		*curve);

	double expectedFloatingPV =
		forwardSwap.notional()
		* (curve->discount(forwardSwap.startTime())
			- curve->discount(forwardSwap.maturity()));

	double floatingError =
		std::abs(floatingPV - expectedFloatingPV);

	if (floatingError < 1e-6)
	{
		std::cout
			<< "Forward-starting floating leg test passed.\n";
	}
	else
	{
		std::cerr
			<< "Forward-starting floating leg test FAILED.\n";
		return 1;
	}

	double pvSingle = SwapPricer::presentValue(
		forwardSwap,
		*curve);

	double pvMulti =
		SwapPricer::presentValue(
			forwardSwap,
			*curve,
			*curve);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Single curve PV: "
		<< pvSingle
		<< "\n"
		<< "Multi curve PV: "
		<< pvMulti
		<< std::endl;


	return 0;
}