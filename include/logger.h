#pragma once

#include <atomic>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace logger {

    enum class Level : int { Debug = 0, Info = 1, Warn = 2, Error = 3, Off = 4 };

    inline const char* level_str(Level lvl) {
        switch (lvl) {
            case Level::Debug: return "DEBUG";
            case Level::Info: return "INFO";
            case Level::Warn: return "WARN";
            case Level::Error: return "ERORR";
            case Level::Off: return "OFF";
        }
        return "INFO ";
    }

    inline std::atomic<Level>& current_level() {
        static std::atomic<Level> lvl{Level::Info};
        return lvl;
    }

    inline void set_level(Level lvl) {
        current_level().store(lvl, std::memory_order_relaxed);
    }

    inline bool enabled(Level msg_level) {
        return static_cast<int>(msg_level) >= static_cast<int>(current_level().load(std::memory_order_relaxed)) &&
            current_level().load(std::memory_order_relaxed) != Level::Off;
    }

    inline std::mutex& mutex() {
        static std::mutex m;
        return m;
    }

    inline std::string timestamp() {
        const auto now = std::chrono::system_clock::now();
        const std::time_t t = std::chrono::system_clock::to_time_t(now);

        std::tm tm{};

        #if defined(_WIN32) 
            localtime_s(&tm, &t);
        #else 
            localtime_r(&t, &tm);
        #endif

        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    inline void write(Level lvl, std::string_view file, int line, std::string_view msg) {
        if (!enabled(lvl)) return;
        std::lock_guard<std::mutex> lock(mutex());
        std::cerr << timestamp()
            << " [" << level_str(lvl) << "] "
            << file << ":" << line << " - "
            << msg << std::endl; 
    }

    inline Level parse_level(std::string_view str) {
        if (str == "debug") return Level::Debug;
        if (str == "info")  return Level::Info;
        if (str == "warn")  return Level::Warn;
        if (str == "error") return Level::Error;
        if (str == "off")   return Level::Off;
        return Level::Info; // default
    }
} // namespace logger

// ---- Convenience macros ----
#ifndef LOG_DEBUG_ENABLED
    #define LOG_DEBUG_ENABLED 0
#endif

#if LOG_DEBUG_ENABLED
    #define LOG_DEBUG(msg) ::logger::write(::logger::Level::Debug, __FILE__, __LINE__, (msg))
#else 
    #define LOG_DEBUG(msg) do{} while(0)
#endif

#define LOG_INFO(msg) ::logger::write(::logger::Level::Info, __FILE__, __LINE__, (msg))
#define LOG_WARN(msg) ::logger::write(::logger::Level::Warn, __FILE__, __LINE__, (msg))
#define LOG_ERROR(msg) ::logger::write(::logger::Level::Error, __FILE__, __LINE__, (msg))