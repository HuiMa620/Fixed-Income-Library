#pragma once
#include <memory>
#include <vector>

#include "fixedincome/core/Schedule.h"
#include "fixedincome/core/DayCount.h"
#include "fixedincome/cashflows/CashFlow.h"

namespace fixedincome
{
	class FixedRateBond
	{
	public:
		FixedRateBond(
			double notional,
			double couponRate,
			const Schedule& schedule,
			const DayCount& dayCount);

		double notional() const;
		double couponRate() const;

		const Schedule& schedule() const;

		const std::vector<std::shared_ptr<CashFlow>>&
			cashFlows() const;

	private:
		double notional_;
		double couponRate_;
		Schedule schedule_;
		std::vector<std::shared_ptr<CashFlow>> cashFlows_;
	};
}