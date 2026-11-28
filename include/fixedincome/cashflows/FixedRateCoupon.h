#pragma once
#include "fixedincome/cashflows/Coupon.h"
#include "fixedincome/core/DayCount.h" 

namespace fixedincome
{
	class FixedRateCoupon : public Coupon
	{
	public:
		FixedRateCoupon(
			double notional,
			double couponRate,
			const Date& accrualStartDate,
			const Date& accrualEndDate,
			const Date& paymentDate,
			const DayCount& dayCount);

		double couponRate() const;
		double accrualFactor() const;
		double amount() const override;

	private:
		double couponRate_;
		double accrualFactor_;
	};
}
