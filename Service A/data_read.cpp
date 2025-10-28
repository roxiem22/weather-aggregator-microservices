#include "data_read.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

std::vector<Record> readCSV(const std::string &filename, int &rows_inserted, int &rows_rejected) {
    std::vector<Record> records;
    rows_inserted = 0;
    rows_rejected = 0;

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open CSV file: " << filename << std::endl;
        return records;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream stream(line);
        Record record;
        std::string tmp;

        try {
            std::getline(stream, record.date, ';');
            std::getline(stream, record.city, ';');

            std::getline(stream, tmp, ';');
            record.temp_maxC = std::stod(tmp);

            std::getline(stream, tmp, ';');
            record.temp_minC = std::stod(tmp);

            std::getline(stream, tmp, ';');
            record.precipMM = std::stod(tmp);

            std::getline(stream, tmp, ';');
            record.cloudiness = std::stoi(tmp);

            records.push_back(record);
            rows_inserted++;
        } catch (...) {
            rows_rejected++;
            continue;
        }
    }

    return records;
}