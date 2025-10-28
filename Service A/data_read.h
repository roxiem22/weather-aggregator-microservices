#ifndef DATA_READ_h
#define DATA_READ_h

#include <string>
#include <vector>

struct Record {
    std::string date;
    std::string city;
    double temp_maxC;
    double temp_minC;
    double precipMM;
    int cloudiness;
};

std::vector<Record> readCSV(const std::string &filename, int &rows_inserted, int &rows_rejected);

#endif
