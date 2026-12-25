#pragma once
#include "Log.h"
#include "Histogramm.h"
#include <cstdint>
#include <string>
#include <unordered_map>
struct LogAnalizer{
    std::uint64_t total=0;
    std::uint64_t successful=0;
    std::uint64_t clientError=0;
    std::uint64_t serverError=0;
    long double totalRequestTime=0.0;//в cекундaх
    std::unordered_map<std::string, std::uint64_t>urlCounts;
    double maxResponsTime=0.0;
    std::string SlowestUrl;
    HDRhistogram responseHistogram;
    double GetAvResonseTime() const{
        if(total==0){
            return 0.0;
        }
        else{
            return static_cast<double>(totalRequestTime/total);
        }
    }
};
bool Analiz(const Log& log, LogAnalizer& log_analize);