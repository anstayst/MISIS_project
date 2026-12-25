#include "LogAnalizer.h"
#include<iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
void PrintReport(const LogAnalizer& log_an){
    cout<<"Total recvests is "<<log_an.total<<endl;
    cout<<"Total succsessful recvests is "<<log_an.successful<<endl;
    cout<<"Total clients errors is "<<log_an.clientError<<endl;
    cout<<"Total server errors is "<<log_an.serverError<<endl;
    cout<<"Total recvests time is "<<log_an.totalRequestTime<<endl;
    cout <<"Average response time is "<<log_an.GetAvResonseTime()<<endl;

    int64_t p50, p95, p99;
    cout << "\nResponse Time Percentiles\n";
    if (GetValAtPercentile(log_an.responseHistogram, 50, p50)){
        cout<<"P50: "<<p50 / 1000.0<<" ms\n";
    }
    if (GetValAtPercentile(log_an.responseHistogram, 95, p95)){
        cout<<"P95: "<<p95/1000.0<<" ms\n";
    }
    if (GetValAtPercentile(log_an.responseHistogram, 99, p99)){
        cout<<"P99: "<<p99/1000.0<<" ms\n";
    }

    using Entry=pair<uint64_t, string>;
    priority_queue<Entry,vector<Entry>,greater<Entry>> topUrls;
    for(const auto& item : log_an.urlCounts){
        topUrls.push({item.second, item.first});
        if (topUrls.size()>5){
            topUrls.pop();
        }
    }
    vector<Entry> sortedUrls;
    while (!topUrls.empty()){
        sortedUrls.push_back(topUrls.top());
        topUrls.pop();
    }
    reverse(sortedUrls.begin(), sortedUrls.end());
    cout << "\nTop 5 URLs:\n";
    int flag=1;
    for (const auto& item : sortedUrls){
        cout<<flag<<". "<<item.second<<"-" <<item.first<<" requests"<<endl;
        flag++;
    }
    cout << "\nSlowest request:\n";
    if (!log_an.SlowestUrl.empty()){
        cout<<"URL: "<<log_an.SlowestUrl<<endl;
        cout<<"Response time: "<<log_an.maxResponsTime<<endl;
    }
    else{
        cout<<"No requests available"<<endl;
    }
};
