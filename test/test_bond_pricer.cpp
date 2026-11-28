#include "fixedincome/pricing/BondPricer.h"
#include "fixedincome/core/Date.h"
#include "fixedincome/core/DayCount.h"
#include "fixedincome/core/Schedule.h"
#include "fixedincome/core/Frequency.h"
#include "fixedincome/core/Thirty360.h"
#include "fixedincome/core/WeekendOnlyCalendar.h"
#include "fixedincome/instruments/FixedRateBond.h"
#include <iostream>

int main()
{
	using namespace fixedincome;

	Date effectiveDate(2026, 1, 15);
	Date maturityDate(2028, 1, 15);
	Date settlementDate(2026, 1, 15);

	WeekendOnlyCalendar calendar;
	Thirty360 dayCount;

	double notional = 1000.0;
	double couponRate = 0.05;
	double yield = 0.04;
	int compoundingFrequency = 2;

	Schedule schedule(
		effectiveDate,
		maturityDate,
		Frequency::SemiAnnual,
		calendar,
		BusinessDayConvention::Unadjusted,
		false,
		DateGenerationRule::Forward);

	FixedRateBond bond(
		notional,
		couponRate,
		schedule,
		dayCount);

	const std::vector<std::shared_ptr<CashFlow>>& cashFlows = bond.cashFlows();

	std::cout
		<< "Notional: "
		<< bond.notional()
		<< std::endl;

	std::cout
		<< "Coupon rate: "
		<< bond.couponRate()
		<< std::endl;

	std::cout
		<< "Yield: "
		<< yield
		<< std::endl;

	for (const auto& cashFlow : cashFlows)
	{
		std::cout
			<< cashFlow->paymentDate().toString()
			<< "      "
			<< cashFlow->amount()
			<< std::endl;
	}

	double dirtyPrice = BondPricer::dirtyPriceFromYield(
		bond,
		settlementDate,
		yield,
		compoundingFrequency,
		dayCount);

	std::cout
		<< "Dirty price: "
		<< dirtyPrice
		<< std::endl;

	double parPrice =
		BondPricer::dirtyPriceFromYield(
			bond,
			settlementDate,
			0.05,
			2,
			dayCount);

	std::cout
		<< "Par price: "
		<< parPrice
		<< std::endl;

	double discountPrice =
		BondPricer::dirtyPriceFromYield(
			bond,
			settlementDate,
			0.06,
			2,
			dayCount);

	std::cout
		<< "Discount price: "
		<< discountPrice
		<< std::endl;
	
	Date settlementDate1(2026, 1, 15);
	Date settlementDate2(2026, 4, 15);
	Date settlementDate3(2026, 7, 15);
	Date settlementDate4(2027, 10, 15);

	double accruedInterest1 = BondPricer::accruedInterest(bond, settlementDate1, dayCount);
	std::cout
		<< "Accrued interest 1: "
		<< accruedInterest1
		<< std::endl;

	double accruedInterest2 = BondPricer::accruedInterest(bond, settlementDate2, dayCount);
	std::cout
		<< "Accrued interest 2: "
		<< accruedInterest2
		<< std::endl;

	double accruedInterest3 = BondPricer::accruedInterest(bond, settlementDate3, dayCount);
	std::cout
		<< "Accrued interest 3: "
		<< accruedInterest3
		<< std::endl;

	double accruedInterest4 = BondPricer::accruedInterest(bond, settlementDate4, dayCount);
	std::cout
		<< "Accrued interest 4: "
		<< accruedInterest4
		<< std::endl;

	double cleanPrice = BondPricer::cleanPriceFromYield(
		bond,
		settlementDate2,
		yield,
		compoundingFrequency,
		dayCount);
	double dirtyPrice2 = BondPricer::dirtyPriceFromYield(
		bond,
		settlementDate2,
		yield,
		compoundingFrequency,
		dayCount);
	std::cout
		<< "Dirty price: "
		<< dirtyPrice2
		<< "      "
		<< "Clean price: "
		<< cleanPrice
		<< "      "
		<< "Accrued interest: "
		<< accruedInterest2
		<< std::endl;

	//double cleanPrice
	double marketCleanPrice = cleanPrice;
	double lowerYield = 0.001;
	double upperYield = 0.1;
	double impliedYield = BondPricer::yieldToMaturity(
		bond,
		settlementDate2,
		marketCleanPrice,
		compoundingFrequency,
		dayCount,
		lowerYield,
		upperYield);

	std::cout
		<< "True yield to maturity: "
		<< yield
		<< "      "
		<< "Implied yield to maturity: "
		<< impliedYield
		<< std::endl;

	double macaulayDuration = BondPricer::macaulayDuration(
		bond,
		settlementDate,
		yield,
		compoundingFrequency,
		dayCount);

	std::cout
		<< "Macaulay duration: "
		<< macaulayDuration
		<< std::endl;

	double modifiedDuration = BondPricer::modifiedDuration(
		bond,
		settlementDate,
		yield,
		compoundingFrequency,
		dayCount);

	std::cout
		<< "Modified duration: "
		<< modifiedDuration
		<< std::endl;

	double dirtyPrice001 = BondPricer::dirtyPriceFromYield(
		bond, settlementDate,
		yield + 0.0001,
		compoundingFrequency,
		dayCount);

	double LHS = (dirtyPrice001 - dirtyPrice) / dirtyPrice; // Delta P / P
	double RHS = 0.0 - modifiedDuration * 0.0001; // - D_{mod} * Delta y

	std::cout
		<< "Delta P / P: "
		<< LHS
		<< "      "
		<< "- D_{mod} \times Delta y: "
		<< RHS
		<< std::endl;


	double convexity = BondPricer::convexity(
		bond,
		settlementDate,
		yield,
		compoundingFrequency,
		dayCount);

	double RHS2 = RHS + 0.5 * convexity * 0.0001 * 0.0001;

	std::cout
		<< "Delta P / P: "
		<< LHS
		<< "      "
		<< " - D_{mod} * Delta y + 1/2 * C * (Delta y)^2: "
		<< RHS2
		<< std::endl;

	return 0;
}

