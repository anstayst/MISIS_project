#pragma once
#include <string>
struct Log{
    std::string date; 
    std::string time; 
    std::string method; 
    std::string url;
    int status;
    double responsTime;
};