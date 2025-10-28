#include "controller.h"
#include "service.h"
#include "nlohmann/json.hpp"
#include <iostream>

using json = nlohmann::json;

void setupRoutes(httplib::Server &svr, const std::string &serviceAHost, SimpleCache &cache) {
    svr.Get(R"(/weather/(.+))", [&](const httplib::Request &req, httplib::Response &res){
        std::string city = req.matches[1];
        auto dateIt = req.params.find("date");
        if (dateIt==req.params.end()) {
            res.status=400;
            res.set_content(R"({"error":"Missing 'date' param"})","application/json");
            return;
        }
        std::string date = dateIt->second;
        int days=5;
        if (auto it=req.params.find("days"); it!=req.params.end())
            try{days=std::stoi(it->second);}catch(...){}
        std::string unit="C", agg="daily";
        if (auto it=req.params.find("unit"); it!=req.params.end()) unit=it->second;
        if (auto it=req.params.find("agg"); it!=req.params.end()) agg=it->second;

        json out = handleWeatherRequest(serviceAHost, city, date, days, unit, agg, cache);
        res.set_content(out.dump(4),"application/json");
    });
}
