#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <random>
#include <chrono>
#include "Date.h"

double normal_pdf(double x);
double normal_cdf(double x);

double yearFraction(const Date &start, const Date &end); 

std::vector<std::vector<std::string> > read_csv(const std::string& filepath);

void write_csv(const std::string& filepath, const std::vector<std::string>& header,
               const std::vector<std::vector<std::string> >& rows);


void log(const std::string& msg);

#endif 
