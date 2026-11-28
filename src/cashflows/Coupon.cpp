#include "fixedincome/cashflows/Coupon.h"
#include <stdexcept>
#include <algorithm>

namespace fixedincome
{
	// constructor
	Coupon::Coupon(
		double notional,
		const Date& accrualStartDate,
		const Date& accrualEndDate,
		const Date& paymentDate)
		: notional_(notional),
		   accrualStartDate_(accrualStartDate),
		   accrualEndDate_(accrualEndDate),
		   paymentDate_(paymentDate)
	{

	}

	// Getters
	double Coupon::notional() const
	{
		return notional_;
	}

	const Date& Coupon::accrualStartDate() const
	{
		return accrualStartDate_;
	}

	const Date& Coupon::accrualEndDate() const
	{
		return accrualEndDate_;
	}

	Date Coupon::paymentDate() const
	{
		return paymentDate_;
	}
	
}