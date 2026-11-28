#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/instruments/CapletFloorlet.h"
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
#include <cmath>

int main()
{
	using namespace fixedincome;

    // to calculate discount curve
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

    double notional = 1000000.0;
    double startTime = 0.5;
    double endTime = 1.0;
    double strike = 0.05;
    double accrualFactor = 0.5;
    double volatility = 0.25;
    OptionType capletType = OptionType::Caplet;
    OptionType floorletType = OptionType::Floorlet;

    CapletFloorlet caplet(
        notional,
        startTime,
        endTime,
        strike,
        accrualFactor,
        capletType);
    
    CapletFloorlet floorlet(
        notional,
        startTime,
        endTime,
        strike,
        accrualFactor,
        floorletType);

    double capletPrice = CapletFloorletPricer::presentValue(
        caplet,
        *discountCurve,
        *projectionCurve,
        volatility);
    
    double floorletPrice = CapletFloorletPricer::presentValue(
        floorlet,
        *discountCurve,
        *projectionCurve,
        volatility);

    std::cout
        << std::setprecision(8)
        << "Caplet price: "
        << capletPrice
        << "\n"
        << "Floorlet price: "
        << floorletPrice
        << std::endl;

    double F = (projectionCurve->discount(startTime) / projectionCurve->discount(endTime) - 1.0)
        / accrualFactor;
    double D = discountCurve->discount(endTime);

    double expectedDifference =
        notional * accrualFactor * D * (F - strike);

    double parityError =
        capletPrice - floorletPrice - expectedDifference;

    if (std::abs(parityError) < 1e-6)
    {
        std::cout
            << "Caplet-Floorlet Parity test passed.\n"
            << std::endl;
    }
    else
    {
        std::cerr
            << "Caplet-Floorlet Parity test FAILED.\n";
        
        return 1;
    }

    return 0;

}