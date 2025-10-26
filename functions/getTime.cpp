
#include <iostream>
#include <random>
#include <string>
#include "functions.hpp"
#include "classes.hpp"
#include <ctime>
// TIME MANAGEMENT //



//"06-09-2025-18:00:00-GMT+1"; is the format we want to return
std::string getTime(){
    time_t timestamp = time(NULL);
    struct tm actualtime = *gmtime(&timestamp);
    int day = actualtime.tm_mday;
    int month = actualtime.tm_mon + 1;
    int year = actualtime.tm_year + 1900;
    int hour = actualtime.tm_hour + 1; // +1 because we are in the UK
    int minute = actualtime.tm_min;
    int second = actualtime.tm_sec;
    if (hour == 24) {
        hour = 00;
    }
    std::string timestampout = std::to_string(day) + "-" + std::to_string(month) + "-" + std::to_string(year) + "-" + std::to_string(hour) + ":" + std::to_string(minute) + ":" + std::to_string(second) + "-GMT+1";
    return timestampout;
}
