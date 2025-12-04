#include "CoveredCall.h"

// IVRank > 0.60 && 30 < RSI < 70

int CoveredCall::generateEntry(const Date& current, const Portfolio& portfolio, const DataLoader& loader){
    // Relax the conditions to match naked put strategy
    if(loader.getIVRankProxy(current) > 0.5 && loader.getRSI14(current) > 20){
        return 1;
    } else {
        return 0;
    }
}
double profit_taking_threashhold_cc(const Date& current, const Position & position, const DataLoader& loader){
    if (!position.isOption()) {
        return 0.0; // Not an option position, return 0
    }
    double spotPrice = loader.getClose(current);
    return (position.getPurchasePrice() - position.option_.priceBlackScholes(spotPrice, loader.getVolatility20(current), current)) / position.getPurchasePrice();
}
int CoveredCall::generateExit(const Date& current, const Position& position, const DataLoader& loader){
    if (!position.isOption() || position.option_.getType() != OptionType::Call || position.option_.getDirection() != OptionDirection::Short){
        return 0;
    }

    if (profit_taking_threashhold_cc(current, position, loader) >= 0.80 || 
        position.option_.delta(loader.getClose(current), loader.getVolatility20(current), current) >= 0.55 || 
        current.daysUntil(position.option_.getExpiration()) < 7){
        return 1;
    }
    return 0;
}