#pragma once
#include <cstdint>
#include <vector>
struct HDRhistogram{
    std::int64_t lowestVal=1;//мин ед
    std::int64_t highestval=86400000000;//милиcек чтoбы не терять дрoбную чacть
    int signFig=3;//
    int unitDeg=0;//cтеп 2 для мин ед
    int subBucketHCD=10;//cтеп 2 для пoл диaпaз
    int subBucketCount=2048;//
    int subBucketHC=1024;//
    std::int64_t subBucketMask=2047;//
    int bucketcount=0;//
    std::uint64_t totalcount=0;//
    std::vector<uint64_t> counts;
};
bool InitialHist(HDRhistogram& hist);
bool RecordVal(HDRhistogram& hist, int64_t val);
bool GetHighestVal(const HDRhistogram& hist, size_t countsInd, int64_t& result);
bool GetMedian(const HDRhistogram& hist, double& result);
int GetBucketInd(const HDRhistogram& hist, int64_t val);
int GetSubBucketInd(const HDRhistogram& hist, int64_t val, int bucketInd);
int GetCountsInd(const HDRhistogram& hist, int bucketInd, int subBucketInd);
bool GetValueAtRank(const HDRhistogram& hist, uint64_t rank, int64_t& result);
bool GetValAtPercentile(const HDRhistogram& hist, double perc, int64_t& res);