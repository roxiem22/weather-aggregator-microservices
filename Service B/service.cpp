#include "service.h"
#include "fetch.h"
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <ctime>

using json = nlohmann::json;

double cToF(double c) { return c * 9.0 / 5.0 + 32.0; }
double roundTo(double v, int p=4) {
    double m = std::pow(10.0, p);
    return std::round(v*m)/m;
}

std::string addDays(const std::string &iso, int days) {
    std::tm tm{};
    std::istringstream ss(iso);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    std::time_t t = std::mktime(&tm) + days*24*3600;
    std::tm *tm2 = std::localtime(&t);
    std::ostringstream out;
    out << std::put_time(tm2, "%Y-%m-%d");
    return out.str();
}
std::vector<std::string> range(const std::string &from, const std::string &to) {
    std::vector<std::string> out;
    std::string cur = from;
    while (true) {
        out.push_back(cur);
        if (cur == to) break;
        cur = addDays(cur, 1);
    }
    return out;
}

std::unordered_map<std::string, std::vector<Record>> groupByDate(const std::vector<Record> &recs) {
    std::unordered_map<std::string, std::vector<Record>> m;
    for (auto &r: recs) m[r.date].push_back(r);
    return m;
}

WeatherDay aggregateDaily(const std::string &date, const std::vector<Record> &rs) {
    WeatherDay w{date};
    if (rs.empty()) return w;
    std::vector<double> temps;
    double precip = 0.0, cloud = 0.0;
    for (auto &r: rs) {
        temps.push_back(r.temp_minC);
        temps.push_back(r.temp_maxC);
        precip += r.precipMM;
        cloud += r.cloudiness;
    }
    w.temp_min = *std::min_element(temps.begin(), temps.end());
    w.temp_max = *std::max_element(temps.begin(), temps.end());
    w.temp_avg = std::accumulate(temps.begin(), temps.end(), 0.0) / temps.size();
    w.precip_total = precip;
    w.cloud_avg = cloud / rs.size();
    return w;
}

std::vector<WeatherDay> rolling7(const std::vector<WeatherDay> &v) {
    std::vector<WeatherDay> out;
    for (size_t i = 0; i < v.size(); ++i) {
        int start = i < 6 ? 0 : i - 6;  // up to 7 days
        int cnt = i - start + 1;

        WeatherDay w{v[i].date};
        double sum_min = 0.0, sum_max = 0.0, sum_avg = 0.0;
        double sum_precip = 0.0, sum_cloud = 0.0;

        for (int j = start; j <= (int)i; ++j) {
            sum_min += v[j].temp_min;
            sum_max += v[j].temp_max;
            sum_avg += v[j].temp_avg;
            sum_precip += v[j].precip_total;
            sum_cloud += v[j].cloud_avg;
        }

        w.temp_min = sum_min / cnt;
        w.temp_max = sum_max / cnt;
        w.temp_avg = sum_avg / cnt;
        w.precip_total = sum_precip / cnt;
        w.cloud_avg = sum_cloud / cnt;

        out.push_back(w);
    }
    return out;
}

json handleWeatherRequest(
    const std::string &serviceAHost,
    const std::string &city,
    const std::string &date,
    int days,
    const std::string &unit,
    const std::string &agg,
    SimpleCache &cache
) {
    int d = std::clamp(days,1,10);
    std::string from=date, to=addDays(date,d-1);
    std::string key = city+"|"+from+"|"+std::to_string(d)+"|"+unit+"|"+agg;
    if (auto cached = cache.get(key)) return *cached;

    auto recs = fetchRecordsFromServiceA(serviceAHost, city, from, to);
    auto grouped = groupByDate(recs);
    auto dates = range(from,to);

    std::vector<WeatherDay> daysVec;
    for (auto &dt: dates) {
        auto it = grouped.find(dt);
        daysVec.push_back(aggregateDaily(dt, it==grouped.end()?std::vector<Record>{}:it->second));
    }
    if (agg=="rolling7") daysVec = rolling7(daysVec);

    bool toF = (unit=="F"||unit=="f");
    for (auto &w: daysVec) {
        if (toF) {
            w.temp_min = cToF(w.temp_min);
            w.temp_max = cToF(w.temp_max);
            w.temp_avg = cToF(w.temp_avg);
        }
        w.temp_min=roundTo(w.temp_min);
        w.temp_max=roundTo(w.temp_max);
        w.temp_avg=roundTo(w.temp_avg);
        w.precip_total=roundTo(w.precip_total);
        w.cloud_avg=roundTo(w.cloud_avg);
    }

    json resp;
    resp["city"]=city; resp["unit"]=toF?"F":"C";
    resp["from"]=from; resp["to"]=to;
    resp["days"]=json::array();
    for (auto &w: daysVec)
        resp["days"].push_back({{"date",w.date},{"temp_min",w.temp_min},
            {"temp_max",w.temp_max},{"temp_avg",w.temp_avg},
            {"precip_total",w.precip_total},{"cloud_avg",w.cloud_avg}});
    cache.put(key,resp);
    return resp;
}
