#include "log_parser.h"
#include <fstream>
#include <sstream>
#include <regex>

static const std::regex LOG_REGEX(
    R"(\[(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2})\]\s+(DEBUG|INFO|WARNING|WARN|ERROR|FATAL)\s+(.+))"
);

std::optional<LogEntry> LogParser::parse_line(const std::string& line, int line_number) {
    if (line.empty() || line[0] != '[') {
        return std::nullopt;
    }

    std::smatch match;
    if (!std::regex_match(line, match, LOG_REGEX)) {
        return std::nullopt;
    }

    LogEntry entry;
    entry.timestamp = match[1].str();
    entry.level = string_to_level(match[2].str());
    entry.message = match[3].str();
    entry.line_number = line_number;
    return entry;
}

bool LogParser::parse_file(const std::string& filepath,
                           std::function<void(LogEntry&&)> on_entry,
                           int& skipped_lines) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    skipped_lines = 0;
    std::string line;
    int line_num = 0;

    while (std::getline(file, line)) {
        line_num++;
        auto entry = parse_line(line, line_num);
        if (entry) {
            on_entry(std::move(*entry));
        } else if (!line.empty()) {
            skipped_lines++;
        }
    }

    return true;
}

std::vector<LogEntry> LogParser::parse_file(const std::string& filepath, int& skipped_lines) {
    std::vector<LogEntry> entries;
    parse_file(filepath, [&entries](LogEntry&& e) {
        entries.push_back(std::move(e));
    }, skipped_lines);
    return entries;
}
