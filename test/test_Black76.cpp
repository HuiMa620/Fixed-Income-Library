#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/pricing/Black76.h"
#include <iostream>
#include <iomanip>
#include <cmath>

int main()
{
	using namespace fixedincome;

	double forward = 0.053;
	double strike = 0.05;
	double volatility = 0.25;
	double expiry = 0.5;
	double discountFactor = 0.98;

	double callPrice = Black76::callPrice(
		forward,
		strike,
		volatility,
		expiry,
		discountFactor);

	double putPrice = Black76::putPrice(
		forward,
		strike,
		volatility,
		expiry,
		discountFactor);

	std::cout
		<< "Call option price: "
		<< callPrice
		<< "\n"
		<< "Put option price: "
		<< putPrice
		<< std::endl;

	double parityError =
		callPrice - putPrice - discountFactor * (forward - strike);

	if (std::abs(parityError) < 1e-10)
	{
		std::cout << "Put-Call Parity test passed.\n";
	}
	else
	{
		std::cerr << "Put-Call Parity test FAILED.\n";
		
		return 1;
	}

	return 0;
}
