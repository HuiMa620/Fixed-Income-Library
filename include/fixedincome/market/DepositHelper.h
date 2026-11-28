#pragma once

namespace fixedincome
{
	class DepositHelper
	{
	public:
		DepositHelper(
			double maturity,
			double rate,
			double accrualFactor);

		double maturity() const;
		double rate() const;
		double accrualFactor() const; // Year fraction

		double impliedDiscountFactor() const;

	private:
		double maturity_;
		double rate_;
		double accrualFactor_;
	};
}