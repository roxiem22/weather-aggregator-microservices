#ifndef CACHE_H
#define CACHE_H

#include <string>
#include <unordered_map>
#include <mutex>
#include <optional>          
#include <nlohmann/json.hpp>

class SimpleCache {
private:
    std::unordered_map<std::string, nlohmann::json> cache;
    std::mutex mtx;

public:
    void put(const std::string& key, const nlohmann::json& value);
    std::optional<nlohmann::json> get(const std::string& key);
    void clear();
};

#endif // CACHE_H