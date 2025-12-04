#include <cassert>
#include <iostream>
#include "../include/Date.h"      // Adjust path as needed
#include "../include/Utils.h"     // For testing PDF/CDF

void testDate() {
    Date d1("2025-07-20");
    assert(d1.year == 2025);
    assert(d1.month == 7);
    assert(d1.day == 20);
    std::cout << "Date parsing OK\n";

    Date d2 = d1.addDays(11);
    assert(d2.toString() == "2025-07-31");
    std::cout << "addDays OK\n";

    Date d3("2025-08-10");
    assert(d1.daysUntil(d3) == 21);
    std::cout << "daysUntil OK\n";

    assert(d1 < d3);
    assert(d1 <= d3);
    assert(d3 > d1);
    std::cout << "Comparison operators OK\n";
}

void testUtils() {
    // Check PDF
    double pdf0 = normal_pdf(0.0);
    assert(std::abs(pdf0 - 0.3989) < 0.001);  // Should be 1/sqrt(2pi)
    std::cout << "normal_pdf OK\n";

    // Check CDF
    double cdf0 = normal_cdf(0.0);
    assert(std::abs(cdf0 - 0.5) < 0.0001);
    std::cout << "normal_cdf OK\n";
}

int main() {
    testDate();
    testUtils();
    std::cout << "All tests passed!\n";
    return 0;
}
