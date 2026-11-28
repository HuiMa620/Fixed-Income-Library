#pragma once

#include <chrono>
#include <string>

namespace fixedincome
{
	enum class Weekday
	{
		Sunday,
		Monday,
		Tuesday,
		Wednesday,
		Thursday,
		Friday,
		Saturday
	}; 

	std::string weekdayToString(Weekday weekday);

	class Date
	{
	public:
		Date(int year, unsigned month, unsigned day);

		int year() const; // getter
		unsigned month() const;
		unsigned day() const;

		Weekday weekday() const;

		Date addMonths(int months) const;

		bool isLeapYear() const;
		bool isEndOfMonth() const;

		Date endOfMonth() const;

		std::string toString() const;

		bool operator == (const Date& other) const;
		bool operator != (const Date& other) const;
		
		bool operator < (const Date& other) const;
		bool operator <= (const Date& other) const;
		bool operator > (const Date& other) const;
		bool operator >= (const Date& other) const;
		
		Date operator+(int days) const;
		Date operator-(int days) const;

		int operator-(const Date& other) const;

	private:
		std::chrono::year_month_day date_; // date type defined by C++20
	};
}