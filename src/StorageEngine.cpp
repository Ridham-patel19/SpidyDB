#include "StorageEngine.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>

//here we are declaring constructer and you might see ':' this use for member initializing 
//now you will think why this way why not simply declaring members inside constructer and you can do that 
//but compiler will first initialize members which constructer accepts and then it will run code inside constructer
//so first initializing and then assigning 2 operation also this can go wrong like you can some time  use const id; in 
//class but now if you use normal assining then its initialise and then assing which you cannot do in const it should be assign at a 
//time of initializing right 
//now what move doing here so its fo trasfring a value in to variable instead copying it so we are kind of avvoiding unnecessary copying 

StorageEngine::StorageEngine(std::string path) : path_(std::move(path)){
     auto parent = std::filesystem::path(path_).parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent);
}

void StorageEngine::appendPut(const std::string& key,const std::string& value){

    //here ofstream is for out put file  stream and out is varible here an dit will give us the output stream for a  file 
    //::app is for append so we can append in a file 
            std::ofstream out(path_ , std::ios::app);
//we are appendong in a file 
            out << "PUT " << key << ' ' << value << '\n';
            //here when we do out << it just store data in temp buffer and when we call flush it telss that 
            //store what enever in buffer into file 
    out.flush();
          
    

}

    void StorageEngine::appendDelete(const std::string& key) {
    std::ofstream out(path_, std::ios::app);
    out << "DELETE " << key << '\n';
    out.flush();
}

void StorageEngine::load(std::unordered_map<std::string, std::string>& store) const {
    //gives the input stream from file 
    std::ifstream in(path_);
    if (!in) return; 

    std::string line;
   // will take one line at a time from stream
    while (std::getline(in, line)) {
//create stream from string
        std::istringstream iss(line);
        std::string op, key, value;
        if (!(iss >> op >> key)) continue;

        if (op == "PUT") {
            if (iss >> value) store[key] = value;
        } else if (op == "DELETE") {
            store.erase(key);
        }
    }
}