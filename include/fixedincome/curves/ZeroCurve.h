#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/numerical/LinearInterpolator.h"
#include <vector>

namespace fixedincome
{
	class ZeroCurve : public DiscountCurve
	{
	public:
		ZeroCurve(
			const std::vector<double>& times,
			const std::vector<double>& zeroRates);

		double zeroRate(double t) const;

		double discount(double t) const override;

	private:
		LinearInterpolator interpolator_;
	};
}