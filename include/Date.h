#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
public:
    int year, month, day;

    Date();
    Date(int y, int m, int d);
    explicit Date(const std::string &date_str); // "YYYY-MM-DD"

    std::string toString() const;

    bool operator<(const Date &rhs) const;
    bool operator==(const Date &rhs) const;
    bool operator>(const Date &rhs) const;
    bool operator<=(const Date & rhs) const;
    bool operator>=(const Date & rhs) const;

    Date addDays(int days) const;
    int daysUntil(const Date &other) const; // difference in days

    // Utilities
    static Date today();
};

#endif
