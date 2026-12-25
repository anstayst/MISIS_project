
#include <iostream>
#include <fstream>
#include <string>
#include "Log.h"
#include "Histogramm.h"
#include "LogAnalizer.h"
#include "Parser.h"
#include "Report.h"
using namespace std;
int main(){
    LogAnalizer analyzer;
    if (!InitialHist(analyzer.responseHistogram)) {
        cerr << "Failed to initialize histogram" << endl;
        return 1;
    }
    ifstream file("LogFiles/TestFileBig(1).txt");
    if (!file.is_open()) {
        cerr << "Cannot open file" << endl;
        return 1;
    }
    string line;
    uint64_t invalidLines=0;
    uint64_t lineNumber=0;
    while (getline(file, line)){
        lineNumber++;
        Log log;
        if(parcerline(line, log)){
            if (!Analiz(log, analyzer)){
                invalidLines++;
            }
        }
        else{
            invalidLines++;
        }
    }
    file.close();
    cout << "Log Analysis:" << endl;
    PrintReport(analyzer);
    cout << "\nInvalid lines: " << invalidLines << endl;
    cout << "Total lines read: " << lineNumber << endl;
    return 0;
}
