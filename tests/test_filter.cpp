#include <gtest/gtest.h>
#include "filter.h"

static LogEntry make_entry(const std::string& ts, LogLevel level, const std::string& msg) {
    return LogEntry{ ts, level, msg, 0 };
}

TEST(LogFilter, NoFiltersMatchesEverything) {
    FilterOptions opts;
    LogFilter filter(opts);

    auto e = make_entry("2024-01-15 10:00:00", LogLevel::INFO, "Hello");
    EXPECT_TRUE(filter.matches(e));
}

TEST(LogFilter, FilterByExactLevel) {
    FilterOptions opts;
    opts.level = LogLevel::ERROR;
    LogFilter filter(opts);

    EXPECT_TRUE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::ERROR, "Fail")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::INFO, "OK")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::WARNING, "Warn")));
}

TEST(LogFilter, FilterByMinLevel) {
    FilterOptions opts;
    opts.min_level = LogLevel::WARNING;
    LogFilter filter(opts);

    EXPECT_FALSE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::DEBUG, "debug")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::INFO, "info")));
    EXPECT_TRUE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::WARNING, "warn")));
    EXPECT_TRUE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::ERROR, "err")));
    EXPECT_TRUE(filter.matches(
        make_entry("2024-01-15 10:00:00", LogLevel::FATAL, "fatal")));
}

TEST(LogFilter, FilterByStartDate) {
    FilterOptions opts;
    opts.start_date = "2024-06-01";
    LogFilter filter(opts);

    EXPECT_FALSE(filter.matches(
        make_entry("2024-05-31 23:59:59", LogLevel::INFO, "before")));
    EXPECT_TRUE(filter.matches(
        make_entry("2024-06-01 00:00:00", LogLevel::INFO, "on date")));
    EXPECT_TRUE(filter.matches(
        make_entry("2024-07-01 12:00:00", LogLevel::INFO, "after")));
}

TEST(LogFilter, FilterByEndDate) {
    FilterOptions opts;
    opts.end_date = "2024-06-30";
    LogFilter filter(opts);

    EXPECT_TRUE(filter.matches(
        make_entry("2024-06-15 12:00:00", LogLevel::INFO, "within")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-07-01 00:00:00", LogLevel::INFO, "after")));
}

TEST(LogFilter, FilterByDateRange) {
    FilterOptions opts;
    opts.start_date = "2024-03-01 08:00:00";
    opts.end_date = "2024-03-01 08:30:00";
    LogFilter filter(opts);

    EXPECT_TRUE(filter.matches(
        make_entry("2024-03-01 08:15:00", LogLevel::INFO, "in range")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-03-01 07:59:59", LogLevel::INFO, "before")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-03-01 08:30:01", LogLevel::INFO, "after")));
}

TEST(LogFilter, FilterByKeyword) {
    FilterOptions opts;
    opts.keyword = "database";
    LogFilter filter(opts);

    EXPECT_TRUE(filter.matches(
        make_entry("2024-01-01 00:00:00", LogLevel::ERROR, "Failed to connect to database")));
    EXPECT_FALSE(filter.matches(
        make_entry("2024-01-01 00:00:00", LogLevel::ERROR, "Failed to connect to cache")));
}

TEST(LogFilter, CombinedFilters) {
    FilterOptions opts;
    opts.level = LogLevel::ERROR;
    opts.start_date = "2024-06-01";
    opts.keyword = "timeout";
    LogFilter filter(opts);

    EXPECT_TRUE(filter.matches(
        make_entry("2024-06-15 10:00:00", LogLevel::ERROR, "Connection timeout")));

    // Wrong level
    EXPECT_FALSE(filter.matches(
        make_entry("2024-06-15 10:00:00", LogLevel::INFO, "Connection timeout")));

    // Wrong date
    EXPECT_FALSE(filter.matches(
        make_entry("2024-05-15 10:00:00", LogLevel::ERROR, "Connection timeout")));

    // Wrong keyword
    EXPECT_FALSE(filter.matches(
        make_entry("2024-06-15 10:00:00", LogLevel::ERROR, "Connection refused")));
}

TEST(LogFilter, ApplyReturnsFilteredVector) {
    std::vector<LogEntry> entries = {
        make_entry("2024-01-01 00:00:00", LogLevel::INFO, "first"),
        make_entry("2024-01-01 00:00:01", LogLevel::ERROR, "second"),
        make_entry("2024-01-01 00:00:02", LogLevel::WARNING, "third"),
        make_entry("2024-01-01 00:00:03", LogLevel::ERROR, "fourth"),
    };

    FilterOptions opts;
    opts.level = LogLevel::ERROR;
    LogFilter filter(opts);

    auto result = filter.apply(entries);
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].message, "second");
    EXPECT_EQ(result[1].message, "fourth");
}
