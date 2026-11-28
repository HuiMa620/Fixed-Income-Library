#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include <iostream>
#include <vector>
#include <iomanip>



int main()
{
	using namespace fixedincome;

    // to calculate discount curve
    /*
    std::vector<DepositHelper> discountDeposits = {
    DepositHelper(0.5, 0.048, 0.5)
    };

    std::vector<FRAHelper> discountFras = {
        FRAHelper(0.5, 1.0, 0.046, 0.5)
    };

    std::vector<SwapHelper> discountSwaps = {
        SwapHelper(
            2.0,
            0.05,
            { 0.5, 1.0, 1.5, 2.0 },
            { 0.5, 0.5, 0.5, 0.5 })
    };
    */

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

    std::vector<double> testTimes = {
    0.0, 0.5, 1.0, 1.5, 2.0
    };

    for (double t : testTimes)
    {
        std::cout
            << std::setw(3)
            << std::setprecision(8)
            << "t = "
            << t
            << ", Dd(t) = "
            << discountCurve->discount(t)
            << ", Dp(t) = "
            << projectionCurve->discount(t)
            << std::endl;
    }

    InterestRateSwap calibrationSwap(
        1000000.0,
        0.055,
        { 0.5, 1.0, 1.5, 2.0 },
        { 0.5, 0.5, 0.5, 0.5 });

    double pv =
        SwapPricer::presentValue(
            calibrationSwap,
            *discountCurve,
            *projectionCurve);

    double parRate =
        SwapPricer::parRate(
            calibrationSwap,
            *discountCurve,
            *projectionCurve);

    std::cout
        << "\n"
        << std::endl;

    std::cout
        << "Swap present value: "
        << pv
        << "\n"
        << "Swap market quote: "
        << calibrationSwap.fixedRate()
        << "\n"
        << "Swap repirce: "
        << parRate
        << "\n"
        << std::endl;

    double Dp05 = projectionCurve->discount(0.5);

    double Dp10 = projectionCurve->discount(1.0);

    double impliedFRA = (Dp05 / Dp10 - 1.0) / 0.5;
    std::cout
        << "Implied FRA: "
        << impliedFRA
        << "\n"
        << "Projection factor Dp(0.5): "
        << Dp05
        << "\n"
        << "Projection factor Dp(1.0): "
        << Dp10
        << "\n"
        << std::endl;

    return 0;
}