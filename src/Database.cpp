#include "Database.h"

void Database::put(const std::string& key, const std::string& value ){
    store_[key] = value;
}

std::optional<std::string> Database::get(const std::string& key)const {
    auto it = store_.find(key);
    if(it == store_.end()) return std::nullopt;
    return it->second;
}

bool Database::remove(const std::string& key){
    return store_.erase(key) > 0;
}