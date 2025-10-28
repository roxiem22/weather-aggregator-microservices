#ifndef SERVICE_H
#define SERVICE_H

#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "cache.h"
#include "fetch.h"

using json = nlohmann::json;

struct WeatherDay {
    std::string date;
    double temp_min;
    double temp_max;
    double temp_avg;
    double precip_total;
    double cloud_avg;
};

// 🔹 Utility functions
std::string normalizeDate(const std::string &date);
std::string addDays(const std::string &date, int n);
std::vector<std::string> dateRange(const std::string &from, const std::string &to);
double cToF(double celsius);
double roundTo(double value, int precision);

// 🔹 Aggregation functions
std::vector<WeatherDay> aggregateDaily(const std::vector<Record> &records);
std::vector<WeatherDay> computeRolling7(const std::vector<WeatherDay> &daily);

// 🔹 Core business logic
json handleWeatherRequest(
    const std::string &serviceAHost,
    const std::string &city,
    const std::string &startDate,
    int days,
    const std::string &unit,
    const std::string &agg,
    SimpleCache &cache
);

#endif // SERVICE_H

 