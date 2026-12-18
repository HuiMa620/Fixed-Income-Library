#pragma once
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/instruments/ZeroCouponBondOption.h"
#include "fixedincome/models/HullWhiteModel.h"


namespace fixedincome
{
	class HullWhiteBondOptionPricer
	{
	public:
		static double presentValue(
			const ZeroCouponBondOption& option,
			const HullWhiteModel& model,
			const DiscountCurve& discountCurve);
	};
}