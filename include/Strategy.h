#ifndef STRATEGY_H
#define STRATEGY_H

#include "Date.h"
#include "Portfolio.h"
#include "DataLoader.h"


class Strategy {
    public:
    virtual ~Strategy() = default;
    virtual int generateEntry(const Date& current, const Portfolio& portfolio, const DataLoader& loader)= 0;
    virtual int generateExit(const Date& current, const Position& position, const DataLoader& loader) = 0;
    
};

#endif