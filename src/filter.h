#pragma once

#include "log_entry.h"
#include <string>
#include <vector>
#include <optional>

struct FilterOptions {
    std::optional<std::string> start_date;   // "YYYY-MM-DD" or "YYYY-MM-DD HH:MM:SS"
    std::optional<std::string> end_date;
    std::optional<LogLevel> level;           // only keep entries at this level
    std::optional<LogLevel> min_level;       // only keep entries >= this severity
    std::optional<std::string> keyword;      // substring search in message
};

class LogFilter {
public:
    explicit LogFilter(const FilterOptions& opts);

    bool matches(const LogEntry& entry) const;

    std::vector<LogEntry> apply(const std::vector<LogEntry>& entries) const;

private:
    FilterOptions opts_;

    static int severity(LogLevel level);
    static bool timestamp_in_range(const std::string& ts,
                                   const std::optional<std::string>& start,
                                   const std::optional<std::string>& end);
};
