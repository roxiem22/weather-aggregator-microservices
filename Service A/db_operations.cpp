#include <pqxx/pqxx>
#include <vector>
#include <iostream>
#include <string>
#include <cstring>
#include "data_read.h"

void initializeDatabase() {
    try {
        const char* host = std::getenv("POSTGRES_HOST");
        if (!host) host = "localhost"; // fallback for local testing

        pqxx::connection C("host=" + std::string(host) +
                           " dbname=meteologica user=postgres password=12345");
        pqxx::work W(C);

        W.exec(
            "CREATE TABLE IF NOT EXISTS weather ("
            "id SERIAL PRIMARY KEY, "
            "date DATE NOT NULL, "
            "city VARCHAR(100) NOT NULL, "
            "temp_max DOUBLE PRECISION, "
            "temp_min DOUBLE PRECISION, "
            "precip DOUBLE PRECISION, "
            "cloudiness INT)"
        );

        W.commit();
        std::cout << "Database initialized" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error initializing database: " << e.what() << std::endl;
    }
}

void insertRecordsToDB(const std::vector<Record>& records) {
    try {
        const char* host = std::getenv("POSTGRES_HOST");
        if (!host) host = "localhost"; 
        pqxx::connection C("dbname=meteologica user=postgres password=12345 host=" + std::string(host));

        pqxx::work W(C);
        for (const auto& record : records) {
            W.exec_params(
                "INSERT INTO weather (date, city, temp_max, temp_min, precip, cloudiness) "
                "VALUES ($1, $2, $3, $4, $5, $6)",
                record.date,
                record.city,
                record.temp_maxC,
                record.temp_minC,
                record.precipMM,
                record.cloudiness
            );
        }
        W.commit();
    } catch (const std::exception& e) {
        std::cerr << "Error inserting records: " << e.what() << std::endl;
    }
}

std::vector<std::string> getAvailableCities() {
    std::vector<std::string> cities;
    try {
        const char* host = std::getenv("POSTGRES_HOST");
        if (!host) host = "localhost"; 
        pqxx::connection C("dbname=meteologica user=postgres password=12345 host=" + std::string(host));

        pqxx::work W(C);

        pqxx::result R = W.exec("SELECT DISTINCT city FROM weather ORDER BY city ASC");

        for (const auto& row : R) {
            cities.push_back(row["city"].c_str());
        }

        W.commit();
    } catch (const std::exception& e) {
        std::cerr << "Error fetching cities: " << e.what() << std::endl;
    }
    return cities;
}

std::vector<Record> getRecords(const std::string &city,
                               const std::string &from,
                               const std::string &to,
                               int limit,
                               int offset) {
    std::vector<Record> records;
    try {
        const char* host = std::getenv("POSTGRES_HOST");
        if (!host) host = "localhost"; 
        pqxx::connection C("dbname=meteologica user=postgres password=12345 host=" + std::string(host));

        pqxx::work W(C);

        pqxx::result R = W.exec_params(
            "SELECT date, city, temp_max, temp_min, precip, cloudiness "
            "FROM weather "
            "WHERE city = $1 AND date BETWEEN $2 AND $3 "
            "ORDER BY date "
            "LIMIT $4 OFFSET $5",
            city, from, to, limit, offset
        );

        for (auto row : R) {
            Record rec;
            rec.date = row["date"].c_str();
            rec.city = row["city"].c_str();
            rec.temp_maxC = row["temp_max"].as<double>();
            rec.temp_minC = row["temp_min"].as<double>();
            rec.precipMM = row["precip"].as<double>();
            rec.cloudiness = row["cloudiness"].as<int>();
            records.push_back(rec);
        }

        W.commit();
    } catch (const std::exception &e) {
        std::cerr << "Error retrieving records: " << e.what() << std::endl;
    }

    return records;
}
