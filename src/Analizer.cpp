#include "Histogramm.h"
#include "LogAnalizer.h"
#include <cmath>
#include <algorithm>
using namespace std;
bool Analiz(const Log& log, LogAnalizer& log_analize){
    int64_t responseTimeUs=max(int64_t(1), static_cast<int64_t>(llround(log.responsTime * 1000.0)));
    if (!RecordVal(log_analize.responseHistogram, responseTimeUs)){
        return false;
    }
    log_analize.total++;
    log_analize.totalRequestTime+=log.responsTime;
    log_analize.urlCounts[log.url]++;
    if(log.status>=200 && log.status<=299){
        log_analize.successful++;
    }
    else if(log.status>=400 && log.status<=499){
        log_analize.clientError++;
    }
    else if(log.status>=500 && log.status<=599){
        log_analize.serverError++;
    }
    if(log_analize.maxResponsTime<log.responsTime){
        log_analize.maxResponsTime=log.responsTime;
        log_analize.SlowestUrl=log.url;
    } 
    return true;
};
