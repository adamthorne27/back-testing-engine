#ifndef OPTION_CONTRACT_H
#define OPTION_CONTRACT_H

#include <string>
#include "Date.h"
#include "Utils.h"

enum class OptionType { Call, Put };
enum class OptionDirection {
    Long,
    Short
};


class OptionContract {
public:
    OptionContract();
    OptionContract(double strike, const Date& expiry, double rate, OptionType type, OptionDirection dir_);

    double priceBlackScholes(double S, double sigma, const Date& today) const;


    double delta(double S, double sigma, const Date& today) const;
    double gamma(double S, double sigma, const Date& today) const;
    double theta(double S, double sigma, const Date& today) const;
    double vega(double S, double sigma, const Date& today) const;
    double rho(double S, double sigma, const Date& today) const;

    double getStrike() const{
        return strike_;
    }

    Date getExpiration() const {
        return expiration_;
    }

    OptionType getType() const {
        return type_;
    }

    OptionDirection getDirection() const {
        return dir;
    }

    double getD1(double S, double sigma, const Date& today) const {
        double T = yearFraction(today, expiration_);
        double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
        return d1;
    }
    
    double getD2(double S, double sigma, const Date& today) const {
        double T = yearFraction(today, expiration_);
        double d1 = getD1(S, sigma, today);
        return d1 - sigma * std::sqrt(T);
    }


private:
    double strike_;
    Date   expiration_;
    double riskFreeRate_;
    OptionType type_;
    OptionDirection dir;
};


#endif