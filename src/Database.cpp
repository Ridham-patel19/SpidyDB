#include "Database.h"

Database::Database(const std::string& logPath) : storage_(logPath) {
    storage_.load(store_);  // replay the log on startup
}

void Database::put(const std::string& key, const std::string& value) {
    storage_.appendPut(key, value);  // log first, then memory
    store_[key] = value;
}

std::optional<std::string> Database::get(const std::string& key) const {
    auto it = store_.find(key);
    if (it == store_.end()) return std::nullopt;
    return it->second;
}

bool Database::remove(const std::string& key) {
    if (store_.find(key) == store_.end()) return false;
    storage_.appendDelete(key);
    store_.erase(key);
    return true;
}