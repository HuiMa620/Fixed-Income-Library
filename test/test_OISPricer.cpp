#include "fixedincome/instruments/OvernightIndexSwap.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/pricing/OISPricer.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/pricing/OISPricer.h"
#include <vector>
#include <cmath>
#include <iostream>
#include <iomanip>

int main()
{
	using namespace fixedincome;

	// test OISHelper
	std::vector<double> paymentTimes = {
		0.5,
		1.0,
		1.5,
		2.0 };

	std::vector<double> accrualFactors = {
		0.5,
		0.5,
		0.5,
		0.5 };

	OISHelper OIS{
		2.0,
		0.045,
		paymentTimes,
		accrualFactors };

	std::vector<double> previousDiscountFactors = {
		0.99,
		0.98,
		0.97 };
	
	double D2 = OIS.impliedDiscountFactor(previousDiscountFactors);

	std::cout
		<< "Maturity: "
		<< OIS.maturity()
		<< "      "
		<< "Swap rate: "
		<< OIS.swapRate()
		<< "      "
		<< "Implied discount factor D(2): "
		<< D2
		<< std::endl;


	// test OISPricer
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
	
	OvernightIndexSwap OISwap(
		notional,
		fixedRate,
		paymentTimes,
		accrualFactors);

	std::cout
		<< "   "
		<< std::endl;

	std::cout
		<< "Annuity: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::annuity(OISwap, *curve)
		<< std::endl;

	std::cout
		<< "Fixed leg PV: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::fixedLegPV(OISwap, *curve)
		<< std::endl;

	std::cout
		<< "Floating leg PV: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::floatingLegPV(OISwap, *curve)
		<< std::endl;

	std::cout
		<< "Par rate: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::parRate(OISwap, *curve)
		<< std::endl;

	std::cout
		<< "Present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::presentValue(OISwap, *curve)
		<< std::endl;


	double fixedRateOff = fixedRate + 0.005;
	OvernightIndexSwap OISwapOff(
		notional,
		fixedRateOff,
		paymentTimes,
		accrualFactors);

	std::cout
		<< "   "
		<< std::endl;

	std::cout
		<< "Off market annuity: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::annuity(OISwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Off market fixed leg PV: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::fixedLegPV(OISwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Off market floating leg PV: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::floatingLegPV(OISwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Off market par rate: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::parRate(OISwapOff, *curve)
		<< std::endl;

	std::cout
		<< "Off market present value: "
		<< std::setw(30)
		<< std::setprecision(18)
		<< OISPricer::presentValue(OISwapOff, *curve)
		<< std::endl;


	return 0;

}