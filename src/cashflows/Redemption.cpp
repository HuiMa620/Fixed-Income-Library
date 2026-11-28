#include "fixedincome/cashflows/Redemption.h"

namespace fixedincome
{
	Redemption::Redemption(
		const Date& paymentDate,
		double amount)
		: paymentDate_(paymentDate),
		  amount_(amount)
	{

	}

	Date Redemption::paymentDate() const
	{
		return paymentDate_;
	}

	double Redemption::amount() const
	{
		return amount_;
	}
}