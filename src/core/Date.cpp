#include "fixedincome/core/Date.h"
#include <stdexcept>
#include <iomanip>
#include <sstream>

namespace fixedincome
{
	std::string weekdayToString(Weekday weekday)
	{
		switch (weekday)
		{
		case Weekday::Sunday:
			return "Sunday";

		case Weekday::Monday:
			return "Monday";

		case Weekday::Tuesday:
			return "Tuesday";

		case Weekday::Wednesday:
			return "Wednesday";

		case Weekday::Thursday:
			return "Thursday";

		case Weekday::Friday:
			return "Friday";

		case Weekday::Saturday:
			return "Saturday";

		default:
			throw std::invalid_argument("Invalid weekday.");
		}
	}


	// constructor
	Date::Date(
		int year,
		unsigned month,
		unsigned day
	)
		: date_{
			std::chrono::year{ year },
			std::chrono::month{ month },
			std::chrono::day{ day }
		}
	{
		if (!date_.ok()) // date validation
		{
			throw std::invalid_argument("Invalid date.");
		}
	}

	int Date::year() const //getter
	{
		return int(date_.year());
	}

	unsigned Date::month() const //getter
	{
		return unsigned(date_.month());
	}

	unsigned Date::day() const //getter
	{
		return unsigned(date_.day());
	}

	Weekday Date::weekday() const
	{
		std::chrono::sys_days currentDate{ date_ };
		std::chrono::weekday wd{ currentDate };
		return static_cast<Weekday>(wd.c_encoding());
	}



	Date Date::addMonths(int months) const
	{
		std::chrono::year_month_day newDate = date_ + std::chrono::months{ months };

		if (newDate.ok())
		{
			return Date(
				int(newDate.year()),
				unsigned(newDate.month()),
				unsigned(newDate.day()));
		}

		std::chrono::year_month_day_last lastDay{
			newDate.year(),
			std::chrono::month_day_last{
				newDate.month()
		}
		};

		return Date(
			int(lastDay.year()),
			unsigned(lastDay.month()),
			unsigned(lastDay.day()));
	}



	bool Date::isLeapYear() const
	{
		return date_.year().is_leap();
	}

	bool Date::isEndOfMonth() const
	{
		std::chrono::year_month_day_last lastDay{
			date_.year(),
			std::chrono::month_day_last{ date_.month() }
		};
		return date_.day() == lastDay.day();
	}



	Date Date::endOfMonth() const
	{
		std::chrono::year_month_day_last lastDay{
			date_.year(),
			std::chrono::month_day_last{
				date_.month()
			}
		};

		return Date(
			int(lastDay.year()),
			unsigned(lastDay.month()),
			unsigned(lastDay.day()));
	}



	std::string Date::toString() const
	{
		std::ostringstream oss;

		oss << std::setfill('0')
			<< std::setw(4) << year()
			<< "-"
			<< std::setw(2) << month()
			<< "-"
			<< std::setw(2) << day();
		return oss.str();
	}

	bool Date::operator==(const Date& other) const
	{
		return date_ == other.date_;
	}

	bool Date::operator!=(const Date& other) const
	{
		return date_ != other.date_;
	}

	bool Date::operator<(const Date& other) const
	{
		return date_ < other.date_;
	}

	bool Date::operator<=(const Date& other) const
	{
		return date_ <= other.date_;
	}

	bool Date::operator >= (const Date& other) const
	{
		return date_ >= other.date_;
	}

	Date Date::operator +(int days) const
	{
		std::chrono::sys_days currentDate(date_);

		std::chrono::sys_days newDate =
			currentDate + std::chrono::days{ days };

		std::chrono::year_month_day result{ newDate };

		return Date(
			int(result.year()),
			unsigned(result.month()),
			unsigned(result.day()));
	}

	Date Date::operator-(int days) const
	{
		return *this + (-days);
	}

	int Date::operator-(const Date& other) const
	{
		std::chrono::sys_days thisDate{ date_ }; // transfer current date to timeline
		std::chrono::sys_days otherDate{ other.date_ }; 

		std::chrono::days difference = thisDate - otherDate; // convert new timeline to year month day

		return int(difference.count());
	}
			
}
