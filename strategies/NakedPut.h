#ifndef NAKED_PUT_H
#define NAKED_PUT_H

#include "../include/Strategy.h"

class NakedPut : public Strategy {
    public:
    virtual int generateEntry(const Date& current, const Portfolio& portfolio, const DataLoader& loader);
    virtual int generateExit(const Date& current, const Position& position, const DataLoader& loader);
    virtual ~NakedPut() = default;
    
};


#endif