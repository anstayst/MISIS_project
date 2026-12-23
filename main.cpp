#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <array>
#include <queue>
#include<cstdint>
//string_view добавить
using namespace std;
struct Log{
    string date; 
    string time; 
    string method; 
    string url;
    int status;
    double responsTime;
};
struct LogAnalizer{
    uint64_t total=0;
    uint64_t successful=0;
    uint64_t clientError=0;
    uint64_t serverError=0;
    long double totalRequestTime=0.0;//в секундах
    unordered_map<string, uint64_t>urlCounts;
    double maxResponsTime=0.0;
    string SlowestUrl;

    double GetAvResonseTime() const{
        if(total==0){
            return 0.0;
        }
        else{
            return static_cast<double>(totalRequestTime/total);
        }
    }
};
bool isLeapYear(int year){
    return(year%400==0)||(year%4==0 && year%100!=0);
};
bool IsDigits(const string& str){
    if(str.empty()){
        return false;
    }
    for(char a:str){
        if(!(isdigit(static_cast<unsigned char>(a)))){
            return false;
        }
    }
    return true;
};
bool isValidDataTime(Log& log){
    if(log.time.size()!=8 || log.time[2]!=':' || log.time[5]!=':'){
            return false;
    }
    if (log.date.size()!=10 || log.date[4]!='-' || log.date[7]!='-'){
                return false;
    }
    if(!(IsDigits(log.date.substr(0,4)) &&
         IsDigits(log.date.substr(5,2)) &&
         IsDigits(log.date.substr(8,2)))){
            return false; 
    }
    if(!(IsDigits(log.time.substr(0,2)) &&
         IsDigits(log.time.substr(3,2)) &&
         IsDigits(log.time.substr(6,2)))){
            return false;
    }
    int hours=stoi(log.time.substr(0,2));
    int minutes=stoi(log.time.substr(3,2));
    int seconds=stoi(log.time.substr(6,2));
    
    int year=stoi(log.date.substr(0,4));
    int month=stoi(log.date.substr(5,2));
    int day=stoi(log.date.substr(8,2));
    int dayinmounth[]={31,28,31,30,31,31,30,31,30,31};
    if(isLeapYear(year)){
        dayinmounth[1]=29;
    }
    if(!(month>=1 && month<=12) || !(day>=1 && day<dayinmounth[month-1])){
        return false;
    }
    if (!(hours>=0 && hours<=23) || !(minutes>=0 && minutes<=59) || !(seconds>=0 && seconds<=59)){
        return false;
    }
    return true;
};
bool parcerline(const string& line,Log& log){
        istringstream input(line);
        if(!(input>>log.date>>log.time>>log.method>>log.url>>log.status>>log.responsTime)){
            return false;
        }
        else if(input>>log.date>>log.time>>log.method>>log.url>>log.status>>log.responsTime){
            
            if(!isValidDataTime(log)){
                return false;
            }
            if(log.method!="GET" && log.method!="POST" && log.method!="PUT" && log.method!="DELETE"){
                return false;
            }
            if(log.url.empty() || log.url[0]!='/'){
                cout <<"Invalid url"<<endl;
                return false;
            }
            if(log.status<100 || log.status>599){
                cout <<"Invalid status"<<endl;
                return false;
            }
            if(log.responsTime<0 || !isfinite(log.responsTime)){
                cout <<"Invalid respond time"<<endl;
                return false;
            }
            string extra;
            if(input>>extra){
                cout <<"Extra flieds"<<endl;
                return false;
            }
        }
        return true;
};

void Analiz(const Log& log, LogAnalizer& log_analize){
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
    
};
void PrintReport(const LogAnalizer& log_an){
    array<const pair<const string, uint64_t>*, 5>popularUrls;
    cout<<"Total recvests is"<<log_an.total<<endl;
    cout<<"Total succsessful recvests is"<<log_an.successful<<endl;
    cout<<"Total clients errors is"<<log_an.clientError<<endl;
    cout<<"Total server errors is"<<log_an.serverError<<endl;
    cout<<"Total recvests time is"<<log_an.totalRequestTime<<endl;

    using Entry=pair<uint64_t, string>;
    priority_queue<Entry,vector<Entry>,greater<Entry>> topUrls;
    for(const auto& item : log_an.urlCounts){
        topUrls.push({item.second, item.first});
        if (topUrls.size()>5){
            topUrls.pop();
        }
    }
};
double getMedianResponse(){

}
int main(){
    ifstream file("datalog.txt");
    if(!file.is_open()){
        cout<<"Error"<<endl;
        return 1;
    }
    LogAnalizer log_analizer{};
    string line;
    uint64_t invalidLines=0;
    while(getline(file, line)){
        Log log;
        if(parcerline(line, log)){
            Analiz(log, log_analizer);
        }
        else{
            invalidLines++;
        }
    }
    file.close();
    PrintReport(log_analizer);
    return 0;
}