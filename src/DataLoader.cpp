#include "../include/DataLoader.h"
#include "../include/Utils.h"
#include <iostream>
#include <stdexcept>

bool DataLoader::loadCSV(const std::string & filepath){
    auto rows = read_csv(filepath);
    if (rows.empty()) return false;
    for (int i = 1; i < rows.size(); i++){
        Date d(rows[i][0]);
        double close = std::stod(rows[i][1]);
        double logReturn = std::stod(rows[i][2]);
        double histVol20 = std::stod(rows[i][3]);
        double histVol30 = std::stod(rows[i][4]);
        double IVRankProxy = std::stod(rows[i][5]);
        double RSI14 = std::stod(rows[i][6]);
        PriceData pd = {close, logReturn, histVol20, histVol30, IVRankProxy, RSI14};
        data[d] = pd;
    }
    return true;
}

double DataLoader::getClose(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).close;
}

double DataLoader::getVolatility20(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).HistVol20;
}

double DataLoader::getVolatility30(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).HistVol30;
}

double DataLoader::getLogReturn(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).logReturn;
}

double DataLoader::getIVRankProxy(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).IVRankProxy;
}

double DataLoader::getRSI14(const Date &date) const{
    if (!hasDate(date)) throw std::runtime_error("Date not found");
    return data.at(date).RSI14;
}

bool DataLoader::hasDate (const Date & date) const {
    return data.count(date);
}

std::vector<Date> DataLoader::getAllDates() const {
    std::vector<Date> dates;
    for (const auto &entry : data) {
        dates.push_back(entry.first);
    }
    return dates;
}

Date DataLoader::getNextDate(const Date &current) const {
    auto it = data.upper_bound(current);
    if (it == data.end()) throw std::runtime_error("No next date");
    return it->first;
}
// ... existing code ...

void DataLoader::printSummary() const {
    if (data.empty()) {
        std::cout << "No data loaded." << std::endl;
        return;
    }
    
    std::cout << "Data Summary:" << std::endl;
    std::cout << "Total records: " << data.size() << std::endl;
    std::cout << "Date range: " << data.begin()->first.toString() 
              << " to " << data.rbegin()->first.toString() << std::endl;
    
    // Print first few records as sample
    std::cout << "\nSample data (first 3 records):" << std::endl;
    int count = 0;
    for (const auto& entry : data) {
        if (count >= 3) break;
        std::cout << entry.first.toString() << ": Close=" << entry.second.close 
                  << ", Vol20=" << entry.second.HistVol20 << std::endl;
        count++;
    }
}