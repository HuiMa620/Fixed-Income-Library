#pragma once

#include "fixedincome/cashflows/CashFlow.h"

namespace fixedincome
{
	class Coupon : public CashFlow
	{
	public:
		Coupon(
			double notional,
			const Date& accrualStartDate,
			const Date& accrualEndDate,
			const Date& paymentDate);

		double notional() const;

		const Date& accrualStartDate() const;
		const Date& accrualEndDate() const;

		Date paymentDate() const override;

	protected:
		double notional_;
		Date accrualStartDate_;
		Date accrualEndDate_;
		Date paymentDate_;
	};
}