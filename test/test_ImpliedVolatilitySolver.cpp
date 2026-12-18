#include "fixedincome/volatility/ImpliedVolatilitySolver.h"
#include "fixedincome/pricing/Bachelier.h"
#include "fixedincome/pricing/Black76.h"
#include <cmath>
#include <iostream>

int main()
{
	using namespace fixedincome;

	double forward = 0.053;
	double strike = 0.05;
	double volatilityBachelier = 0.01;
	double volatilityBlack = 0.25;
	double expiry = 1.0;
	double discountFactor = 0.98;

	double BlackCallImpliedVol = ImpliedVolatilitySolver::solve(
		Black76::callPrice(
			forward,
			strike,
			volatilityBlack,
			expiry,
			discountFactor),
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Black76,
		OptionTypeIV::Call);

	double BlackPutImpliedVol = ImpliedVolatilitySolver::solve(
		Black76::putPrice(
			forward,
			strike,
			volatilityBlack,
			expiry,
			discountFactor),
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Black76,
		OptionTypeIV::Put);

	std::cout
		<< "Original Black Volatility: "
		<< volatilityBlack
		<< "\nRecovered Black Call Volatility: "
		<< BlackCallImpliedVol
		<< "\nRecovered Black Put Volatility: "
		<< BlackPutImpliedVol
		<< std::endl;

	if (std::abs(BlackCallImpliedVol - volatilityBlack) < 1e-8 
		&& std::abs(BlackPutImpliedVol - volatilityBlack) < 1e-8)
	{
		std::cout
			<< "Black76 IV round-trip test passed.\n";
	}
	else
	{
		std::cerr
			<< "Black76 IV round-trip test FAILED.\n";
		return 1;
	}

	double BachelierCallImpliedVol = ImpliedVolatilitySolver::solve(
		Bachelier::callPrice(
			forward,
			strike,
			volatilityBachelier,
			expiry,
			discountFactor),
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Bachelier,
		OptionTypeIV::Call);

	double BachelierPutImpliedVol = ImpliedVolatilitySolver::solve(
		Bachelier::putPrice(
			forward,
			strike,
			volatilityBachelier,
			expiry,
			discountFactor),
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Bachelier,
		OptionTypeIV::Put);

	std::cout
		<< "Original Bachelier Volatility: "
		<< volatilityBachelier
		<< "\nRecovered Bachelier Call Volatility: "
		<< BachelierCallImpliedVol
		<< "\nRecovered Bachelier Put Volatility: "
		<< BachelierPutImpliedVol
		<< std::endl;

	if (std::abs(BachelierCallImpliedVol - volatilityBachelier) < 1e-8
		&& std::abs(BachelierPutImpliedVol - volatilityBachelier) < 1e-8)
	{
		std::cout
			<< "Bachelier IV round-trip test passed.\n";
	}
	else
	{
		std::cerr
			<< "Bachelier IV round-trip test FAILED.\n";
		return 1;
	}

	double marketPrice = Black76::callPrice(
		forward,
		strike,
		0.0,
		expiry,
		discountFactor);

	double zeroVolatility = ImpliedVolatilitySolver::solve(
		marketPrice,
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Black76,
		OptionTypeIV::Call);

	std::cout
		<< "Zero volatility price implied vol: "
		<< zeroVolatility
		<< std::endl;

	/*
	double invalidPrice = ImpliedVolatilitySolver::solve(
		marketPrice + 1,
		forward,
		strike,
		expiry,
		discountFactor,
		VolatilityModel::Black76,
		OptionTypeIV::Call);
		*/

	return 0;

}