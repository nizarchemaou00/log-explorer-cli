#include <gtest/gtest.h>
#include <fstream>
#include "log_parser.h"

TEST(LogParser, ParsesValidLine) {
    auto entry = LogParser::parse_line(
        "[2024-01-15 08:23:01] INFO Server started on port 8080", 1);

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->timestamp, "2024-01-15 08:23:01");
    EXPECT_EQ(entry->level, LogLevel::INFO);
    EXPECT_EQ(entry->message, "Server started on port 8080");
    EXPECT_EQ(entry->line_number, 1);
}

TEST(LogParser, ParsesErrorLine) {
    auto entry = LogParser::parse_line(
        "[2024-06-10 14:00:00] ERROR Connection refused", 42);

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->level, LogLevel::ERROR);
    EXPECT_EQ(entry->message, "Connection refused");
    EXPECT_EQ(entry->line_number, 42);
}

TEST(LogParser, ParsesWarningLine) {
    auto entry = LogParser::parse_line(
        "[2024-06-10 14:00:00] WARNING Disk space low");

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->level, LogLevel::WARNING);
}

TEST(LogParser, ParsesWarnAsWarning) {
    auto entry = LogParser::parse_line(
        "[2024-06-10 14:00:00] WARN Disk space low");

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->level, LogLevel::WARNING);
}

TEST(LogParser, ParsesFatalLine) {
    auto entry = LogParser::parse_line(
        "[2024-06-10 14:00:00] FATAL System crash imminent");

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->level, LogLevel::FATAL);
}

TEST(LogParser, RejectsEmptyLine) {
    auto entry = LogParser::parse_line("");
    EXPECT_FALSE(entry.has_value());
}

TEST(LogParser, RejectsMalformedLine) {
    auto entry = LogParser::parse_line("This is not a log line");
    EXPECT_FALSE(entry.has_value());
}

TEST(LogParser, RejectsMissingTimestamp) {
    auto entry = LogParser::parse_line("ERROR Something happened");
    EXPECT_FALSE(entry.has_value());
}

TEST(LogParser, RejectsBadTimestampFormat) {
    auto entry = LogParser::parse_line("[01-15-2024 08:23:01] INFO Bad date");
    EXPECT_FALSE(entry.has_value());
}

TEST(LogParser, ParsesMessageWithSpecialChars) {
    auto entry = LogParser::parse_line(
        "[2024-01-01 00:00:00] ERROR Failed: \"connection\" (timeout=30s)");

    ASSERT_TRUE(entry.has_value());
    EXPECT_EQ(entry->message, "Failed: \"connection\" (timeout=30s)");
}

TEST(LogParser, ParsesFileReturnsEntries) {
    // Write a temporary test file
    std::string path = "/tmp/test_logtool_parser.log";
    {
        std::ofstream f(path);
        f << "[2024-01-01 10:00:00] INFO First line\n";
        f << "garbage line\n";
        f << "[2024-01-01 10:01:00] ERROR Second line\n";
        f << "\n";
        f << "[2024-01-01 10:02:00] DEBUG Third line\n";
    }

    int skipped = 0;
    auto entries = LogParser::parse_file(path, skipped);

    EXPECT_EQ(entries.size(), 3u);
    EXPECT_EQ(skipped, 1);
    EXPECT_EQ(entries[0].level, LogLevel::INFO);
    EXPECT_EQ(entries[1].level, LogLevel::ERROR);
    EXPECT_EQ(entries[2].level, LogLevel::DEBUG);

    std::remove(path.c_str());
}

TEST(LogParser, ParseNonexistentFileReturnsFalse) {
    int skipped = 0;
    bool ok = LogParser::parse_file("/tmp/nonexistent_file_xxxxx.log",
                                    [](LogEntry&&) {}, skipped);
    EXPECT_FALSE(ok);
}
