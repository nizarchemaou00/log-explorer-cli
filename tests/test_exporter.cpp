#include <gtest/gtest.h>
#include "exporter.h"
#include <fstream>
#include <sstream>

TEST(Exporter, EntriesToCsvFormat) {
    std::vector<LogEntry> entries = {
        {"2024-01-01 10:00:00", LogLevel::INFO, "Server started", 1},
        {"2024-01-01 10:01:00", LogLevel::ERROR, "Connection failed", 2},
    };

    std::string csv = Exporter::entries_to_csv(entries);

    EXPECT_NE(csv.find("line,timestamp,level,message"), std::string::npos);
    EXPECT_NE(csv.find("1,2024-01-01 10:00:00,INFO,Server started"), std::string::npos);
    EXPECT_NE(csv.find("2,2024-01-01 10:01:00,ERROR,Connection failed"), std::string::npos);
}

TEST(Exporter, EntriesToJsonFormat) {
    std::vector<LogEntry> entries = {
        {"2024-01-01 10:00:00", LogLevel::INFO, "Started", 1},
    };

    std::string json = Exporter::entries_to_json(entries);

    EXPECT_NE(json.find("\"timestamp\": \"2024-01-01 10:00:00\""), std::string::npos);
    EXPECT_NE(json.find("\"level\": \"INFO\""), std::string::npos);
    EXPECT_NE(json.find("\"message\": \"Started\""), std::string::npos);
}

TEST(Exporter, CsvEscapesCommasInMessages) {
    std::vector<LogEntry> entries = {
        {"2024-01-01 10:00:00", LogLevel::ERROR, "Failed, retrying", 1},
    };

    std::string csv = Exporter::entries_to_csv(entries);
    EXPECT_NE(csv.find("\"Failed, retrying\""), std::string::npos);
}

TEST(Exporter, JsonEscapesQuotes) {
    std::vector<LogEntry> entries = {
        {"2024-01-01 10:00:00", LogLevel::ERROR, "Key \"value\" error", 1},
    };

    std::string json = Exporter::entries_to_json(entries);
    EXPECT_NE(json.find("Key \\\"value\\\" error"), std::string::npos);
}

TEST(Exporter, StatisticsToJsonFormat) {
    LogStatistics stats;
    stats.total_lines = 100;
    stats.matched_lines = 50;
    stats.earliest_timestamp = "2024-01-01 00:00:00";
    stats.latest_timestamp = "2024-01-31 23:59:59";
    stats.level_counts[LogLevel::INFO] = 30;
    stats.level_counts[LogLevel::ERROR] = 20;
    stats.top_messages = {{"Disk full", 10}, {"Timeout", 5}};

    std::string json = Exporter::statistics_to_json(stats);

    EXPECT_NE(json.find("\"total_lines\": 100"), std::string::npos);
    EXPECT_NE(json.find("\"matched_lines\": 50"), std::string::npos);
    EXPECT_NE(json.find("\"INFO\": 30"), std::string::npos);
    EXPECT_NE(json.find("\"Disk full\""), std::string::npos);
}

TEST(Exporter, ExportEntriesToFile) {
    std::vector<LogEntry> entries = {
        {"2024-01-01 10:00:00", LogLevel::INFO, "Test", 1},
    };

    std::string path = "/tmp/test_logtool_export.json";
    bool ok = Exporter::export_entries(entries, path, ExportFormat::JSON);
    EXPECT_TRUE(ok);

    std::ifstream f(path);
    std::stringstream buf;
    buf << f.rdbuf();
    std::string content = buf.str();

    EXPECT_NE(content.find("\"level\": \"INFO\""), std::string::npos);

    std::remove(path.c_str());
}

TEST(Exporter, ExportToInvalidPathFails) {
    std::vector<LogEntry> entries;
    bool ok = Exporter::export_entries(entries, "/nonexistent/dir/file.json",
                                       ExportFormat::JSON);
    EXPECT_FALSE(ok);
}
