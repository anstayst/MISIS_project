#include "Parser.h"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
using namespace std;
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
    int dayinmounth[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(isLeapYear(year)){
        dayinmounth[1]=29;
    }
    if(!(month>=1 && month<=12) || !(day>=1 && day<=dayinmounth[month-1])){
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
            if(log.responsTime<0 || !isfinite(log.responsTime) || (log.responsTime>86400000.0)){
                cout <<"Invalid respond time"<<endl;
                return false;
            }
            string extra;
            if(input>>extra){
                cout <<"Extra flieds"<<endl;
                return false;
            }
        return true;
};
