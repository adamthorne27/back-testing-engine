#include "../include/Position.h"
#include <stdexcept>

Position::Position(const OptionContract &option, const int quantity, const double purchasePrice, const Date &date)
    : option_(option), quantity_(quantity), type_(SecurityType::Option), purchasePrice_(purchasePrice), buyDate(date)
{}

Position::Position(const int quantity, const double price, const Date &date)
    : option_(0.0, date, 0.03, OptionType::Call, OptionDirection::Long), 
      quantity_(quantity), 
      type_(SecurityType::Stock), 
      purchasePrice_(price), 
      buyDate(date)
{}

double Position::getCurrentValue(double S, double sigma, const Date &currentDate, const DataLoader &data) const
{
    if (type_ == SecurityType::Stock)
    {
        return quantity_ * data.getClose(currentDate);
    }
    else
    {
        return quantity_ * option_.priceBlackScholes(S, sigma, currentDate);
    }
}

double Position::getPnL(double S, double sigma, const Date &currentDate, const DataLoader &data) const
{
    constexpr int OPT_MULT = 100;

    if (type_ == SecurityType::Stock)
    {
        double currentPrice = data.getClose(currentDate);
        return (currentPrice - purchasePrice_) * quantity_;
    }

    double optValue;

    if (currentDate.daysUntil(option_.getExpiration()) == 0)
    {
        if (option_.getType() == OptionType::Call)
            optValue = std::max(0.0, S - option_.getStrike());
        else
            optValue = std::max(0.0, option_.getStrike() - S);
    }
    else
    {
        optValue = option_.priceBlackScholes(S, sigma, currentDate);
    }

    double pnlPerContract;
    if (option_.getDirection() == OptionDirection::Short){
        pnlPerContract = optValue - purchasePrice_;  // FIXED: For short options, we want option value to decrease
    }
    else
    {
        pnlPerContract = optValue - purchasePrice_;
    }
    return pnlPerContract * OPT_MULT * quantity_;
}