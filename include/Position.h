#ifndef POSITION_H
#define POSITION_H


#include "OptionContract.h"
#include "DataLoader.h"

enum class SecurityType { Option, Stock};


class Position{
    public:
    OptionContract option_;
    int quantity_;
    Position(const OptionContract & option, const int quantity, const double purchasePrice,const Date& date);
    Position(const int quantity, const double price, const Date & date);

    double getCurrentValue(double S, double sigma, const Date &currentDate, const DataLoader & data) const;
    double getPnL(double S, double sigma, const Date &currentDate, const DataLoader & data) const;

    bool isOption() const { return type_ == SecurityType::Option; }
    bool isStock() const { return type_ == SecurityType::Stock; }

    bool matches(const Position& other) const {
    if (isStock() && other.isStock()) return true; // Only AAPL, so all stocks match
    if (isOption() && other.isOption()) {
        return option_.getStrike() == other.option_.getStrike() &&
               option_.getExpiration() == other.option_.getExpiration() &&
               option_.getType() == other.option_.getType();
    }
    return false;
}




void reduceQuantity(int qty) {
    if (qty > quantity_) throw std::runtime_error("Cannot reduce by more than current quantity.");
    quantity_ -= qty;
}


    int getQuantity() const {
        return quantity_;
    }
    double getPurchasePrice() const {
        return purchasePrice_;
    }


    private:
        SecurityType type_;
        Date buyDate;
        double purchasePrice_;
};


#endif