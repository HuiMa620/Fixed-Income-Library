#include "fixedincome/instruments/FixedRateBond.h"
#include "fixedincome/cashflows/FixedRateCoupon.h"
#include "fixedincome/cashflows/Redemption.h"
#include "fixedincome/core/Date.h"

namespace fixedincome
{
	FixedRateBond::FixedRateBond(
		double notional,
		double couponRate,
		const Schedule& schedule,
		const DayCount& dayCount
	)
		: notional_(notional),
		  couponRate_(couponRate),
		  schedule_(schedule)
		  //cashFlows_(cashFlows)
	{
		// read the unadjustedDates and adjustedDates in Schedule.cpp
		const std::vector<Date>& unadjustedDates = schedule_.unadjustedDates();
		const std::vector<Date>& adjustedDates = schedule_.adjustedDates();

		for (std::size_t i = 0; i + 1 < unadjustedDates.size(); ++i)
		{
			const Date& accrualStartDate = unadjustedDates[i];
			const Date& accrualEndDate = unadjustedDates[i + 1];
			const Date& paymentDate = adjustedDates[i + 1];

			std::shared_ptr<FixedRateCoupon> coupon = std::make_shared<FixedRateCoupon>(
				notional_,
				couponRate_,
				accrualStartDate,
				accrualEndDate,
				paymentDate,
				dayCount);
			
			cashFlows_.push_back(coupon);
		}

		std::shared_ptr<Redemption> redemption = std::make_shared<Redemption>(
			adjustedDates.back(),
			notional);

		//const Redemption redemption(adjustedDates.back(), notional_);
		cashFlows_.push_back(redemption);
	}

	double FixedRateBond::notional() const
	{
		return notional_;
	}

	double FixedRateBond::couponRate() const
	{
		return couponRate_;
	}

	const Schedule& FixedRateBond::schedule() const
	{
		return schedule_;
	}

	const std::vector<std::shared_ptr<CashFlow>>& FixedRateBond::cashFlows() const
	{
		return cashFlows_;
	}

}