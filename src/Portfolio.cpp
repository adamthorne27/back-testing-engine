#include "../include/Portfolio.h"
#include "../include/DataLoader.h"
#include "../include/Position.h"

Portfolio::Portfolio(const DataLoader &data) : cash_(100000.0), loader(data) {}

void Portfolio::applyTrade(const Position &position, const Trade trade, const Date &date)
{
    if (trade == Trade::Buy)
    {
        positions.push_back(position);
        
        if (position.isOption() && position.option_.getDirection() == OptionDirection::Short) {
            // For short options, we RECEIVE the premium (add to cash)
            cash_ += position.getPurchasePrice() * 100 * position.getQuantity();
        } else {
            // For long positions, we PAY the cost (subtract from cash)
            cash_ -= position.getCurrentValue(loader.getClose(date), loader.getVolatility20(date), date, loader);
        }
        
        TradeRecord record = {date, trade, position, cash_};
        tradeLog_.push_back(record);
    }
    else if (trade == Trade::Sell)
    {
        double S = loader.getClose(date);
        double sigma = loader.getVolatility20(date);

        auto it = std::find_if(positions.begin(), positions.end(),
                               [&position](const Position &p)
                               {
                                   return p.matches(position);
                               });

        if (it != positions.end())
        {
            double pnl = it->getPnL(loader.getClose(date), loader.getVolatility20(date), date, loader);
            cash_ += pnl;

            if (it->getQuantity() <= position.getQuantity())
            {
                positions.erase(it);
            }
            else
            {
                it->reduceQuantity(position.getQuantity());
            }

            // Log the trade
            TradeRecord record = {date, trade, position, cash_};
            tradeLog_.push_back(record);
        }
        else
        {
            throw std::runtime_error("Sell trade failed: position not found in portfolio.");
        }
    }
}

double Portfolio::computePositionsValue(const Date &date) const
{
    double value = 0;
    double close = loader.getClose(date);
    double vol = loader.getVolatility20(date);
    for (int i = 0; i < positions.size(); ++i)
    {
        value += positions[i].getCurrentValue(close, vol, date, loader);
    }
    return value;
}

double Portfolio::getTotalValue(const Date &date) const
{
    return computePositionsValue(date) + cash_;
}

void Portfolio::updateMarketValue(const Date &date)
{
    double totalDelta = 0.0;
    double totalGamma = 0.0;
    double totalTheta = 0.0;
    double totalVega = 0.0;
    double totalRho = 0.0;
    double S = loader.getClose(date);
    double sigma = loader.getVolatility20(date);

    for (const auto &pos : positions)
    {
        if (pos.isStock())
        {
            totalDelta += 1.0 * pos.quantity_;
        }
        else
        {
            totalDelta += pos.option_.delta(S, sigma, date) * pos.quantity_ * 100;
            totalGamma += pos.option_.gamma(S, sigma, date) * pos.quantity_ * 100;
            totalTheta += pos.option_.theta(S, sigma, date) * pos.quantity_ * 100;
            totalVega += pos.option_.vega(S, sigma, date) * pos.quantity_ * 100;
            totalRho += pos.option_.rho(S, sigma, date) * pos.quantity_ * 100;
        }
    }
    PortfolioSnapshot history = {date, getTotalValue(date), cash_, totalDelta, totalGamma, totalTheta, totalVega, totalRho};
    history_.push_back(history);
    positionValue = computePositionsValue(date);
}

const std::vector<TradeRecord> &Portfolio::getTradeLog() const
{
    return tradeLog_;
}

const std::vector<PortfolioSnapshot> &Portfolio::getHistory() const
{
    return history_;
}