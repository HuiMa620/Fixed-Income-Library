#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/pricing/CapFloorPricer.h"
#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/volatility/VolatilitySurface.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/instruments/CapFloor.h"
#include "fixedincome/instruments/EuropeanSwaption.h"
#include "fixedincome/pricing/SwaptionPricer.h"
#include <iostream>
#include <vector>
#include <stdexcept>

int main()
{
	using namespace fixedincome;

    // Maturities in years
    std::vector<double> times = {
        0.0, 0.25, 0.5, 1.0,
        2.0, 3.0, 5.0, 7.0,
        10.0, 15.0, 20.0, 30.0
    };

    // Continuously compounded zero rates
    std::vector<double> projectionRates = {
        0.0450, 0.0448, 0.0445, 0.0440,
        0.0430, 0.0425, 0.0420, 0.0415,
        0.0410, 0.0405, 0.0400, 0.0395
    };

    std::vector<double> discountRates = {
        0.0400, 0.0398, 0.0395, 0.0390,
        0.0380, 0.0375, 0.0370, 0.0365,
        0.0360, 0.0355, 0.0350, 0.0345
    };

    auto projectionCurve =
        std::make_shared<ZeroCurve>(times, projectionRates);

    auto discountCurve =
        std::make_shared<ZeroCurve>(times, discountRates);

    std::vector<double> expiries = {
        0.5, 1.0, 2.0, 3.0, 5.0
    };

    std::vector<double> strikes = {
        0.02, 0.03, 0.04, 0.05, 0.06
    };

    std::vector<std::vector<double>> vols = {
    { 0.30, 0.27, 0.25, 0.26, 0.29 },
    { 0.28, 0.25, 0.23, 0.24, 0.27 },
    { 0.26, 0.23, 0.21, 0.22, 0.25 },
    { 0.25, 0.22, 0.20, 0.21, 0.24 },
    { 0.24, 0.21, 0.19, 0.20, 0.23 }
    };

    VolatilitySurface linearSurface(
        expiries,
        strikes,
        vols,
        VolatilityInterpolation::LinearVolatility);

    double notional = 1000000.0;
    double startTime = 0.5;
    double endTime = 1.0;
    double strike = 0.05;
    double accrualFactor = 0.5;

    CapletFloorlet caplet(
        notional,
        startTime,
        endTime,
        strike,
        accrualFactor,
        OptionType::Caplet);

    double sigma = linearSurface.volatility(
        caplet.startTime(),
        caplet.strike());

    double pv1 = CapletFloorletPricer::presentValue(
        caplet,
        *discountCurve,
        *projectionCurve,
        sigma);

    double pv2 = CapletFloorletPricer::presentValue(
        caplet,
        *discountCurve,
        *projectionCurve,
        linearSurface);

    if (!std::isfinite(pv1) || !std::isfinite(pv2) || std::abs(pv1 - pv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for caplet failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for caplet passed."
            << std::endl;
    }

    VolatilitySurface linearTotalVarianceSurface(
        expiries,
        strikes,
        vols,
        VolatilityInterpolation::LinearTotalVariance);

    CapletFloorlet floorlet(
        notional,
        startTime + 0.05,
        endTime,
        strike + 0.005,
        accrualFactor,
        OptionType::Floorlet);

    double sigmaVariance = linearTotalVarianceSurface.volatility(
        floorlet.startTime(),
        floorlet.strike());

    double floorletPv1 = CapletFloorletPricer::presentValue(
        floorlet,
        *discountCurve,
        *projectionCurve,
        sigmaVariance);

    double floorletPv2 = CapletFloorletPricer::presentValue(
        floorlet,
        *discountCurve,
        *projectionCurve,
        linearTotalVarianceSurface);

    if (!std::isfinite(floorletPv1) || !std::isfinite(floorletPv2) 
        || std::abs(floorletPv1 - floorletPv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for floorlet failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for floorlet passed."
            << std::endl;
    }


    // Cap/Floor
    std::vector<double> capVolatilities = { 0.0, 0.0, 0.0, 0.0 };
    std::vector<double> floorVolatilities = { 0.0, 0.0, 0.0, 0.0 };
    OptionType capType = OptionType::Caplet;
    OptionType floorType = OptionType::Floorlet;
    std::vector<CapletFloorlet> capPeriods;
    std::vector<CapletFloorlet> floorPeriods;

    for (std::size_t i = 0; i < capVolatilities.size(); ++i)
    {
        double startTime = 0.5 + i * 0.5;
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
    
    for (std::size_t i = 0; i < capPeriods.size(); ++i)
    {
        auto& capPeriod = capPeriods[i];
        capVolatilities[i] = linearSurface.volatility(
            capPeriod.startTime(),
            capPeriod.strike());
    }
    
    double capPv1 = CapFloorPricer::presentValue(
        cap,
        *discountCurve,
        *projectionCurve,
        capVolatilities);

    double capPv2 = CapFloorPricer::presentValue(
        cap,
        *discountCurve,
        *projectionCurve,
        linearSurface);
    
    for (std::size_t i = 0; i < floorPeriods.size(); ++i)
    {
        auto& floorPeriod = floorPeriods[i];
        floorVolatilities[i] = linearSurface.volatility(
            floorPeriod.startTime(),
            floorPeriod.strike());
    }
    
    double floorPv1 = CapFloorPricer::presentValue(
        floor,
        *discountCurve,
        *projectionCurve,
        floorVolatilities);

    double floorPv2 = CapFloorPricer::presentValue(
        floor,
        *discountCurve,
        *projectionCurve,
        linearSurface);

    if (!std::isfinite(capPv1) || !std::isfinite(capPv2) || std::abs(capPv1 - capPv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for cap failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for cap passed."
            << std::endl;
    }

    if (!std::isfinite(floorPv1) || !std::isfinite(floorPv2) 
        || std::abs(floorPv1 - floorPv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for floor failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for floor passed."
            << std::endl;
    }

    // swaption pricer
    std::vector<double> paymentTimes = { 1.0, 1.5, 2.0 };
    std::vector<double> accrualFactors = { 0.5, 0.5, 0.5 };
    InterestRateSwap underlyingSwap(
        notional,
        strike,
        startTime,
        paymentTimes,
        accrualFactors);

    double expiry = 0.5;
    EuropeanSwaption payer(
        underlyingSwap,
        expiry,
        SwaptionType::Payer);

    EuropeanSwaption receiver(
        underlyingSwap,
        expiry,
        SwaptionType::Receiver);

    auto& payerSwap = payer.underlyingSwap();
    double sigmaPayer = linearSurface.volatility(
        payer.expiry(),
        payerSwap.fixedRate());
    
    auto& receiverSwap = receiver.underlyingSwap();
    double sigmaReceiver = linearSurface.volatility(
        receiver.expiry(),
        receiverSwap.fixedRate());

    double payerPv1 = SwaptionPricer::presentValue(
        payer,
        *discountCurve,
        *projectionCurve,
        sigmaPayer);

    double payerPv2 = SwaptionPricer::presentValue(
        payer,
        *discountCurve,
        *projectionCurve,
        linearSurface);

    double receiverPv1 = SwaptionPricer::presentValue(
        receiver,
        *discountCurve,
        *projectionCurve,
        sigmaReceiver);

    double receiverPv2 = SwaptionPricer::presentValue(
        receiver,
        *discountCurve,
        *projectionCurve,
        linearSurface);

    if (!std::isfinite(payerPv1) || !std::isfinite(payerPv2) 
        || std::abs(payerPv1 - payerPv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for payer swaption failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for payer swaption passed."
            << std::endl;
    }

    if (!std::isfinite(receiverPv1) || !std::isfinite(receiverPv2)
        || std::abs(receiverPv1 - receiverPv2) > 1e-8)
    {
        throw std::runtime_error(
            "Surface pricing test for receiver swaption failed.");
    }
    else
    {
        std::cout
            << "Surface pricing test for receiver swaption passed."
            << std::endl;
    }

    return 0;
}