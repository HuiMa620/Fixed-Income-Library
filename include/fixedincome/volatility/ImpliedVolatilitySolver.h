#pragma once

namespace fixedincome
{
	enum class VolatilityModel
	{
		Black76,
		Bachelier
	};

	enum class OptionTypeIV
	{
		Call,
		Put
	};

	class ImpliedVolatilitySolver
	{
	public:
		static double solve(
			double marketPrice,
			double forward,
			double strike,
			double expiry,
			double discountFactor,
			VolatilityModel model,
			OptionTypeIV type);

	private:
		static void validateInputs(
			double marketPrice,
			double forward,
			double strike,
			double expiry,
			double discountFactor,
			VolatilityModel model,
			OptionTypeIV type);
	};
}