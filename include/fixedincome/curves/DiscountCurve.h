#pragma once

namespace fixedincome
{
	class DiscountCurve
	{
	public:
		virtual ~DiscountCurve() = default;

		virtual double discount(double t) const = 0;

		double zeroRate(double t) const;

		double forwardRate(
			double t1,
			double t2) const;
	};
}