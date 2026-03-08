#pragma once

#include "log_entry.h"
#include <string>
#include <vector>
#include <map>

struct LogStatistics {
    int total_lines = 0;
    int matched_lines = 0;
    std::map<LogLevel, int> level_counts;

    // Top N most frequent error/fatal messages
    std::vector<std::pair<std::string, int>> top_messages;

    std::string earliest_timestamp;
    std::string latest_timestamp;
};

class StatisticsCollector {
public:
    void add(const LogEntry& entry);

    // Finalize and return the computed statistics.
    // top_n controls how many "most frequent error messages" to include.
    LogStatistics build(int top_n = 10) const;

private:
    int total_ = 0;
    std::map<LogLevel, int> level_counts_;
    std::map<std::string, int> error_messages_;
    std::string earliest_;
    std::string latest_;
};
