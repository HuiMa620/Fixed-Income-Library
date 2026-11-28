#pragma once
#include "fixedincome/cashflows/CashFlow.h"

namespace fixedincome
{
	class Redemption : public CashFlow
	{
	public:
		Redemption(
			const Date& paymentDate,
			double amount);

		Date paymentDate() const override;
		double amount() const override;

	private:
		Date paymentDate_;
		double amount_;
	};
}