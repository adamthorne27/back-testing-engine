#include "../include/Backtester.h"
#include "../strategies/CoveredCall.h"
#include "../strategies/NakedPut.h"
#include <iostream>
#include <fstream>
#include <vector>

Backtester::Backtester(const DataLoader& loader, const Portfolio& portfolio)
    : portfolio_(portfolio), loader_(loader) {}

void Backtester::runBacktest(const Date& startDate, const Date& endDate) {
    Date currentDate = startDate;
    CoveredCall coveredCall;
    NakedPut nakedPut;
    double RATE = 0.03;
    
    // Track active positions for exit management
    std::vector<Position> activePositions;
    
    std::cout << "\n=== Starting Backtest ===" << std::endl;
    std::cout << "Start Date: " << startDate.toString() << std::endl;
    std::cout << "End Date: " << endDate.toString() << std::endl;
    std::cout << "Initial Portfolio Value: $" << portfolio_.getTotalValue(startDate) << std::endl;
    
    // Iterate through trading days
    while (currentDate <= endDate) {
        try {
            // Skip if no data for this date
            if (!loader_.hasDate(currentDate)) {
                currentDate = loader_.getNextDate(currentDate);
                continue;
            }
            
            // Get market data
            double spotPrice = loader_.getClose(currentDate);
            double vol20 = loader_.getVolatility20(currentDate);
            
            // Check for exit signals on existing positions first
            std::vector<Position> positionsToExit;
            for (auto it = activePositions.begin(); it != activePositions.end();) {
                int ccExitSignal = coveredCall.generateExit(currentDate, *it, loader_);
                int npExitSignal = nakedPut.generateExit(currentDate, *it, loader_);
                
                if (ccExitSignal > 0 || npExitSignal > 0) {
                    positionsToExit.push_back(*it);
                    it = activePositions.erase(it);
                } else {
                    ++it;
                }
            }
            
            // Execute exits
            for (const auto& position : positionsToExit) {
                try {
                    portfolio_.applyTrade(position, Trade::Sell, currentDate);
                    std::cout << currentDate.toString() << ": Exited position" << std::endl;
                } catch (const std::exception& e) {
                    std::cerr << "Error exiting position on " << currentDate.toString() 
                              << ": " << e.what() << std::endl;
                }
            }
            
            // Check for entry signals
            int ccEntrySignal = coveredCall.generateEntry(currentDate, portfolio_, loader_);
            int npEntrySignal = nakedPut.generateEntry(currentDate, portfolio_, loader_);
            
            // Execute covered call strategy
            if (ccEntrySignal > 0) {
                try {
                    // Create covered call position: buy stock + sell call
                    double strike = spotPrice * 1.05; // 5% OTM call
                    Date expiration = currentDate.addDays(30);
                    
                    // Create the call option to sell
                    OptionContract call(strike, expiration, RATE, OptionType::Call, OptionDirection::Short);

                    // ... existing code ...

std::cout << "[DEBUG] Covered Call: Spot=" << spotPrice
          << ", Sigma=" << vol20
          << ", Today=" << currentDate.toString()
          << ", Expiry=" << expiration.toString()
          << ", DaysUntil=" << currentDate.daysUntil(expiration)
          << std::endl;
double optionPrice = call.priceBlackScholes(spotPrice, vol20, currentDate);
// ... existing code ...
                    
                    // Create positions
                    Position stockPosition(100, spotPrice, currentDate); // Buy 100 shares
                    Position callPosition(call, 1, optionPrice, currentDate); // Sell 1 call contract
                    
                    // Check if we have enough cash for the trade
                    double stockCost = 100 * spotPrice;
                    double optionCredit = optionPrice * 100; // 100 shares per contract
                    double netCost = stockCost - optionCredit;
                    
                    if (portfolio_.getCash() >= netCost) {
                        portfolio_.applyTrade(stockPosition, Trade::Buy, currentDate);
                        portfolio_.applyTrade(callPosition, Trade::Buy, currentDate);
                        
                        // Add to active positions
                        activePositions.push_back(stockPosition);
                        activePositions.push_back(callPosition);
                        
                        std::cout << currentDate.toString() << ": Executed Covered Call - Strike: $" 
                                  << strike << ", Premium: $" << optionPrice << std::endl;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Error executing covered call on " << currentDate.toString() 
                              << ": " << e.what() << std::endl;
                }
            }
            
            // Execute naked put strategy
            if (npEntrySignal > 0) {
                try {
                    // Create naked put position: sell put
                    double strike = spotPrice * 0.95; // 5% OTM put
                    Date expiration = currentDate.addDays(30);
                    
                    // Create the put option to sell
                    OptionContract put(strike, expiration, RATE, OptionType::Put, OptionDirection::Short);
                    // ... existing code ...

std::cout << "[DEBUG] Naked Put: Spot=" << spotPrice
          << ", Sigma=" << vol20
          << ", Today=" << currentDate.toString()
          << ", Expiry=" << expiration.toString()
          << ", DaysUntil=" << currentDate.daysUntil(expiration)
          << std::endl;
double optionPrice = put.priceBlackScholes(spotPrice, vol20, currentDate);
// ... existing code ...
                    
                    // Create position
                    Position putPosition(put, 1, optionPrice, currentDate);
                    
                    // Check margin requirements (simplified)
                    double marginRequired = std::max(0.2 * spotPrice - (strike - spotPrice), 
                                                   std::max(0.1 * spotPrice, optionPrice * 100 * 1.1));
                    
                    if (portfolio_.getCash() >= marginRequired) {
                        portfolio_.applyTrade(putPosition, Trade::Buy, currentDate);
                        
                        // Add to active positions
                        activePositions.push_back(putPosition);
                        
                        std::cout << currentDate.toString() << ": Executed Naked Put - Strike: $" 
                                  << strike << ", Premium: $" << optionPrice << std::endl;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Error executing naked put on " << currentDate.toString() 
                              << ": " << e.what() << std::endl;
                }
            }
            
            // Update portfolio market value
            portfolio_.updateMarketValue(currentDate);
            
            // Move to next trading day
            currentDate = loader_.getNextDate(currentDate);
            
        } catch (const std::exception& e) {
            std::cerr << "Error on date " << currentDate.toString() << ": " << e.what() << std::endl;
            // Try to move to next date
            try {
                currentDate = loader_.getNextDate(currentDate);
            } catch (...) {
                std::cerr << "Cannot find next date, ending backtest." << std::endl;
                break;
            }
        }
    }
    
    // Final portfolio update
    portfolio_.updateMarketValue(endDate);
    
    std::cout << "\n=== Backtest Complete ===" << std::endl;
    std::cout << "Final Portfolio Value: $" << portfolio_.getTotalValue(endDate) << std::endl;
    std::cout << "Total Trades: " << portfolio_.getTradeLog().size() << std::endl;
    std::cout << "Active Positions: " << activePositions.size() << std::endl;
}

const Portfolio& Backtester::getPortfolio() const {
    return portfolio_;
}

void Backtester::exportResultsToCSV(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filepath);
    }
    
    // Write header
    file << "Date,TotalValue,Cash,Delta,Gamma,Theta,Vega,Rho\n";
    
    // Write portfolio history
    const std::vector<PortfolioSnapshot>& history = portfolio_.getHistory();
    for (const auto& snapshot : history) {
        file << snapshot.date.toString() << ","
             << snapshot.totalValue << ","
             << snapshot.cash << ","
             << snapshot.delta << ","
             << snapshot.gamma << ","
             << snapshot.theta << ","
             << snapshot.vega << ","
             << snapshot.rho << "\n";
    }
    
    file.close();
    std::cout << "Results exported to: " << filepath << std::endl;
}
