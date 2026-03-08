#pragma once

#include <string>
#include <chrono>
#include <iostream>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL,
    UNKNOWN
};

struct LogEntry {
    std::string timestamp;
    LogLevel level;
    std::string message;
    int line_number = 0;
};

inline std::string level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::FATAL:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

inline LogLevel string_to_level(const std::string& s) {
    if (s == "DEBUG")   return LogLevel::DEBUG;
    if (s == "INFO")    return LogLevel::INFO;
    if (s == "WARNING") return LogLevel::WARNING;
    if (s == "WARN")    return LogLevel::WARNING;
    if (s == "ERROR")   return LogLevel::ERROR;
    if (s == "FATAL")   return LogLevel::FATAL;
    return LogLevel::UNKNOWN;
}
