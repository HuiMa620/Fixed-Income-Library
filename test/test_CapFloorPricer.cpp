#include "fixedincome/pricing/CapFloorPricer.h"
#include "fixedincome/instruments/CapFloor.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/curves/CurveBootstrapper.h"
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

    std::vector<double> volatilities = { 0.25, 0.25, 0.25, 0.25 };

    double notional = 1000000.0;
    double strike = 0.045;
    double accrualFactor = 0.5;
    OptionType capType = OptionType::Caplet;
    OptionType floorType = OptionType::Floorlet;
    std::vector<CapletFloorlet> capPeriods;
    std::vector<CapletFloorlet> floorPeriods;

    for (std::size_t i = 0; i < volatilities.size(); ++i)
    {
        double startTime = i * 0.5;
        double endTime = startTime + 0.5;
        capPeriods.push_back(
            CapletFloorlet(
                notional,
                startTime,
                endTime,
                strike,
                accrualFactor,
                capType));

        floorPeriods.push_back(
            CapletFloorlet(
                notional,
                startTime,
                endTime,
                strike,
                accrualFactor,
                floorType));
    }

    CapFloor cap(capPeriods);
    CapFloor floor(floorPeriods);

    double capPv = CapFloorPricer::presentValue(
        cap,
        *discountCurve,
        *projectionCurve,
        volatilities);

    double floorPv = CapFloorPricer::presentValue(
        floor,
        *discountCurve,
        *projectionCurve,
        volatilities);

    InterestRateSwap swap(
        notional,
        strike,
        { 0.5, 1.0, 1.5, 2.0 },
        { 0.5, 0.5, 0.5, 0.5 });

    double expectedDifference = SwapPricer::presentValue(
        swap,
        *discountCurve,
        *projectionCurve);

    double parityError = capPv - floorPv - expectedDifference;

    std::cout
        << std::fixed
        << std::setprecision(8)
        << "Cap price: "
        << capPv
        << "\n"
        << "Floor price: "
        << floorPv
        << "\n"
        << "Cap - Floor: "
        << capPv - floorPv
        << "\n"
        << "IRS PV: "
        << expectedDifference
        << "\n"
        << "Parity error: "
        << parityError
        << std::endl;

    if (std::abs(parityError) < 1e-6)
    {
        std::cout
            << "Cap-Floor Parity test passed.\n"
            << std::endl;
    }
    else
    {
        std::cerr
            << "Cap-Floor Parity test FAILED.\n";

        return 1;
    }
    
	return 0;
}