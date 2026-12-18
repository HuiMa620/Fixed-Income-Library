#include "fixedincome/volatility/VolatilitySurface.h"
#include <iostream>
#include <vector>
#include <cmath>

int main()
{
	using namespace fixedincome;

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

    double result = linearSurface.volatility(1.5, 0.045);
    double node1 = linearSurface.volatility(1.0, 0.04);
    double node2 = linearSurface.volatility(2.0, 0.05);

    std::cout
        << "Interpolated vol: "
        << result
        << "\n"
        << "Node 1: "
        << node1
        << "\n"
        << "Node 2: "
        << node2
        << std::endl;

    if (!std::isfinite(result) || !std::isfinite(node1) || !std::isfinite(node2) 
        || std::abs(result - 0.225) > 1e-10 || std::abs(node1 - 0.23) > 1e-10
        || std::abs(node2 - 0.22) > 1e-10)
    {
        std::cerr << "Volatility Surface test FAILED.\n";
        return 1;
    }
    std::cout
        << "Volatility Surface test passed."
        << std::endl;

    VolatilitySurface varianceSurface(
        expiries,
        strikes,
        vols,
        VolatilityInterpolation::LinearTotalVariance);

    double vResult = varianceSurface.volatility(1.5, 0.045);
    double vNode1 = varianceSurface.volatility(1.0, 0.04);
    double vNode2 = varianceSurface.volatility(2.0, 0.05);

    std::cout
        << "Interpolated vol: "
        << vResult
        << "\n"
        << "Node 1: "
        << vNode1
        << "\n"
        << "Node 2: "
        << vNode2
        << std::endl;

    if (!std::isfinite(vResult) || !std::isfinite(vNode1) || !std::isfinite(vNode2)
        || std::abs(vResult - std::sqrt(0.073875 / 1.5)) > 1e-10 || std::abs(vNode1 - 0.23) > 1e-10
        || std::abs(vNode2 - 0.22) > 1e-10)
    {
        std::cerr << "Volatility Surface test FAILED.\n";
        return 1;
    }
    std::cout
        << "Volatility Surface test passed."
        << std::endl;

	return 0;
}