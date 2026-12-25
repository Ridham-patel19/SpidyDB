
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

#include "Database.h"


//here toupper() would make single character upper case at a time that is why
//we are usinh transform and last argument is lamda function and [] is for when you need to 
//use any outside varible 
//also toupper just take unsign character 
static std::string toUpper(std::string& s){
    std::transform(s.begin() , s.end() , s.begin(),
[](unsigned char c){ return std::toupper(c); });

return s;
}

int main() {
 Database db("data/data.log");
    std::cout << "Welcome to SpidyDB!\n";

    std::string line;
    while(true){
        std::cout << "\nspidy>";

        if(!std::getline(std::cin , line)) break;

        std::istringstream iss(line);
        std::string cmd;
        if(!(iss>>cmd)) continue;
        cmd = toUpper(cmd);

        if(cmd == "PUT"){
            std::string key , value;
            if(!(iss>>key>>value)){
                std::cout<<"Usage: PUT key value\n";
                continue;
            }
            db.put(key , value);
            std::cout<<"OK\n";
        }else if (cmd == "GET") {
            std::string key;
            if (!(iss >> key)) { std::cout << "Usage: GET key\n"; continue; }
            auto result = db.get(key);
            //here * will go to that variable and this varibale either have actual value
            //or nullopt so this * is saying that go this varible and go that address which is 
            //stored inside this varible and give that . * called dereference operator
            std::cout << (result ? *result : "NOT FOUND") << "\n";
        } else if (cmd == "DELETE") {
            std::string key;
            if (!(iss >> key)) { std::cout << "Usage: DELETE key\n"; continue; }
            std::cout << (db.remove(key) ? "OK" : "NOT FOUND") << "\n";
        } else if (cmd == "EXIT") {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Unknown command\n";
        }


    }
   
}
