#include "NakedPut.h"
#include "../include/Utils.h"
#include <cmath>
#include <iostream>

int NakedPut::generateEntry(const Date& current, const Portfolio& portfolio, const DataLoader& loader){
    double S = loader.getClose(current);
    double sigma = loader.getVolatility20(current);
    double k = 0.95 * S;
    Date expiration = current.addDays(30);
    double rate = 0.03;
    OptionContract option(k, expiration, rate, OptionType::Put, OptionDirection::Short);
    double d2 = option.getD2(S, sigma, current);
    double optionPrice = option.priceBlackScholes(S, sigma, current);

    // OptionContract(double strike, const Date& expiry, double rate, OptionType type, OptionDirection dir_);

    if (loader.getIVRankProxy(current) > 0.7 && loader.getRSI14(current) > 30 && normal_cdf(-d2) < 0.3){
        double margin = std::max(0.2 * S - (k - S), std::max(0.1 * S, optionPrice * 100 * 1.1));
        int positionQuantity = (0.02 * portfolio.getTotalValue(current)) / (margin);
        if (std::floor(positionQuantity) > 0){
            return 1;
        } else {
            return 0;
        }
    }
    return 0; // Add missing return statement
}

double profit_taking_threashhold(const Date& current, const Position & position, const DataLoader& loader){
    double spotPrice = loader.getClose(current);
    return ((position.getPurchasePrice() - position.option_.priceBlackScholes(spotPrice, loader.getVolatility20(current), current) )/ position.getPurchasePrice());
}

int NakedPut::generateExit(const Date& current, const Position& position, const DataLoader& loader){
    if (position.isOption()){
        double profitThreshold = profit_taking_threashhold(current, position, loader);
        double delta = position.option_.delta(loader.getClose(current), loader.getVolatility20(current), current);
        
        // For SHORT PUT: we want delta to be LESS negative (closer to 0) = good
        // Exit if: 75% profit OR < 7 days OR delta becomes too negative (bad)
        if (profitThreshold >= 0.75 || 
            current.daysUntil(position.option_.getExpiration()) < 7 || 
            delta <= -0.30) {  // This is correct - exit when delta gets too negative
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}