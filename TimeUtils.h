#ifndef TimeUtils_H
#define TimeUtils_H

// Deklariere die Funktion, die in TimeFormelsammlung.cpp definiert ist

struct Datum {
	int tag;
	int monat;
	int jahr;
};

void timeoutput();
void stopwatch();
int coutdown_timermillisec(int countdown_milliseconds);
int countdown_timersec(int countdown_seconds);	
int countdown_timermin(int countdown_minutes);
int countdown_timerstd(int countdown_hours);
// int countdown_timerday(int countdown_days);
Datum timeinputdate();
int calculate_age(const Datum& bday);


void timeinput();

#endif 
#pragma once
#include <chrono>
#include <string>

std::string format_time(const std::chrono::system_clock::time_point& tp);