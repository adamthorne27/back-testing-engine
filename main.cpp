#include "include/DataLoader.h"
#include "include/Portfolio.h"
#include "include/Backtester.h"
#include <iostream>
#include <string>

int main() {
    std::string dataFile = "NKE_enriched_prices.csv";
    DataLoader loader;

    // Load data
    if (!loader.loadCSV(dataFile)) {
        std::cerr << "Failed to load data from " << dataFile << std::endl;
        return 1;
    }
    loader.printSummary();

    // Get date range
    std::vector<Date> allDates = loader.getAllDates();
    if (allDates.empty()) {
        std::cerr << "No dates loaded from data." << std::endl;
        return 1;
    }
    Date startDate = allDates.front();
    Date endDate = allDates.back();

    // Initialize portfolio and backtester
    Portfolio portfolio(loader); // Starts with $100,000 by default
    Backtester backtester(loader, portfolio);

    // Run backtest
    backtester.runBacktest(startDate, endDate);

    // Export results
    std::string outFile = "output/backtest_results.csv";
    backtester.exportResultsToCSV(outFile);

    std::cout << "Backtest complete. Results exported to " << outFile << std::endl;
    return 0;
}
