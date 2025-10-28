#include "fetch.h"
#include "httplib.h"
#include "nlohmann/json.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using json = nlohmann::json;

std::string urlEncode(const std::string &value) {
    std::ostringstream escaped;
    escaped.fill('0');
    escaped << std::hex;

    for (auto c : value) {
        if (isalnum((unsigned char)c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/') {
            escaped << c;
        } else {
            escaped << '%' << std::uppercase << std::setw(2)
                    << int((unsigned char)c) << std::nouppercase;
        }
    }
    return escaped.str();
}

std::vector<Record> fetchRecordsFromServiceA(
    const std::string& host,
    const std::string& city,
    const std::string& from,
    const std::string& to,
    int page,
    int limit
) {
    std::vector<Record> all;
    try {
        const char* host = std::getenv("SERVICE_A_HOST");
        httplib::Client cli(host);
        cli.set_read_timeout(5, 0); 
        cli.set_connection_timeout(5, 0);

        int current_page = page;
        while (true) {
            std::stringstream path;
            path << "/records?city=" << urlEncode(city)
                 << "&from=" << urlEncode(from)
                 << "&to=" << urlEncode(to)
                 << "&page=" << current_page
                 << "&limit=" << limit;

            auto res = cli.Get(path.str().c_str());
            if (!res) {
                // connection failed
                std::cerr << "fetch: Could not connect to Service A at " << host << "\n";
                break;
            }
            if (res->status != 200) {
                std::cerr << "fetch: Service A returned status " << res->status << "\n";
                break;
            }

            json j = json::parse(res->body, nullptr, false);
            if (!j.is_array()) break;

            if (j.empty()) break;

            for (auto &el : j) {
                Record r;
                
                r.date = el.value("date", el.value("Date", ""));
                r.city = el.value("city", el.value("City", city));
                r.temp_maxC = el.value("temp_maxC", el.value("temp_max", 0.0));
                r.temp_minC = el.value("temp_minC", el.value("temp_min", 0.0));
                r.precipMM = el.value("precipMM", el.value("precip", 0.0));
                r.cloudiness = el.value("cloudiness", 0);
                all.push_back(r);
            }

            if ((int)j.size() < limit) break;
            current_page++;
        }
    } catch (const std::exception &e) {
        std::cerr << "fetch exception: " << e.what() << "\n";
    }
    return all;
}