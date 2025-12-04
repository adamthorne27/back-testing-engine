#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <vector>
#include "Position.h"
#include "Date.h"

enum class Trade{Buy, Sell};

struct TradeRecord {
    Date date;
    Trade action;
    Position position;
    double cashAfterTrade;
};

struct PortfolioSnapshot {
    Date date;
    double totalValue;
    double cash;
    double delta, gamma, theta, vega, rho;
};


class Portfolio{
    public:
    Portfolio(const DataLoader & data);

    void applyTrade(const Position & position, const Trade trade, const Date & date);
    void updateMarketValue(const Date & date);

    double getCash() const {
        return cash_;
    }
    double getTotalValue(const Date & date) const;
    double computePositionsValue(const Date & date) const;

    const std::vector<TradeRecord>& getTradeLog() const;
    const std::vector<PortfolioSnapshot>& getHistory() const;

    private:
    std::vector<Position> positions;
    double cash_;
    double positionValue;

    std::vector<TradeRecord> tradeLog_;
    std::vector<PortfolioSnapshot> history_;
    const DataLoader& loader;

};


#endif