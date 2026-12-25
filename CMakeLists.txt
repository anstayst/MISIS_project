cmake_minimum_required(VERSION 3.20)
project(LogAnalyzer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(
    LogAnalyzer
    src/main.cpp
    src/Histogramm.cpp
    src/Analizer.cpp
    src/Parser.cpp
    src/Report.cpp
)
target_include_directories(LogAnalyzer PRIVATE include)