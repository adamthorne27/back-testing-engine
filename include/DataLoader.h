#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <map>
#include <vector>
#include "Date.h"

struct PriceData{
    double close;
    double logReturn;
    double HistVol20;
    double HistVol30;
    double IVRankProxy;
    double RSI14;

};

class DataLoader {
    private:
        std::map<Date, PriceData> data;
    
    public:
        bool loadCSV(const std::string & filepath);
        double getClose(const Date & date) const;
        double getLogReturn( const Date &date) const;
        double getVolatility20( const Date &date) const;
        double getVolatility30( const Date &date) const;
        double getIVRankProxy( const Date &date) const;
        double getRSI14( const Date &date) const;
        
        bool hasDate( const Date & date) const;

        std::vector<Date> getAllDates() const;
        Date getNextDate(const Date &date) const;

        void printSummary() const;
};

#endif