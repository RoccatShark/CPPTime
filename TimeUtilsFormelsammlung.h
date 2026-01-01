#pragma once
#include <chrono>
#include <string>
#include <ctime>

namespace TimeUtils {

    using Clock = std::chrono::system_clock;
    using Timestamp = Clock::time_point;
    using Duration = std::chrono::milliseconds;

    // Basisfunktionen
    Timestamp now();
    std::string format_datetime(const Timestamp& ts); // "dd.MM.YYYY HH:MM:SS"
    std::string format_date(const Timestamp& ts);     // "dd.MM.YYYY"
    std::string format_time(const Timestamp& ts);     // "HH:MM:SS"
    std::string format_duration(Duration d);          // "HH:MM:SS.mmm"

    // Erstellen/Parsen
    Timestamp make_timestamp_from_ymd(int year, int month, int day); // Mit 00:00:00
    bool parse_datetime_ddmmyyyy_hhmmss(const std::string& s, Timestamp& out); // erwartet "dd.MM.YYYY HH:MM:SS"

    // Hilfsfunktionen
    std::tm to_tm(const Timestamp& ts); // lokale tm
    int years_between(const Timestamp& birth, const Timestamp& now_ts);

    // Timer-Klasse
    struct Timer {
        Timestamp start_;
        Timer();
        void restart();
        Duration elapsed() const;
        std::string get_start_time() const;
    };

    // vorhandene einfache Hilfen (bleiben kompatibel)
    std::string get_current_time();
    std::string get_current_date();
    std::string get_current_datetime();
    void wait_for_keypress();

} // namespace TimeUtils