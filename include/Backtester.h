#ifndef BACKTESTER_H
#define BACKTESTER_H

#include "Portfolio.h"
#include "Strategy.h"
#include "Date.h"
#include "DataLoader.h"

class Backtester {
public:
    // Constructor
    Backtester(const DataLoader& loader, const Portfolio& portfolio);

    // Run the full backtest between dates
    void runBacktest(const Date& startDate, const Date& endDate);

    // Export results (optional)
    void exportResultsToCSV(const std::string& filepath) const;

    // Access results
    const Portfolio& getPortfolio() const;

private:
    Portfolio portfolio_;        // Base class pointer (can point to any strategy)
    const DataLoader& loader_;     // Reference to loaded data
};

#endif
