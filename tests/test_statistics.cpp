#include <gtest/gtest.h>
#include "statistics.h"

static LogEntry make_entry(const std::string& ts, LogLevel level, const std::string& msg) {
    return LogEntry{ ts, level, msg, 0 };
}

TEST(Statistics, EmptyCollector) {
    StatisticsCollector collector;
    auto stats = collector.build();

    EXPECT_EQ(stats.total_lines, 0);
    EXPECT_TRUE(stats.level_counts.empty());
    EXPECT_TRUE(stats.top_messages.empty());
    EXPECT_TRUE(stats.earliest_timestamp.empty());
}

TEST(Statistics, CountsLevelsCorrectly) {
    StatisticsCollector collector;
    collector.add(make_entry("2024-01-01 00:00:00", LogLevel::INFO, "msg1"));
    collector.add(make_entry("2024-01-01 00:00:01", LogLevel::INFO, "msg2"));
    collector.add(make_entry("2024-01-01 00:00:02", LogLevel::ERROR, "err1"));
    collector.add(make_entry("2024-01-01 00:00:03", LogLevel::WARNING, "warn1"));
    collector.add(make_entry("2024-01-01 00:00:04", LogLevel::ERROR, "err2"));

    auto stats = collector.build();

    EXPECT_EQ(stats.total_lines, 5);
    EXPECT_EQ(stats.level_counts[LogLevel::INFO], 2);
    EXPECT_EQ(stats.level_counts[LogLevel::ERROR], 2);
    EXPECT_EQ(stats.level_counts[LogLevel::WARNING], 1);
}

TEST(Statistics, TracksTimeRange) {
    StatisticsCollector collector;
    collector.add(make_entry("2024-06-15 10:00:00", LogLevel::INFO, "a"));
    collector.add(make_entry("2024-06-15 08:00:00", LogLevel::INFO, "b"));
    collector.add(make_entry("2024-06-15 14:00:00", LogLevel::INFO, "c"));

    auto stats = collector.build();

    EXPECT_EQ(stats.earliest_timestamp, "2024-06-15 08:00:00");
    EXPECT_EQ(stats.latest_timestamp, "2024-06-15 14:00:00");
}

TEST(Statistics, TopErrorMessages) {
    StatisticsCollector collector;
    collector.add(make_entry("2024-01-01 00:00:00", LogLevel::ERROR, "Disk full"));
    collector.add(make_entry("2024-01-01 00:00:01", LogLevel::ERROR, "Connection lost"));
    collector.add(make_entry("2024-01-01 00:00:02", LogLevel::ERROR, "Disk full"));
    collector.add(make_entry("2024-01-01 00:00:03", LogLevel::ERROR, "Disk full"));
    collector.add(make_entry("2024-01-01 00:00:04", LogLevel::ERROR, "Connection lost"));
    collector.add(make_entry("2024-01-01 00:00:05", LogLevel::FATAL, "Panic"));
    collector.add(make_entry("2024-01-01 00:00:06", LogLevel::INFO, "Regular msg"));

    auto stats = collector.build(5);

    ASSERT_GE(stats.top_messages.size(), 2u);
    EXPECT_EQ(stats.top_messages[0].first, "Disk full");
    EXPECT_EQ(stats.top_messages[0].second, 3);
    EXPECT_EQ(stats.top_messages[1].first, "Connection lost");
    EXPECT_EQ(stats.top_messages[1].second, 2);
}

TEST(Statistics, TopNLimitsResults) {
    StatisticsCollector collector;
    for (int i = 0; i < 20; i++) {
        collector.add(make_entry("2024-01-01 00:00:00", LogLevel::ERROR,
                                 "Error type " + std::to_string(i)));
    }

    auto stats = collector.build(5);
    EXPECT_LE(stats.top_messages.size(), 5u);
}

TEST(Statistics, InfoMessagesNotInTopErrors) {
    StatisticsCollector collector;
    collector.add(make_entry("2024-01-01 00:00:00", LogLevel::INFO, "Regular msg"));
    collector.add(make_entry("2024-01-01 00:00:01", LogLevel::DEBUG, "Debug msg"));
    collector.add(make_entry("2024-01-01 00:00:02", LogLevel::WARNING, "Warn msg"));

    auto stats = collector.build();
    EXPECT_TRUE(stats.top_messages.empty());
}
