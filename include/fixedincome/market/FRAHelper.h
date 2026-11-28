#pragma once

namespace fixedincome
{
	class FRAHelper
	{
	public:
		FRAHelper(
			double startTime,
			double endTime,
			double rate,
			double accrualFactor);

		double startTime() const;
		double endTime() const;
		double rate() const;
		double accrualFactor() const;

		double impliedDiscountFactor(
			double startDiscountFactor) const;

	private:
		double startTime_;
		double endTime_;
		double rate_;
		double accrualFactor_;
	};
}