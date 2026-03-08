#pragma once

#include "log_entry.h"
#include <string>
#include <optional>
#include <vector>
#include <functional>

// Expected log format:
//   [YYYY-MM-DD HH:MM:SS] LEVEL message text here
//
// Examples:
//   [2024-01-15 08:23:01] INFO Server started on port 8080
//   [2024-01-15 08:23:45] ERROR Failed to connect to database

class LogParser {
public:
    // Parse a single line into a LogEntry. Returns nullopt if the line
    // doesn't match the expected format.
    static std::optional<LogEntry> parse_line(const std::string& line, int line_number = 0);

    // Parse a whole file, calling the callback for each valid entry.
    // Lines that don't match are silently skipped (counted in skipped_lines).
    // Returns true if the file was read successfully.
    static bool parse_file(const std::string& filepath,
                           std::function<void(LogEntry&&)> on_entry,
                           int& skipped_lines);

    // Convenience: parse an entire file into a vector.
    static std::vector<LogEntry> parse_file(const std::string& filepath, int& skipped_lines);
};
