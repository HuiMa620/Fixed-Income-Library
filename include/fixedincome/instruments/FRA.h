#pragma once

namespace fixedincome
{
	class FRA
	{
	public:
		FRA(
			double notional,
			double startTime,
			double endTime,
			double fixedRate,
			double accrualFactor);

		double notional() const;
		double startTime() const;
		double endTime() const;
		double fixedRate() const;
		double accrualFactor() const;

	private:
		double notional_;
		double startTime_;
		double endTime_;
		double fixedRate_;
		double accrualFactor_;
	};
}