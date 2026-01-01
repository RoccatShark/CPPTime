#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <chrono>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace TimeUtils {

    // ============================================================================
    // 1. AKTUELLE ZEIT ERMITTELN
    // ============================================================================

    // Aktuelle Zeit als system_clock Zeitpunkt
    inline auto getCurrentTime() {
        return std::chrono::system_clock::now();
    }

    // Aktuelle Zeit als time_t (Unix-Timestamp)
    inline std::time_t getCurrentTimeT() {
        return std::time(nullptr);
    }

    // Aktuelle Zeit in Millisekunden seit Epoch
    inline long long getCurrentMillis() {
        auto now = std::chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
    }

    // ============================================================================
    // 2. ZEITPUNKT ZU STRING KONVERTIEREN
    // ============================================================================

    // Zeitpunkt zu lesbarem String (Format: YYYY-MM-DD HH:MM:SS)
    inline std::string timePointToString(const std::chrono::system_clock::time_point& tp) {
        std::time_t time = std::chrono::system_clock::to_time_t(tp);
        std::tm tm = *std::localtime(&time);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    // Zeitpunkt zu String mit benutzerdefiniertem Format
    inline std::string timePointToString(const std::chrono::system_clock::time_point& tp,
        const std::string& format) {
        std::time_t time = std::chrono::system_clock::to_time_t(tp);
        std::tm tm = *std::localtime(&time);
        std::ostringstream oss;
        oss << std::put_time(&tm, format.c_str());
        return oss.str();
    }

    // Aktuelle Zeit als String
    inline std::string getCurrentTimeString(const std::string& format = "%Y-%m-%d %H:%M:%S") {
        return timePointToString(getCurrentTime(), format);
    }

    // ============================================================================
    // 3. ZEITDAUER MESSEN
    // ============================================================================

    // Einfache Timer-Klasse für Zeitmessungen
    class Timer {
    private:
        std::chrono::high_resolution_clock::time_point start_time;

    public:
        Timer() : start_time(std::chrono::high_resolution_clock::now()) {}

        void reset() {
            start_time = std::chrono::high_resolution_clock::now();
        }

        // Verstrichene Zeit in Millisekunden
        double elapsedMilliseconds() const {
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_time);
            return duration.count() / 1000.0;
        }

        // Verstrichene Zeit in Sekunden
        double elapsedSeconds() const {
            return elapsedMilliseconds() / 1000.0;
        }

        // Verstrichene Zeit in Mikrosekunden
        long long elapsedMicroseconds() const {
            auto end = std::chrono::high_resolution_clock::now();
            return std::chrono::duration_cast<std::chrono::microseconds>(end - start_time).count();
        }
    };

    // ============================================================================
    // 4. ZEITDAUERN ERSTELLEN UND KONVERTIEREN
    // ============================================================================

    // Zeitdauer in verschiedenen Einheiten erstellen
    inline auto seconds(long long s) {
        return std::chrono::seconds(s);
    }

    inline auto milliseconds(long long ms) {
        return std::chrono::milliseconds(ms);
    }

    inline auto minutes(long long m) {
        return std::chrono::minutes(m);
    }

    inline auto hours(long long h) {
        return std::chrono::hours(h);
    }

    // Zeitdauer zwischen zwei Zeitpunkten
    template<typename Duration = std::chrono::milliseconds>
    inline long long durationBetween(const std::chrono::system_clock::time_point& start,
        const std::chrono::system_clock::time_point& end) {
        return std::chrono::duration_cast<Duration>(end - start).count();
    }

    // ============================================================================
    // 5. ZEITPUNKTE MANIPULIEREN
    // ============================================================================

    // Zeitdauer zu Zeitpunkt addieren
    template<typename Duration>
    inline auto addDuration(const std::chrono::system_clock::time_point& tp,
        const Duration& duration) {
        return tp + duration;
    }

    // Zeitdauer von Zeitpunkt subtrahieren
    template<typename Duration>
    inline auto subtractDuration(const std::chrono::system_clock::time_point& tp,
        const Duration& duration) {
        return tp - duration;
    }

    // Tage zu aktuellem Zeitpunkt addieren
    inline auto addDays(int days) {
        return getCurrentTime() + std::chrono::hours(24 * days);
    }

    // ============================================================================
    // 6. ZEITKOMPONENTEN EXTRAHIEREN
    // ============================================================================

    struct DateTimeComponents {
        int year;
        int month;      // 1-12
        int day;        // 1-31
        int hour;       // 0-23
        int minute;     // 0-59
        int second;     // 0-59
        int weekday;    // 0=Sonntag, 6=Samstag
    };

    inline DateTimeComponents getComponents(const std::chrono::system_clock::time_point& tp) {
        std::time_t time = std::chrono::system_clock::to_time_t(tp);
        std::tm tm = *std::localtime(&time);

        return DateTimeComponents{
            tm.tm_year + 1900,
            tm.tm_mon + 1,
            tm.tm_mday,
            tm.tm_hour,
            tm.tm_min,
            tm.tm_sec,
            tm.tm_wday
        };
    }

    // ============================================================================
    // 7. ZEITVERGLEICHE
    // ============================================================================

    // Prüfen ob Zeitpunkt in der Zukunft liegt
    inline bool isFuture(const std::chrono::system_clock::time_point& tp) {
        return tp > getCurrentTime();
    }

    // Prüfen ob Zeitpunkt in der Vergangenheit liegt
    inline bool isPast(const std::chrono::system_clock::time_point& tp) {
        return tp < getCurrentTime();
    }

    // ============================================================================
    // 8. SLEEP / WARTEN
    // ============================================================================

    // Thread für gegebene Millisekunden schlafen legen
    inline void sleepMs(long long milliseconds) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }

    // Thread für gegebene Sekunden schlafen legen
    inline void sleepSeconds(long long seconds) {
        std::this_thread::sleep_for(std::chrono::seconds(seconds));
    }

    // Bis zu einem bestimmten Zeitpunkt warten
    inline void sleepUntil(const std::chrono::system_clock::time_point& tp) {
        std::this_thread::sleep_until(tp);
    }

    // ============================================================================
    // 9. FORMATIERUNGS-HILFSFUNKTIONEN
    // ============================================================================

    // Dauer in lesbare Form umwandeln (z.B. "2h 15m 30s")
    inline std::string formatDuration(std::chrono::milliseconds ms) {
        auto hours = std::chrono::duration_cast<std::chrono::hours>(ms);
        ms -= hours;
        auto minutes = std::chrono::duration_cast<std::chrono::minutes>(ms);
        ms -= minutes;
        auto seconds = std::chrono::duration_cast<std::chrono::seconds>(ms);

        std::ostringstream oss;
        bool hasOutput = false;

        if (hours.count() > 0) {
            oss << hours.count() << "h";
            hasOutput = true;
        }
        if (minutes.count() > 0) {
            if (hasOutput) oss << " ";
            oss << minutes.count() << "m";
            hasOutput = true;
        }
        if (seconds.count() > 0 || !hasOutput) {
            if (hasOutput) oss << " ";
            oss << seconds.count() << "s";
        }

        return oss.str();
    }

} // namespace TimeUtils

#endif // TIME_UTILS_H