// TimeUtils.cpp
#include <iostream>
using namespace std;
#include <string>
//Zeiten-Funktionen
#include <chrono>  // Für moderne Zeit-Funktionen
using namespace std::chrono;
#include <ctime>   // Für klassische Zeit-Funktionen
#include <iomanip> // Für Formatierung
#include <sstream> // Für String-Konvertierung
#include <thread> // für countdown sleep_for
#include "TimeUtils.h"

milliseconds ms(500);
seconds s(10);
minutes m(2);
hours h(1);
// days d(18);
// months mo(8);
// years ye(1981);
auto gesamtms = s + m;   // 130 Sekunden
auto gesamthms = h + m + s; // 1 Stunde, 2 Minuten, 10 Sekunden

// Wandelt einen system_clock::time_point in einen formatierten Zeitstring Format: DD.MM.YYYY HH:MM:SS 
std::string format_time(const std::chrono::system_clock::time_point& tp)
{
	std::time_t tt = std::chrono::system_clock::to_time_t(tp);
	std::tm local{};
#if defined(_MSC_VER)
	localtime_s(&local, &tt);
#else
	local = *std::localtime(&tt);
#endif
	std::ostringstream oss;
	oss << std::put_time(&local, "%d.%m.%Y %H:%M:%S");
	return oss.str();
}

// Datum validieren
bool istSchaltjahr(int jahr) {
	return (jahr % 4 == 0 && jahr % 100 != 0) || (jahr % 400 == 0);
}
int tageImMonat(int monat, int jahr) {
	switch (monat) {
	case 1: case 3: case 5: case 7:
	case 8: case 10: case 12:
		return 31;
	case 4: case 6: case 9: case 11:
		return 30;
	case 2:
		return istSchaltjahr(jahr) ? 29 : 28;
	default:
		return 0;
	}
}
bool istGueltigesDatum(const Datum& d) {
	if (d.jahr < 1 || d.jahr >3000) return false;
	if (d.monat < 1 || d.monat > 12) return false;
	if (d.tag < 1 || d.tag > tageImMonat(d.monat, d.jahr)) return false;
	return true;
}

// Zeit ausgeben
void timeoutput() {
	// Modern (empfohlen)
	auto jetzt = std::chrono::system_clock::now();
	// Klassisch
	time_t jetztKlassisch = time(nullptr);
	time_t jetztstr = std::chrono::system_clock::to_time_t(jetzt); // Modern - in String umwandeln
	// Ausgeben
	time_t jetztt = std::chrono::system_clock::to_time_t(jetzt);
	std::tm tm_jetzt;
#if defined(_MSC_VER)
	localtime_s(&tm_jetzt, &jetztt);
#else
	localtime_r(&starttimet, &tm_start);
#endif
	std::cout << "time now:		" << std::put_time(&tm_jetzt, "%d.%m.%Y %H:%M:%S") << std::endl;
}

// Stoppuhr
void stopwatch() {
	cout << "starttime gesetzt\n";
	auto starttime = system_clock::now();
	cout << "Taste drücken um Stoppuhr zu stoppen\n";
	cin.get();
	auto endtime = system_clock::now();
	auto durationtime = endtime - starttime;
	// Ausgeben
	time_t starttimet = std::chrono::system_clock::to_time_t(starttime);
	std::tm tm_start;
#if defined(_MSC_VER)
	localtime_s(&tm_start, &starttimet);
#else
	localtime_r(&starttimet, &tm_start);
#endif
	std::cout << "starttime:	" << std::put_time(&tm_start, "%d.%m.%Y %H:%M:%S") << std::endl;

	time_t endtimet = std::chrono::system_clock::to_time_t(endtime);
	std::tm tm_end;
#if defined(_MSC_VER)
	localtime_s(&tm_end, &endtimet);
#else
	localtime_r(&endtimet, &tm_end);
#endif
	std::cout << "endtime:	" << std::put_time(&tm_end, "%d.%m.%Y %H:%M:%S") << std::endl;

	// Dauer als HH:MM:SS.mmm (Millisekunden)
	auto dur_ms = std::chrono::duration_cast<std::chrono::milliseconds>(durationtime).count();
	long hours = static_cast<long>(dur_ms / 3600000);
	long minutes = static_cast<long>((dur_ms % 3600000) / 60000);
	long seconds = static_cast<long>((dur_ms % 60000) / 1000);
	long milliseconds = static_cast<long>(dur_ms % 1000);
	std::ostringstream oss;
	oss << std::setfill('0') << std::setw(2) << hours << ":"
		<< std::setw(2) << minutes << ":"
		<< std::setw(2) << seconds << "."
		<< std::setw(3) << milliseconds;
	std::cout << "Dauer:		" << oss.str() << " (HH:MM:SS.mmm)\n";
}

// countdown Timer
int coutdown_timermillisec(int countdown_milliseconds) {
	auto starttime = std::chrono::system_clock::now();
	cout << "Countdown startete um:\t" << format_time(starttime) << " von " << countdown_milliseconds << " Millisekunden\n";
	for (int i = countdown_milliseconds; i > 0; i -= 1000) {
		cout << i << " ms...\n";
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}
	auto endtime = std::chrono::system_clock::now();
	cout << "Countdown endete um:\t" << format_time(endtime) << " von " << countdown_milliseconds << " Millisekunden\n";
	
	return 0;
}

int countdown_timersec(int countdown_seconds) {
	auto starttime = std::chrono::system_clock::now();
	cout << "Countdown startete um:\t" << format_time(starttime) << " von " << countdown_seconds << " Sekunden\n";
	for (int i = countdown_seconds; i > 0; --i) {
		cout << i << "...\n";
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	auto endtime = std::chrono::system_clock::now();
	cout << "Countdown endete um:\t" << format_time(endtime) << " von " << countdown_seconds << " Sekunden\n";
	return 0;
}

int countdown_timermin(int countdown_minutes) {
	auto starttime = std::chrono::system_clock::now();
	cout << "Countdown startete um:\t" << format_time(starttime) << " von " << countdown_minutes << " Minuten\n";
	for (int i = countdown_minutes; i > 0; --i) {
		cout << i << " Minuten...\n";
		std::this_thread::sleep_for(std::chrono::minutes(1));
	}
	auto endtime = std::chrono::system_clock::now();
	cout << "Countdown endete um:\t" << format_time(endtime) << " von " << countdown_minutes << " Minuten\n";
	return 0;
}

int countdown_timerstd(int countdown_hours) {
	auto starttime = std::chrono::system_clock::now();
	cout << "Countdown startete um:\t" << format_time(starttime) << " von " << countdown_hours << " Stunden\n";
	for (int i = countdown_hours; i > 0; --i) {
		cout << i << " ´Stunden...\n";
		std::this_thread::sleep_for(std::chrono::hours(1));
	}
	auto endtime = std::chrono::system_clock::now();
	cout << "Countdown endete um:\t" << format_time(endtime) << " von " << countdown_hours << " Stunden\n";
	return 0;
}

// datum einlesen (cin)
Datum timeinputdate() {
	Datum d{};
	while (true) {
		std::cout << "Tag eingeben (0 = Abbruch): ";
		std::cin >> d.tag;
		if (d.tag == 0) break;
		std::cout << "Monat eingeben: ";
		std::cin >> d.monat;
		std::cout << "Jahr eingeben: ";
		std::cin >> d.jahr;
		if (istGueltigesDatum(d)) {
			return d;
		}

		std::cout << "Ungueltiges Datum! Bitte erneut eingeben.\noder 0, 0, 0 um abzubrechen\n\n";
	}

	// Abbruch-Kennzeichnung
	return Datum{ 0, 0, 0 };
}

int calculate_age(const Datum& bday)
{
	// aktueller Zeitpunkt
	auto now = std::chrono::system_clock::now();
	// time_point -> time_t
	std::time_t tt = std::chrono::system_clock::to_time_t(now);
	std::tm local{};
#ifdef _WIN32
	localtime_s(&local, &tt);
#else
	local = *std::localtime(&tt);
#endif

	int currentYear = local.tm_year + 1900;
	int currentMonth = local.tm_mon + 1;
	int currentDay = local.tm_mday;
	int age = currentYear - bday.jahr;
	// Geburtstag dieses Jahr noch nicht erreicht?
	if (currentMonth < bday.monat ||
		(currentMonth == bday.monat && currentDay < bday.tag))
	{
		age--;
	}

	// Sicherheitsnetz (z. B. Geburtstagsdatum in der Zukunft)
	if (age < 0) age = 0;

	return age;
}

// Datum & Zeit von Benutzer einlesen (cin)
void timeinputdatetime() {
	int tag, monat, jahr, stunde, minute, sekunde;
	std::cout << "Tag eingeben: ";
	std::cin >> tag;
	std::cout << "Monat eingeben: ";
	std::cin >> monat;
	std::cout << "Jahr eingeben: ";
	std::cin >> jahr;
	std::cout << "Stunde eingeben: ";
	std::cin >> stunde;
	std::cout << "Minute eingeben: ";
	std::cin >> minute;
	std::cout << "Sekunde eingeben: ";
	std::cin >> sekunde;
}

// Zeit von Benutzer einlesen (cin)
void timeinput() {
	int stunde, minute, sekunde;
	std::cout << "Stunde eingeben: ";
	std::cin >> stunde;
	std::cout << "Minute eingeben: ";
	std::cin >> minute;
	std::cout << "Sekunde eingeben: ";
	std::cin >> sekunde;
}
