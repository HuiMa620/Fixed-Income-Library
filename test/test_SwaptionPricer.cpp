#include "fixedincome/instruments/EuropeanSwaption.h"
#include "fixedincome/pricing/SwaptionPricer.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/pricing/SwapPricer.h"
#include <cmath>
#include <iomanip>
#include <vector>
#include <memory>
#include <iostream>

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

	double N = 1'000'000.0;
	double K = 0.05;
	double startTime = 0.5;
	std::vector<double> paymentTimes = { 1.0, 1.5, 2.0 };
	std::vector<double> accrualFactors = { 0.5, 0.5, 0.5 };
	InterestRateSwap underlyingSwap(
		N,
		K,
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

	double volatility = 0.25;

	double payerPrice = SwaptionPricer::presentValue(
		payer,
		*discountCurve,
		*projectionCurve,
		volatility);
	
	double receiverPrice = SwaptionPricer::presentValue(
		receiver,
		*discountCurve,
		*projectionCurve,
		volatility);

	std::cout
		<< std::fixed
		<< std::setprecision(8)
		<< "Payer Swaption price: "
		<< payerPrice
		<< "\n"
		<< "Receiver Swaption price: "
		<< receiverPrice
		<< "\n"
		<< std::endl;

	double swapPV = SwapPricer::presentValue(
		underlyingSwap,
		*discountCurve,
		*projectionCurve);

	double parityError = std::abs(payerPrice - receiverPrice - swapPV);

	if (parityError < 1e-6)
	{
		std::cout
			<< "Payer/Receiver Swaption Parity test passed.\n";
	}
	else
	{
		std::cerr
			<< "Payer/Receiver Swaption  Parity test FAILED.\n";

		return 1;
	}

	std::cout
		<< "Forward swap rate: "
		<< SwapPricer::parRate(
			underlyingSwap,
			*discountCurve,
			*projectionCurve)
		<< "\n"
		<< "Underlying swap PV: "
		<< swapPV
		<< "\n"
		<< "Parity error: "
		<< parityError
		<< std::endl;

}