#include "../include/Date.h"
#include <iomanip>
#include <sstream>

Date::Date(){
    year = 0;
    month = 0;
    day = 0;
}

Date::Date(int y, int m, int d) {
    year = y;
    month = m;
    day = d;
}

Date::Date(const std::string & date_str) {
    year = std::stoi(date_str.substr(0, 4));
    month = std::stoi(date_str.substr(5, 2));
    day = std::stoi(date_str.substr(8, 2));
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << year << "-"
        << std::setw(2) << std::setfill('0') << month << "-"
        << std::setw(2) << std::setfill('0') << day;
    return oss.str();
}

bool Date::operator<(const Date &rhs) const {
    if (year != rhs.year) return year < rhs.year;
    if (month != rhs.month) return month < rhs.month;
    return day < rhs.day;
}

bool Date::operator==(const Date & rhs) const {
    return (year == rhs.year) && (month == rhs.month) && (day == rhs.day);
}

bool Date::operator>(const Date &rhs) const {
    if (year != rhs.year) return year > rhs.year;
    if (month != rhs.month) return month > rhs.month;
    return day > rhs.day;
}

bool Date::operator<=(const Date & rhs) const {
    return (*this < rhs) || (*this == rhs);
}

bool Date::operator>=(const Date & rhs) const {
    return (*this > rhs) || (*this == rhs);
}

Date Date::addDays(int days) const {
    static const int daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    Date result = *this;

    while (days > 0) {
        int daysThisMonth = daysInMonth[result.month - 1];

        // Leap year adjustment
        if (result.month == 2 && ((result.year % 4 == 0 && result.year % 100 != 0) || (result.year % 400 == 0))) {
            daysThisMonth = 29;
        }

        int daysLeft = daysThisMonth - result.day;
        if (days <= daysLeft) {
            result.day += days;
            return result;
        } else {
            days -= (daysLeft + 1);
            result.day = 1;
            result.month++;
            if (result.month > 12) {
                result.month = 1;
                result.year++;
            }
        }
    }
    return result;
}

static std::tm to_tm(const Date &d) {
    std::tm t = {};
    t.tm_year = d.year - 1900;  // tm_year is years since 1900
    t.tm_mon  = d.month - 1;    // tm_mon is 0-based
    t.tm_mday = d.day;
    return t;
}

int Date::daysUntil(const Date &other) const {
    std::tm tm1 = to_tm(*this);
    std::tm tm2 = to_tm(other);

    std::time_t time1 = std::mktime(&tm1);
    std::time_t time2 = std::mktime(&tm2);

    static const int SECONDS_IN_DAY = 60 * 60 * 24;
    return static_cast<int>(std::difftime(time2, time1) / SECONDS_IN_DAY);
}
