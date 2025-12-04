#include "../include/OptionContract.h"
#include "../include/Utils.h"
#include <cmath>
#include "../include/Date.h"
#include <stdexcept>
#include <iostream>


OptionContract::OptionContract(){
    throw std::runtime_error("No params");
}
OptionContract::OptionContract(double strike, const Date& expiry, double rate, OptionType type, OptionDirection dir_)
: strike_(strike), expiration_(expiry), riskFreeRate_(rate), type_(type) , dir(dir_){}

double OptionContract::priceBlackScholes(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);
    std::cout << "[DEBUG] priceBlackScholes: S=" << S
          << ", K=" << strike_
          << ", sigma=" << sigma
          << ", r=" << riskFreeRate_
          << ", T=" << T
          << ", type=" << (type_ == OptionType::Call ? "Call" : "Put")
          << std::endl;
std::cout << "  d1=" << d1 << ", d2=" << d2
          << ", N(d1)=" << normal_cdf(d1)
          << ", N(d2)=" << normal_cdf(d2)
          << std::endl;

    if (type_ == OptionType::Call) {
        return S * normal_cdf(d1) - strike_ * std::exp(-riskFreeRate_ * T) * normal_cdf(d2);
    } else {
        return strike_ * std::exp(-riskFreeRate_ * T) * normal_cdf(-d2) - S * normal_cdf(-d1);
    }
}
double OptionContract::delta(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    if (type_ == OptionType::Call)
        return normal_cdf(d1);
    else
        return normal_cdf(d1) - 1.0;
}


double OptionContract::gamma(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    return normal_pdf(d1) / (S * sigma * std::sqrt(T));
}

double OptionContract::theta(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);
    double first_term = - (S * normal_pdf(d1) * sigma) / (2.0 * std::sqrt(T));

    if (type_ == OptionType::Call)
        return first_term - riskFreeRate_ * strike_ * std::exp(-riskFreeRate_ * T) * normal_cdf(d2);
    else
        return first_term + riskFreeRate_ * strike_ * std::exp(-riskFreeRate_ * T) * normal_cdf(-d2);
}

double OptionContract::vega(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    return S * normal_pdf(d1) * std::sqrt(T);
}

double OptionContract::rho(double S, double sigma, const Date& today) const {
    double T = yearFraction(today, expiration_);
    double d1 = (std::log(S / strike_) + (riskFreeRate_ + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);

    if (type_ == OptionType::Call)
        return strike_ * T * std::exp(-riskFreeRate_ * T) * normal_cdf(d2);
    else
        return -strike_ * T * std::exp(-riskFreeRate_ * T) * normal_cdf(-d2);
}
