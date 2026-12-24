#pragma once
#include<optional>
#include<string>
#include<unordered_map>


class Database {
    public:
    void put(const std::string& key, const std::string& value);
    //here at the end of a method const is for promising that we will not chnage the passing value
    std::optional<std::string> get(const std::string& key) const;
    bool remove(const std::string& key);

    private:
    std::unordered_map<std::string, std::string> store_;
};