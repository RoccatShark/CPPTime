#include "TimeUtils.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <iostream>

namespace TU = TimeUtils;
using namespace std::chrono;

namespace TimeUtils {

    Timestamp now() {
        return Clock::now();
    }

    std::tm to_tm(const Timestamp& ts) {
        std::time_t tt = Clock::to_time_t(ts);
        std::tm local = *std::localtime(&tt);
        return local;
    }

    std::string format_datetime(const Timestamp& ts) {
        std::tm local = to_tm(ts);
        std::ostringstream oss;
        oss << std::put_time(&local, "%d.%m.%Y %H:%M:%S");
        return oss.str();
    }

    std::string format_date(const Timestamp& ts) {
        std::tm local = to_tm(ts);
        std::ostringstream oss;
        oss << std::put_time(&local, "%d.%m.%Y");
        return oss.str();
    }

    std::string format_time(const Timestamp& ts) {
        std::tm local = to_tm(ts);
        std::ostringstream oss;
        oss << std::put_time(&local, "%H:%M:%S");
        return oss.str();
    }

    std::string format_duration(Duration d) {
        using ms = std::chrono::milliseconds;
        using sec = std::chrono::seconds;
        auto total_ms = d.count();
        long long hours = total_ms / (1000LL * 60 * 60);
        long long minutes = (total_ms / (1000LL * 60)) % 60;
        long long seconds = (total_ms / 1000LL) % 60;
        long long millis = total_ms % 1000LL;

        std::ostringstream oss;
        oss << (hours < 10 ? "0" : "") << hours << ":"
            << (minutes < 10 ? "0" : "") << minutes << ":"
            << (seconds < 10 ? "0" : "") << seconds << "."
            << std::setw(3) << std::setfill('0') << millis;
        return oss.str();
    }

    // Erzeugt einen Timestamp aus Jahr/Monat/Tag in lokaler Zeit (00:00:00)
    Timestamp make_timestamp_from_ymd(int year, int month, int day) {
        std::tm tm = {};
        tm.tm_year = year - 1900;
        tm.tm_mon = month - 1;
        tm.tm_mday = day;
        tm.tm_hour = 0;
        tm.tm_min = 0;
        tm.tm_sec = 0;
        tm.tm_isdst = -1; // mktime bestimmt DST
        std::time_t tt = std::mktime(&tm); // lokale Zeit
        return Clock::from_time_t(tt);
    }

    // Parse z.B. "31.12.2024 23:59:59"
    bool parse_datetime_ddmmyyyy_hhmmss(const std::string& s, Timestamp& out) {
        std::tm tm = {};
        std::istringstream iss(s);
        iss >> std::get_time(&tm, "%d.%m.%Y %H:%M:%S");
        if (iss.fail()) return false;
        tm.tm_isdst = -1;
        std::time_t tt = std::mktime(&tm);
        out = Clock::from_time_t(tt);
        return true;
    }

    // Berechnet volle Jahre zwischen birth und now_ts (korrigiert nach Monat/Tag)
    int years_between(const Timestamp& birth, const Timestamp& now_ts) {
        std::tm tb = to_tm(birth);
        std::tm tn = to_tm(now_ts);
        int years = tn.tm_year - tb.tm_year;
        if ((tn.tm_mon < tb.tm_mon) || (tn.tm_mon == tb.tm_mon && tn.tm_mday < tb.tm_mday)) {
            years -= 1;
        }
        return years;
    }

    // Timer
    Timer::Timer() : start_(now()) {}
    void Timer::restart() { start_ = now(); }
    /*
    Timer::Duration Timer::elapsed() const {
        auto diff = std::chrono::duration_cast<Duration>(now() - start_);
        return diff;
    }
    */

    std::string Timer::get_start_time() const {
        return format_datetime(start_);
    }

    // vorhandene, einfache Hilfen (erhalten)
    std::string get_current_time() {
        return format_time(now());
    }
    std::string get_current_date() {
        return format_date(now());
    }
    std::string get_current_datetime() {
        return format_datetime(now());
    }
    void wait_for_keypress() {
        std::cout << "Taste drücken...\n";
        std::cin.get();
    }

} // namespace TimeUtils