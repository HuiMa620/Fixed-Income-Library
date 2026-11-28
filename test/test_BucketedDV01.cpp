#include "fixedincome/risk/BucketedDV01.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/pricing/SwapPricer.h"
#include <vector>
#include <cmath>
#include <iomanip>
#include <iostream>

int main()
{
    using namespace fixedincome;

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
    double fixedRate = 0.05;
    std::vector<double> paymentTimes = { 0.5, 1.0, 1.5, 2.0 };
    std::vector<double> accrualFactors = { 0.5, 0.5, 0.5, 0.5 };

    InterestRateSwap IRS(
        notional,
        fixedRate,
        paymentTimes,
        accrualFactors);
	
    double bumpSize = 0.0001;
    std::vector<double> DV01 = BucketedDV01::discountCurveDV01(
        IRS,
        discountOISs,
        projectionDeposits,
        projectionFras,
        projectionSwaps,
        bumpSize);

    for (std::size_t i = 0; i < DV01.size(); ++i)
    {
        std::cout
            << std::setw(3)
            << std::setprecision(8)
            << "OIS maturity: "
            << discountOISs[i].maturity()
            << " DV01: "
            << DV01[i]
            << std::endl;
    }
	

    auto projectionDV01 =
        BucketedDV01::projectionCurveDV01(
            IRS,
            *discountCurve,
            projectionDeposits,
            projectionFras,
            projectionSwaps);
    
    for (const auto& result : projectionDV01)
    {
        std::cout
            << result.instrumentType
            << " maturity: "
            << result.maturity
            << " DV01: "
            << result.dv01
            << std::endl;
    }

    double A = SwapPricer::annuity(
        IRS, 
        *discountCurve);

    double expectedDV01 =
        -IRS.notional() * A * 0.0001;
    double actualDV01 = projectionDV01.back().dv01;

    if (std::abs(projectionDV01.back().dv01 - expectedDV01) < 1e-3)
    {
        std::cout
            << "Regression test passed."
            << std::endl;
    }
    else
    {
        std::cerr << "Regression test FAILED. \n";
        std::cerr << "Expected DV01: " << expectedDV01 << "\n";
        std::cerr << "Actual DV01: " << actualDV01 << "\n";
        return 1;
    }

	return 0;
}