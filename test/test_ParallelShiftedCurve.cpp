#include "fixedincome/curves/ParallelShiftedCurve.h"
#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/pricing/SwapPricer.h"
#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>


int main()
{
	using namespace fixedincome;

	std::vector<double> times = {
		0.0,
		1.0,
		2.0,
		3.0
	};

	std::vector<double> zeroRates = {
		0.04, // first value 
		0.04,
		0.045,
		0.05
	};

	std::vector<double> discountFactors;
	for (std::size_t i = 0; i < times.size(); ++i)
	{
		double D = std::exp(-zeroRates[i] * times[i]);
		discountFactors.push_back(D);
	}


	LogLinearDiscountCurve baseCurve(
		times,
		discountFactors);

	ParallelShiftedCurve upCurve(
		baseCurve,
		0.0001);

	ParallelShiftedCurve downCurve(
		baseCurve,
		-0.0001);

	std::cout
		<< "z up:"
		<< upCurve.zeroRate(1.0)
		<< "\n"
		<< "z down: "
		<< downCurve.zeroRate(1.0)
        << "\n"
		<< std::endl;


    std::vector<OISHelper> discountOISs = {
        OISHelper(
            0.5,
            0.048,
            { 0.5 },
            { 0.5 }),

        OISHelper(
            1.0,
            0.048,
            { 0.5, 1.0 },
            { 0.5, 0.5 }),

        OISHelper(
            2.0,
            0.055,
            { 0.5, 1.0, 1.5, 2.0 },
            { 0.5, 0.5, 0.5, 0.5 })
    };

    std::unique_ptr<DiscountCurve> discountCurve =
        CurveBootstrapper::bootstrap(
            discountOISs);

    // to calculate projection curve
    std::vector<DepositHelper> projectionDeposits = {
    DepositHelper(0.5, 0.052, 0.5)
    };

    std::vector<FRAHelper> projectionFras = {
        FRAHelper(0.5, 1.0, 0.053, 0.5)
    };

    std::vector<SwapHelper> projectionSwaps = {
        SwapHelper(
            2.0,
            0.055,
            { 0.5, 1.0, 1.5, 2.0 },
            { 0.5, 0.5, 0.5, 0.5 })
    };

    std::unique_ptr<DiscountCurve> projectionCurve =
        ProjectionCurveBootstrapper::bootstrap(
            *discountCurve,
            projectionDeposits,
            projectionFras,
            projectionSwaps);

    ParallelShiftedCurve discountUp(
        *discountCurve,
        0.0001);

    ParallelShiftedCurve discountDown(
        *discountCurve,
        -0.0001);

    ParallelShiftedCurve projectionUp(
        *projectionCurve,
        0.0001);
    
    ParallelShiftedCurve projectionDown(
        *projectionCurve,
        -0.0001);

    double notional = 1000000.0;
    double fixedRate = 0.05;
    std::vector<double> paymentTimes = { 0.5, 1.0, 1.5, 2.0 };
    std::vector<double> accrualFactors = { 0.5, 0.5, 0.5, 0.5 };

    InterestRateSwap Swap(
        notional,
        fixedRate,
        paymentTimes,
        accrualFactors);

    double basePV =
        SwapPricer::presentValue(
            Swap,
            *discountCurve,
            *projectionCurve);

    double pvUp =
        SwapPricer::presentValue(
            Swap,
            discountUp,
            projectionUp);

    double pvDown =
        SwapPricer::presentValue(
            Swap,
            discountDown,
            projectionDown);

    double dv01 = (pvDown - pvUp) / 2.0;

    std::cout
        << std::setw(3)
        << std::setprecision(8)
        << "Base PV: "
        << basePV
        << "\n"
        << "PV + 1 bp: "
        << pvUp
        << "\n"
        << "PV - 1 bp: "
        << pvDown
        << "\n"
        << "Parallel DV01: "
        << dv01
        << "\n"
        << std::endl;



    std::vector<OISHelper> discountOISsUp = {
        OISHelper(
            0.5,
            0.048 + 0.0001,
            { 0.5 },
            { 0.5 }),

        OISHelper(
            1.0,
            0.048,
            { 0.5, 1.0 },
            { 0.5, 0.5 }),

        OISHelper(
            2.0,
            0.055,
            { 0.5, 1.0, 1.5, 2.0 },
            { 0.5, 0.5, 0.5, 0.5 })
    };

    std::unique_ptr<DiscountCurve> discountCurve05Up =
        CurveBootstrapper::bootstrap(
            discountOISsUp);

    auto projectionCurve05Up =
        ProjectionCurveBootstrapper::bootstrap(
            *discountCurve05Up,
            projectionDeposits,
            projectionFras,
            projectionSwaps);

    double pv05Up =
        SwapPricer::presentValue(
            Swap,
            *discountCurve05Up,
            *projectionCurve05Up);

    std::vector<OISHelper> discountOISsDown = {
        OISHelper(
            0.5,
            0.048 - 0.0001,
            { 0.5 },
            { 0.5 }),

        OISHelper(
            1.0,
            0.048,
            { 0.5, 1.0 },
            { 0.5, 0.5 }),

        OISHelper(
            2.0,
            0.055,
            { 0.5, 1.0, 1.5, 2.0 },
            { 0.5, 0.5, 0.5, 0.5 })
    };

    std::unique_ptr<DiscountCurve> discountCurve05Down =
        CurveBootstrapper::bootstrap(
            discountOISsDown);

    auto projectionCurve05Down =
        ProjectionCurveBootstrapper::bootstrap(
            *discountCurve05Down,
            projectionDeposits,
            projectionFras,
            projectionSwaps);

    double pv05Down =
        SwapPricer::presentValue(
            Swap,
            *discountCurve05Down,
            *projectionCurve05Down);

    double dv01_05 = (pv05Down - pv05Up) / 2.0;

    std::cout
        << std::setw(3)
        << std::setprecision(8)
        << "0.5Y OIS + 1 bp PV: "
        << pv05Up
        << "\n"
        << "0.5Y OIS - 1 bp PV: "
        << pv05Down
        << "\n"
        << "0.5Y 1 bp DV01: "
        << dv01_05
        << "\n"
        << std::endl;

	return 0;
}