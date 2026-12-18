#pragma once

namespace fixedincome
{
	enum class BondOptionType
	{
		Call,
		Put
	};

	class ZeroCouponBondOption
	{
	public:
		ZeroCouponBondOption(
			double notional,
			double optionExpiry,
			double bondMaturity,
			double strike,
			BondOptionType type);

		double notional() const;
		double optionExpiry() const;
		double bondMaturity() const;
		double strike() const;
		BondOptionType type() const;

	private:
		double notional_;
		double optionExpiry_;
		double bondMaturity_;
		double strike_;
		BondOptionType type_;
	};
}