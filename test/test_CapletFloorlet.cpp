#include "fixedincome/instruments/CapletFloorlet.h"
#include <iomanip>
#include <iostream>

int main()
{
	using namespace fixedincome;

	double notional = 1000000.0;
	double startTime = 0.5;
	double endTime = 1.0;
	double strike = 0.05;
	double accrualFactor = 0.5;

	CapletFloorlet caplet(
		notional,
		startTime,
		endTime,
		strike,
		accrualFactor,
		OptionType::Caplet);
	
	std::cout
		<< std::setw(3)
		<< std::setprecision(8)
		<< "Notional: " << caplet.notional() << "\n"
		<< "Start time: " << caplet.startTime() << "\n"
		<< "End time: " << caplet.endTime() << "\n"
		<< "Strike: " << caplet.strike() << "\n"
		<< "Accrual factor: " << caplet.accrualFactor() << "\n"
		<< " Is option type caplet?" << (caplet.type() == OptionType::Caplet) << "\n"
		<< std::endl;

	return 0;
}