#include "fixedincome/instruments/FRA.h"
#include "fixedincome/pricing/FRAPricer.h"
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
	double startTime = 0.5;
	double endTime = 1.0;
	double fixedRate = 0.046;
	double accrualFactor = 0.5;
	FRA fra(
		notional,
		startTime,
		endTime,
		fixedRate,
		accrualFactor);

	double F = FRAPricer::forwardRate(
		fra,
		*curve); // const DiscountCurve& needs *curve, a pointer.

	double PV = FRAPricer::presentValue(
		fra,
		*curve);

	
	std::cout
		<< "Calibration quote: "
		<< F
		<< "      "
		<< "Fixed rate quote: "
		<< fixedRate
		<< "      "
		<< "Difference pf F - K: "
		<< F - fixedRate
		<< "      "
		<< "Present value: "
		<< PV
		<< std::endl;
	



	double offFixedRate = fixedRate - 0.006;
	FRA offMarketFRA(
		notional,
		startTime,
		endTime,
		offFixedRate,
		accrualFactor);

	double Foff = FRAPricer::forwardRate(
		offMarketFRA,
		*curve);
	double PVoff = FRAPricer::presentValue(
		offMarketFRA,
		*curve);

	std::cout
		<< "Calibration quote: "
		<< Foff
		<< "      "
		<< "Fixed rate quote: "
		<< offFixedRate
		<< "      "
		<< "Difference pf F - K: "
		<< Foff - offFixedRate
		<< "      "
		<< "Present value: "
		<< PVoff
		<< std::endl;
		
	return 0;
}