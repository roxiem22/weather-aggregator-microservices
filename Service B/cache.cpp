#include "cache.h"
#include <optional>   
#include <iostream>       
#include <mutex>

std::optional<nlohmann::json> SimpleCache::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = cache.find(key);
    if (it != cache.end()) {
        std::cout << "[cache] HIT for key: " << key << "\n";
        return it->second;
    }
    std::cout << "[cache] MISS for key: " << key << "\n";
    return std::nullopt;
}

void SimpleCache::put(const std::string& key, const nlohmann::json& value) {
    std::lock_guard<std::mutex> lock(mtx);
    cache[key] = value;
    std::cout << "[cache] Stored key: " << key << "\n";
}

void SimpleCache::clear() {
    std::lock_guard<std::mutex> lock(mtx);
    cache.clear();
}
