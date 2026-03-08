#include "filter.h"
#include <algorithm>

LogFilter::LogFilter(const FilterOptions& opts) : opts_(opts) {}

int LogFilter::severity(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return 0;
        case LogLevel::INFO:    return 1;
        case LogLevel::WARNING: return 2;
        case LogLevel::ERROR:   return 3;
        case LogLevel::FATAL:   return 4;
        default:                return -1;
    }
}

bool LogFilter::timestamp_in_range(const std::string& ts,
                                   const std::optional<std::string>& start,
                                   const std::optional<std::string>& end) {
    // Timestamps are in "YYYY-MM-DD HH:MM:SS" format, so lexicographic
    // comparison works correctly for date ranges.
    if (start && ts < *start) return false;
    if (end && ts > *end) return false;
    return true;
}

bool LogFilter::matches(const LogEntry& entry) const {
    if (!timestamp_in_range(entry.timestamp, opts_.start_date, opts_.end_date))
        return false;

    if (opts_.level && entry.level != *opts_.level)
        return false;

    if (opts_.min_level && severity(entry.level) < severity(*opts_.min_level))
        return false;

    if (opts_.keyword) {
        if (entry.message.find(*opts_.keyword) == std::string::npos)
            return false;
    }

    return true;
}

std::vector<LogEntry> LogFilter::apply(const std::vector<LogEntry>& entries) const {
    std::vector<LogEntry> result;
    for (const auto& entry : entries) {
        if (matches(entry)) {
            result.push_back(entry);
        }
    }
    return result;
}
