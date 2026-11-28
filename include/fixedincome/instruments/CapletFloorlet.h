#pragma once

namespace fixedincome
{
	enum class OptionType
	{
		Caplet,
		Floorlet
	};

	class CapletFloorlet
	{
	public:
		CapletFloorlet(
			double notional,
			double startTime,
			double endTime,
			double strike,
			double accrualFactor,
			OptionType type);

		double notional() const;
		double startTime() const;
		double endTime() const;
		double strike() const;
		double accrualFactor() const;
		OptionType type() const;

	private:
		double notional_;
		double startTime_;
		double endTime_;
		double strike_;
		double accrualFactor_;
		OptionType type_;
	};
}