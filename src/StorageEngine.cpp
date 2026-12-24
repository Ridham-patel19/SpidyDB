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