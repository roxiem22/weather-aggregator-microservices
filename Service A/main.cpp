#include <cstring>  
#include <cstdlib> 
#include <cstdio>
#include <vector>
#include <iostream>
#include <fstream>
#include <chrono>
#include <string>
#include "data_read.h"
#include "db_operations.h"
#include "httplib.h"
#include <nlohmann/json.hpp>

unsigned long computeChecksum(const std::string &data) {
    unsigned long checksum = 0;
    for (unsigned char c : data) checksum += c;
    return checksum;
}

int main() {

    initializeDatabase(); 

    httplib::Server svr; 

    svr.Post("/ingest/csv", [](const httplib::Request &req, httplib::Response &res) { 
        auto start = std::chrono::high_resolution_clock::now();

        if (req.body.empty()) {
            res.status = 400;
            res.set_content("{\"error\": \"Empty request body\"}", "application/json");
            return;
        }

        std::string tempFilename = "Meteologica_vacante_ProgramadorBackend_202510_datos.csv";
        std::ofstream tmp(tempFilename);
        tmp << req.body;
        tmp.close();

        int inserted = 0, rejected = 0;
        unsigned long checksum = computeChecksum(req.body);

        std::vector<Record> records = readCSV(tempFilename, inserted, rejected);

        insertRecordsToDB(records);

        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        nlohmann::json response = {
            {"rows_inserted", inserted},
            {"rows_rejected", rejected},
            {"elapsed_ms", elapsed_ms},
            {"file_checksum", checksum}
        };

        res.set_content(response.dump(4), "application/json");
    });

    svr.Get("/cities", [](const httplib::Request &req, httplib::Response &res) {
        std::vector<std::string> cities = getAvailableCities();
        nlohmann::json response = cities;
        res.set_content(response.dump(4), "application/json");
    });

    svr.Get("/records", [](const httplib::Request &req, httplib::Response &res) {
    
    auto city_it = req.params.find("city");
    auto from_it = req.params.find("from");
    auto to_it = req.params.find("to");

    if (city_it == req.params.end() || from_it == req.params.end() || to_it == req.params.end()) {
        res.status = 400;
        res.set_content("{\"error\": \"Missing required query parameters\"}", "application/json");
        return;
    }

    std::string city = city_it->second;
    std::string from = from_it->second;
    std::string to = to_it->second;

    // pagination
    int page = 1;
    int limit = 10;

    auto page_it = req.params.find("page");
    auto limit_it = req.params.find("limit");

    if (page_it != req.params.end()) page = std::stoi(page_it->second);
    if (limit_it != req.params.end()) limit = std::stoi(limit_it->second);

    int offset = (page - 1) * limit;

    // fetch records from DB
    std::vector<Record> records = getRecords(city, from, to, limit, offset);

    // convert to JSON
    nlohmann::json response = nlohmann::json::array();
    for (const auto &rec : records) {
        response.push_back({
            {"date", rec.date},
            {"city", rec.city},
            {"temp_maxC", rec.temp_maxC},
            {"temp_minC", rec.temp_minC},
            {"precipMM", rec.precipMM},
            {"cloudiness", rec.cloudiness}
        });
    }

    res.set_content(response.dump(4), "application/json");
});

    std::cout << "Server running on http://localhost:8081\n";
    svr.listen("0.0.0.0", 8081);
    return 0;


}
