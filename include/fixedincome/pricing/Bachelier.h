#pragma once

namespace fixedincome
{
	class Bachelier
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
		static double normalPDF(double x);

		static void validateInputs(
			double forward,
			double strike,
			double volatility,
			double expiry,
			double discountFactor);
	};
}