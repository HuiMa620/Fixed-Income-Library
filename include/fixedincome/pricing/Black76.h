#pragma once

namespace fixedincome
{
	class Black76
	{
	public:
		static double callPrice(
			double forward,
			double strike,
			double volatility,
			double expiry,
			double discountFactor);

		static double putPrice(
			double forward,
			double strike,
			double volatility,
			double expiry,
			double discountFactor);

	private:
		static double normalCDF(double x);

		static double d1(
			double forward,
			double strike,
			double volatility,
			double expiry);

		static double d2(
			double d1,
			double volatility,
			double expiry);

		static void validateInputs(
			double forward,
			double strike,
			double volatility,
			double expiry,
			double discountFactor);
	};
}