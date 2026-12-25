cmake_minimum_required(VERSION 3.20)
project(SpidyDB LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SpidyDB src/main.cpp src/Database.cpp src/StorageEngine.cpp)
# here this means everything in spdyDB can use inlcude 
# but spidyDB dependency wouldnot be able to use it as its PRIVATE
# if it would be publicx then dependency in SPidyDB also would be able use INCCLUDE
target_include_directories(SpidyDB PRIVATE include)
target_compile_options(SpidyDB PRIVATE -Wall -Wextra -Wpedantic)