#include <cstdint>
#include "Histogramm.h"
#include <bit>
#include <cmath>
using namespace std;
bool InitialHist(HDRhistogram& hist){
    if(hist.lowestVal<=0||hist.highestval<hist.lowestVal||hist.signFig<1||hist.signFig>5){
        return false;
    }
    hist.unitDeg=0;
    hist.subBucketHCD=static_cast<int>(ceil(log2(2.0*pow(10.0,hist.signFig))))-1;
    hist.subBucketCount=1<<(hist.subBucketHCD+1);
    hist.subBucketHC=hist.subBucketCount/2;
    hist.subBucketMask=hist.subBucketCount-1;
    int bucket=0;
    while((static_cast<uint64_t>(hist.subBucketCount)<< bucket)<=static_cast<uint64_t>(hist.highestval)){
        bucket++;
    }
    hist.bucketcount=bucket;
    while((static_cast<uint64_t>(hist.subBucketCount)<<bucket)<=static_cast<uint64_t>(hist.highestval)){
        bucket++;
    }
    hist.bucketcount=bucket;
    size_t countLength=static_cast<size_t>(hist.bucketcount+2)*hist.subBucketHC;
    hist.counts.assign(countLength, 0);
    hist.totalcount=0;
    return true;
};
bool RecordVal(HDRhistogram& hist, int64_t val){
    if (val<hist.lowestVal || val>hist.highestval){
        return false;
    }
    int bucketInd=GetBucketInd(hist, val);
    int subBucketInd=GetSubBucketInd(hist,val,bucketInd);
    int countsInd=GetCountsInd(hist, bucketInd,subBucketInd);
    if(countsInd<0||static_cast<size_t>(countsInd)>=hist.counts.size()){
        return false;
    }
    hist.counts[countsInd]++;
    hist.totalcount++;
    return true;
};
bool GetHighestVal(const HDRhistogram& hist, size_t countsInd, int64_t& result){
    if (countsInd>=hist.counts.size()){
        return false;
    }
    int bucketInd;
    int subBucketInd;
    if(countsInd<2*hist.subBucketHC){
        bucketInd=0;
        subBucketInd=static_cast<int>(countsInd);
    }
    else{
        bucketInd=static_cast<int>(countsInd/hist.subBucketHC)-1;
        subBucketInd=static_cast<int>(countsInd)-bucketInd*hist.subBucketHC;
    }
    int shift=bucketInd+hist.unitDeg;
    if(shift<0 || shift>=63){
        return false;
    }
    uint64_t upper=((static_cast<uint64_t>(subBucketInd)+1)<<shift)-1;
    result=static_cast<uint64_t>(min(upper, static_cast<uint64_t>(hist.highestval)));
    return true;
};
bool GetMedian(const HDRhistogram& hist, double& result){
    if (hist.totalcount==0){
        return false;
    }
    int64_t leftVal;
    int64_t rightVal;
    uint64_t middle=hist.totalcount/2;
    if (hist.totalcount%2==1){
        if (!GetValueAtRank(hist, middle + 1, leftVal)){
            return false;
        }
        result=static_cast<double>(leftVal);
    }
    else{
        if (!GetValueAtRank(hist, middle, leftVal) || !GetValueAtRank(hist, middle + 1, rightVal)){
            return false;
        }
        result=(static_cast<double>(leftVal)+static_cast<double>(rightVal))/2.0;
    }
    return true;
};
int GetBucketInd(const HDRhistogram& hist, int64_t val){//нoмер бoльшегo диaпoз
    uint64_t maskVal=static_cast<uint64_t>(val)|static_cast<uint64_t>(hist.subBucketMask);//!!!!
    return static_cast<int>(bit_width(maskVal))-hist.unitDeg-hist.subBucketHCD-1;
};
int GetSubBucketInd(const HDRhistogram& hist, int64_t val, int bucketInd){
    return static_cast<int>(val>>(bucketInd+hist.unitDeg));
};
int GetCountsInd(const HDRhistogram& hist, int bucketInd, int subBucketInd){
    int bucketBaseInd=(bucketInd+1)*hist.subBucketHC;
    int offset=subBucketInd-hist.subBucketHC;
    return bucketBaseInd+offset;
};
bool GetValueAtRank(const HDRhistogram& hist, uint64_t rank, int64_t& result){
    if(hist.totalcount==0 ||rank==0|| rank>hist.totalcount){
        return false;
    }
    uint64_t accumulated = 0;
    for(size_t i=0; i<hist.counts.size(); i++){
        accumulated+=hist.counts[i];
        if (accumulated>=rank) {
            return GetHighestVal(hist, i, result);
        }
    }
    return false;
};
bool GetValAtPercentile(const HDRhistogram& hist, double perc, int64_t& res){
    if (hist.totalcount==0 || !isfinite(perc) || perc<0.0 || perc>100.0){
        return false;
    }
    uint64_t target=static_cast<uint64_t>(ceil(static_cast<long double>(perc)*hist.totalcount/100.0L));
    target=max(uint64_t(1), target);
    uint64_t accum=0;
    for (size_t i=0; i<hist.counts.size(); i++){
        accum+=hist.counts[i];
        if (accum>=target){
            return GetHighestVal(hist, i, res);
        }
    }
    return false;
};

