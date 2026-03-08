#include "statistics.h"
#include <algorithm>

void StatisticsCollector::add(const LogEntry& entry) {
    total_++;
    level_counts_[entry.level]++;

    if (entry.level == LogLevel::ERROR || entry.level == LogLevel::FATAL) {
        error_messages_[entry.message]++;
    }

    if (earliest_.empty() || entry.timestamp < earliest_)
        earliest_ = entry.timestamp;
    if (latest_.empty() || entry.timestamp > latest_)
        latest_ = entry.timestamp;
}

LogStatistics StatisticsCollector::build(int top_n) const {
    LogStatistics stats;
    stats.total_lines = total_;
    stats.matched_lines = total_;
    stats.level_counts = level_counts_;
    stats.earliest_timestamp = earliest_;
    stats.latest_timestamp = latest_;

    // Sort error messages by frequency (descending)
    std::vector<std::pair<std::string, int>> sorted(error_messages_.begin(),
                                                     error_messages_.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    if (static_cast<int>(sorted.size()) > top_n)
        sorted.resize(top_n);

    stats.top_messages = std::move(sorted);
    return stats;
}
