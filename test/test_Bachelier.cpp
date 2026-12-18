#include "fixedincome/pricing/Bachelier.h"
#include <cmath>
#include <vector>
#include <stdexcept>
#include <iostream>


int main()
{
	using namespace fixedincome;

	double forward = - 0.005;
	double strike = 0.0;
	double volatility = 0.01;
	double expiry = 1.0;
	double discountFactor = 0.98;

	double callPrice = Bachelier::callPrice(
		forward,
		strike,
		volatility,
		expiry,
		discountFactor);

	double putPrice = Bachelier::putPrice(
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