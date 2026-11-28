#include "fixedincome/market/SwapHelper.h"
#include <iostream>
#include <vector>


int main()
{
	using namespace fixedincome;

	std::vector<double> accrualFactors = {
		1.0,
		1.0 
	};

	SwapHelper swap{
		2.0,
		0.05,
		{1.0, 2.0},
		accrualFactors
	};

	std::vector<double> previousDiscountFactors = {
		0.95
	};

	double D2 = swap.impliedDiscountFactor(previousDiscountFactors);

	std::cout
		<< "Maturity: "
		<< swap.maturity()
		<< "      "
		<< "Swap rate: "
		<< swap.swapRate()
		<< "      "
		<< "Implied discount factor D(2): "
		<< D2
		<< std::endl;

	return 0;
}