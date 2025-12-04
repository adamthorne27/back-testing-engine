#include "../include/Utils.h"
#include <cmath>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>


double normal_pdf(double x){
    static const double INV_SQRT_2PI = 1.0 / std::sqrt(2.0 * M_PI);
    return INV_SQRT_2PI * std::exp(-0.5 * x * x);
}

double normal_cdf(double x){
    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

double yearFraction(const Date& start, const Date & end){
    return (start.daysUntil(end)) / 365.0;
}

std::vector<std::string> splitCSVLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, ',')) {  // Split by comma
        tokens.push_back(token);
    }
    return tokens;
}


std::vector<std::vector<std::string> > read_csv(const std::string& filepath){
    std::vector<std::vector<std::string> > output;
    std::ifstream file(filepath);  // Open file
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file.\n";
    }

    std::string line;
    while (std::getline(file, line)) {
        output.push_back(splitCSVLine(line));
    }

    file.close();
    return output;
}

void write_csv(const std::string& filepath, 
               const std::vector<std::string>& header,
               const std::vector<std::vector<std::string>>& rows) 
{
    std::ofstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Error: Could not open file for writing: " + filepath);
    }

    for (size_t i = 0; i < header.size(); ++i) {
        file << header[i];
        if (i != header.size() - 1) file << ",";
    }
    file << "\n";

    for (const auto& row : rows) {
        for (size_t i = 0; i < row.size(); ++i) {
            file << row[i];
            if (i != row.size() - 1) file << ",";
        }
        file << "\n";
    }

    file.close();
}
