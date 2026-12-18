#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/pricing/HullWhiteBondOptionPricer.h"
#include "fixedincome/instruments/ZeroCouponBondOption.h"
#include <cmath>
#include <vector>
#include <iostream>
#include <iomanip>
#include <algorithm>

int main()
{
	using namespace fixedincome;

	std::vector<double> times = {
		0.0, 0.25, 0.5, 1.0,
		2.0, 3.0, 5.0, 7.0,
		10.0, 15.0, 20.0, 30.0
	};

	std::vector<double> discountRates = {
		0.0400, 0.0398, 0.0395, 0.0390,
		0.0380, 0.0375, 0.0370, 0.0365,
		0.0360, 0.0355, 0.0350, 0.0345
	};

	auto discountCurve = std::make_shared<ZeroCurve>(times, discountRates);

	double a = 0.1;
	double sigma = 0.01;

	HullWhiteModel model(
		a,
		sigma,
		*discountCurve);

	double notional = 1000;
	double optionExpiry = 2.0;
	double bondMaturity = 5.0;
	double strike = 0.9;

	ZeroCouponBondOption call(
		notional,
		optionExpiry,
		bondMaturity,
		strike,
		BondOptionType::Call);

	double callPrice = HullWhiteBondOptionPricer::presentValue(
		call,
		model,
		*discountCurve);

	ZeroCouponBondOption put(
		notional,
		optionExpiry,
		bondMaturity,
		strike,
		BondOptionType::Put);

	double putPrice = HullWhiteBondOptionPricer::presentValue(
		put,
		model,
		*discountCurve);

	if (callPrice < 0.0 || !std::isfinite(callPrice))
	{
		throw std::invalid_argument(
			"Call price must be nonnegative and finite.");
	}

	if (putPrice < 0.0 || !std::isfinite(putPrice))
	{
		throw std::invalid_argument(
			"Put price must be nonnegative and finite.");
	}

	double LHS = callPrice - putPrice;
	double RHS = call.notional() * (discountCurve->discount(call.bondMaturity()) - call.strike() * discountCurve->discount(call.optionExpiry()));
	
	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "LHS: " << LHS << "\n"
		<< "RHS: " << RHS << "\n"
		<< std::endl;

	
	if (std::abs(LHS - RHS) > 1e-8)
	{
		throw std::invalid_argument(
			"Put-Call Parity test FAILED.\n");
	}
	

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Call option price: " << callPrice << "\n"
		<< "Call option notional: " << call.notional() << "\n"
		<< "Call option expiry: " << call.optionExpiry() << "\n"
		<< "Bond maturity: " << call.bondMaturity() << "\n"
		<< std::endl;

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Put option price: " << putPrice << "\n"
		<< "Put option notional: " << put.notional() << "\n"
		<< "Put option expiry: " << put.optionExpiry() << "\n"
		<< "Bond maturity: " << put.bondMaturity() << "\n"
		<< std::endl;


	HullWhiteModel modelSigma0(
		a,
		0.0,
		*discountCurve);

	double callPriceSigma0 = HullWhiteBondOptionPricer::presentValue(
		call,
		modelSigma0,
		*discountCurve);

	double callPayoff = call.notional() * 
		std::max(discountCurve->discount(call.bondMaturity()) - discountCurve->discount(call.optionExpiry()) * call.strike(), 0.0);

	double putPriceSigma0 = HullWhiteBondOptionPricer::presentValue(
		put,
		modelSigma0,
		*discountCurve);

	double putPayoff = put.notional() *
		std::max(put.strike() * discountCurve->discount(put.optionExpiry()) - discountCurve->discount(put.bondMaturity()), 0.0);

	if (!std::isfinite(callPriceSigma0)
		|| std::abs(callPriceSigma0 - callPayoff) > 1e-10
		|| !std::isfinite(putPriceSigma0)
		|| std::abs(putPriceSigma0 - putPayoff) > 1e-10)
	{
		throw std::runtime_error(
			"Hull-White sigma = 0 test FAILED.\n");
	}

	std::cout
		<< "Hull-White sigma = 0 test passed.\n"
		<< "\n"
		<< std::endl;


	ZeroCouponBondOption callS0(
		notional,
		0.0,
		bondMaturity,
		strike,
		BondOptionType::Call);

	double callPriceS0 = HullWhiteBondOptionPricer::presentValue(
		callS0,
		model,
		*discountCurve);

	ZeroCouponBondOption putS0(
		notional,
		0.0,
		bondMaturity,
		strike,
		BondOptionType::Put);

	double putPriceS0 = HullWhiteBondOptionPricer::presentValue(
		putS0,
		model,
		*discountCurve);

	double P0T = discountCurve->discount(bondMaturity);
	double expectedCallS0 = call.notional() * std::max(P0T - strike, 0.0);
	double expectedPutS0 = put.notional() * std::max(strike - P0T, 0.0);

	if (!std::isfinite(callPriceS0)
		|| !std::isfinite(putPriceS0)
		|| std::abs(callPriceS0 - expectedCallS0) > 1e-10
		|| std::abs(putPriceS0 - expectedPutS0) > 1e-10)
	{
		throw std::runtime_error(
			"Hull-White S = 0 test FAILED.\n");
	}

	std::cout
		<< "Hull-White S = 0 test passed.\n"
		<< "\n"
		<< std::endl;

	ZeroCouponBondOption callST(
		notional, 
		5.0, 
		5.0, 
		strike, 
		BondOptionType::Call);

	ZeroCouponBondOption putST(
		notional, 
		5.0, 
		5.0, 
		strike, 
		BondOptionType::Put);

	double callPriceST = HullWhiteBondOptionPricer::presentValue(
		callST,
		model,
		*discountCurve);
			
	double putPriceST = HullWhiteBondOptionPricer::presentValue(
		putST, 
		model, 
		*discountCurve);
		

	// Independent analytical benchmark
	double P0S = discountCurve->discount(5.0);

	double expectedCallST = notional * P0S * std::max(1.0 - strike, 0.0);

	double expectedPutST = notional * P0S * std::max(strike - 1.0, 0.0);

	if (!std::isfinite(callPriceST) 
		||!std::isfinite(putPriceST) 
		||std::abs(callPriceST - expectedCallST) > 1e-8 
		||std::abs(putPriceST - expectedPutST) > 1e-8)
	{
		throw std::runtime_error(
			"Hull-White S = T test FAILED.");
	}

	std::cout << "Hull-White S = T test passed.\n";

	return 0;
}