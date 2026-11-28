#include <iostream>

#include "fixedincome/core/Actual360.h"
#include "fixedincome/core/Actual365Fixed.h"
#include "fixedincome/core/Thirty360.h"
#include "fixedincome/core/ActualActualISDA.h"
#include "fixedincome/core/Date.h"

int main()
{
	using namespace fixedincome;

	Date startDate(2026, 1, 1);
	Date endDate(2026, 7, 1);
	Date startD1(2026, 1, 31);
	Date endD1(2026, 7, 31);
	Date d1A(2026, 2, 28);
	Date d2A(2026, 3, 31);
	Date d1B(2028, 2, 29);
	Date d2B(2028, 3, 31);
	Date d1C(2026, 2, 28);
	Date d2C(2027, 2, 28);
	Date d1D(2028, 2, 29);
	Date d2D(2029, 2, 28);

	Date AA1d1(2026, 1, 1);
	Date AA1d2(2026, 7, 1);
	Date AA2d1(2028, 1, 1);
	Date AA2d2(2028, 7, 1);
	Date AA3d1(2027, 1, 1);
	Date AA3d2(2028, 1, 1);
	Date AA4d1(2027, 7, 1);
	Date AA4d2(2028, 7, 1);

	Actual360 dc1;
	Actual365 dc2;
	Thirty360 dc3;
	Thirty360 dc31;

	Thirty360 caseA; // 2026-02-28 → 2026-03-31
	Thirty360 caseB; // 2028-02-29 → 2028-03-31
	Thirty360 caseC; // 2026-02-28 → 2027-02-28
	Thirty360 caseD; // 2028-02-29 → 2029-02-28

	ActualActualISDA AA1; //2026-01-01 → 2026-07-01
	ActualActualISDA AA2; //2028-01-01 → 2028-07-01
	ActualActualISDA AA3; //2027-01-01 → 2028-01-01
	ActualActualISDA AA4; //2027-07-01 → 2028-07-01

	double dc1_yearFraction = dc1.yearFraction(startDate, endDate);
	double dc2_yearFraction = dc2.yearFraction(startDate, endDate);
	double dc3_yearFraction = dc3.yearFraction(startDate, endDate);
	double dc31_yearFraction = dc31.yearFraction(startD1, endD1);

	double caseA_yf = caseA.yearFraction(d1A, d2A);
	double caseB_yf = caseB.yearFraction(d1B, d2B);
	double caseC_yf = caseC.yearFraction(d1C, d2C);
	double caseD_yf = caseD.yearFraction(d1D, d2D);

	double AA1_yf = AA1.yearFraction(AA1d1, AA1d2);
	double AA2_yf = AA2.yearFraction(AA2d1, AA2d2);
	double AA3_yf = AA3.yearFraction(AA3d1, AA3d2);
	double AA4_yf = AA4.yearFraction(AA4d1, AA4d2);

	std::cout
		<< "Start date: "
		<< startDate.toString()
		<< std::endl;

	std::cout
		<< "End date: "
		<< endDate.toString()
		<< std::endl;

	std::cout
		<< "Actual days: "
		<< (endDate - startDate)
		<< std::endl;

	std::cout
		<< "ACT/360 year fraction: "
		<< dc1_yearFraction
		<< std::endl;

	std::cout
		<< "ACT/365 year fraction: "
		<< dc2_yearFraction
		<< std::endl;

	std::cout
		<< "30/360 year fraction: "
		<< dc3_yearFraction
		<< std::endl;

	std::cout
		<< "30/360 year fraction at 31st: "
		<< dc31_yearFraction
		<< std::endl;

	std::cout
		<< "Case A: 2026-02-28 to 2026-03-31: "
		<< caseA_yf
		<< std::endl;

	std::cout
		<< "Case B: 2028-02-29 to 2028-03-31: "
		<< caseB_yf
		<< std::endl;

	std::cout
		<< "Case C: 2026-02-28 to 2027-02-28: "
		<< caseC_yf
		<< std::endl;

	std::cout
		<< "Case D: 2028-02-29 to 2029-02-28: "
		<< caseD_yf
		<< std::endl;

	std::cout
		<< "ActualActualISDA 1: 2026-01-01 to 2026-07-01: "
		<< AA1_yf
		<< std::endl;

	std::cout
		<< "ActualActualISDA 2: 2028-01-01 to 2028-07-01: "
		<< AA2_yf
		<< std::endl;

	std::cout
		<< "ActualActualISDA 3: 2027-01-01 to 2028-01-01: "
		<< AA3_yf
		<< std::endl;

	std::cout
		<< "ActualActualISDA 4: 2027-07-01 to 2028-07-01: "
		<< AA4_yf
		<< std::endl;

	return 0;
}
