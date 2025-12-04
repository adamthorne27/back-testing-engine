#ifndef COVERED_CALL_H
#define COVERED_CALL_H

#include "../include/Strategy.h"

class CoveredCall : public Strategy {
    public:
    virtual int generateEntry(const Date& current, const Portfolio& portfolio, const DataLoader& loader);
    virtual int generateExit(const Date& current, const Position& position, const DataLoader& loader);
    virtual ~CoveredCall() = default;
    private:
    
};


#endif