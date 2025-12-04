// tests/test_portfolio.cpp

#include <cassert>
#include <fstream>
#include <iostream>

#include "../include/DataLoader.h"
#include "../include/Portfolio.h"
#include "../include/Date.h"

void testPortfolioInitialState() {
    // 1) Create a tiny CSV file for one date
    const std::string csvPath = "test_prices.csv";
    {
        std::ofstream ofs(csvPath);
        ofs << "Date,Close,HistVolatility\n";
        ofs << "2025-07-20,100.0,0.20\n";
        ofs.close();
    }

    // 2) Load it
    DataLoader loader;
    bool ok = loader.loadCSV(csvPath);
    assert(ok && "DataLoader failed to load CSV");

    // 3) Construct Portfolio with default $100k
    Portfolio portfolio(loader);

    // 4) On the only available date, total value should equal cash
    Date d("2025-07-20");
    double cash      = portfolio.getCash();
    double totalVal  = portfolio.getTotalValue(d);

    std::cout << "Initial cash:   " << cash      << "\n";
    std::cout << "Initial total:  " << totalVal  << "\n";

    assert(cash     == 100000.0);
    assert(totalVal == 100000.0);

    std::cout << "[PASS] Portfolio initial state\n";
}

int main() {
    testPortfolioInitialState();
    std::cout << "All Portfolio tests passed!\n";
    return 0;
}
