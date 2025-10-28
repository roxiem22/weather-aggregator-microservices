#ifndef FETCH_H
#define FETCH_H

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

std::vector<Record> fetchRecordsFromServiceA(
    const std::string &host_port,  
    const std::string &city,
    const std::string &from,
    const std::string &to,
    int page = 1,
    int limit = 100
);

#endif