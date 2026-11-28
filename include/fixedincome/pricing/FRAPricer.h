#pragma once
#include "fixedincome/instruments/FRA.h"
#include "fixedincome/curves/DiscountCurve.h"

namespace fixedincome
{
	class FRAPricer
	{
	public:
		static double forwardRate(
			const FRA& fra,
			const DiscountCurve& curve);

		static double presentValue(
			const FRA& fra,
			const DiscountCurve& curve);
	};
}