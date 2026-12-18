#pragma once
#include "fixedincome/instruments/InterestRateSwap.h"

namespace fixedincome
{
	enum class SwaptionType
	{
		Payer,
		Receiver
	};

	class EuropeanSwaption
	{
	public:
		EuropeanSwaption(
			const InterestRateSwap& underlyingSwap,
			double expiry,
			SwaptionType type);

		const InterestRateSwap& underlyingSwap() const;
		double expiry() const;
		SwaptionType type() const;

	private:
		InterestRateSwap underlyingSwap_;
		double expiry_;
		SwaptionType type_;
	};
}