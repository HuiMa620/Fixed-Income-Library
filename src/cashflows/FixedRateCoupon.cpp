#include "fixedincome/cashflows/FixedRateCoupon.h"

namespace fixedincome
{
	// constructor
	FixedRateCoupon::FixedRateCoupon( // FixedRateCoupon class :: FixedRateCoupon function
		double notional, //copy from the header file
		double couponRate,
		const Date& accrualStartDate,
		const Date& accrualEndDate,
		const Date& paymentDate,
		const DayCount& dayCount)
		// initilizer list, pass the internal values to the variables and functions
		: Coupon(
			notional,
			accrualStartDate,
			accrualEndDate,
			paymentDate),
		couponRate_(couponRate), // objecte saves variabes (values pass in)
		accrualFactor_(
			dayCount.yearFraction(
				accrualStartDate,
				accrualEndDate)) // to initialize variables by values in the bracket
	{

	}

	double FixedRateCoupon::couponRate() const // Getter
	{
		return couponRate_;
	}

	double FixedRateCoupon::accrualFactor() const // calculation function
	{
		return accrualFactor_;
		/*
		double alpha =
			dayCount_.yearFraction(
				accrualStartDate(),
				accrualEndDate());

		return alpha;
		*/
	}

	double FixedRateCoupon::amount() const // calculation function
	{
		double couponAmount;
		double N = notional();
		double r = couponRate();
		double alpha = accrualFactor();

		couponAmount = N * r * alpha;

		return couponAmount;
	}
}