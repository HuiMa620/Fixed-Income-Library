#pragma once
#include "fixedincome/curves/DiscountCurve.h"

namespace fixedincome
{
	class ParallelShiftedCurve : public DiscountCurve
	{
	public:
		ParallelShiftedCurve(
			const DiscountCurve& baseCurve,
			double shift);

		double discount(double t) const override;

	private:
		const DiscountCurve& baseCurve_;
		const double shift_;

	};
}