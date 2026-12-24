#pragma once
#include <string>
#include <unordered_map>

class StorageEngine {
public:
    explicit StorageEngine(std::string path);//you can see that we have  used explicit here you can declare it normally 
    //but now lets see this code StorageEngine s1 = std::string(path); now this should be throwing error but we havenot mentioned
    //explicit then it will accep this cuz c++ internally do constructer conversion like it willl internnally do StorageEngine(std::string(path))
    //explicit stops this 
    void appendPut(const std::string& key, const std::string& value);
    void appendDelete(const std::string& key);
    void load(std::unordered_map<std::string, std::string>& store) const;

private:
    std::string path_;
};