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

	std::vector<double> maturities = {
		0.0,
		0.5,
		1.0,
		1.5,
		2.0
	};

	double PVfixed = 0.0;
	double PVfloat = 0.0;
	for (const double maturity : maturities)
	{
		double discountfactor = curve->discount(maturity);
		std::cout
			<< std::fixed
			<< std::setw(8)
			<< std::setprecision(6)
			<< "Maturity = " << maturity
			<< "      "
			<< "Discount factor: "
			<< discountfactor
			<< std::endl;

		if (maturity > 0.0)
		{
			PVfixed += 0.05 * 0.5 * discountfactor;
		}

		if (maturity == maturities.back())
		{
			PVfloat = 1 - discountfactor;
		}
	}

	std::cout
		<< std::setw(8)
		<< std::setprecision(12)
		<< "Fixed leg: "
		<< PVfixed
		<< "      "
		<< "Floating leg: "
		<< PVfloat
		<< "      "
		<< "Difference: "
		<< PVfixed - PVfloat
		<< std::endl;

	return 0;
}