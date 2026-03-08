#pragma once

#include "log_entry.h"
#include "statistics.h"
#include <string>
#include <vector>

enum class ExportFormat { CSV, JSON };

class Exporter {
public:
    // Export filtered log entries to a file.
    static bool export_entries(const std::vector<LogEntry>& entries,
                               const std::string& filepath,
                               ExportFormat format);

    // Export computed statistics to a file.
    static bool export_statistics(const LogStatistics& stats,
                                  const std::string& filepath,
                                  ExportFormat format);

    // Render entries to a string (for preview / stdout).
    static std::string entries_to_csv(const std::vector<LogEntry>& entries);
    static std::string entries_to_json(const std::vector<LogEntry>& entries);

    static std::string statistics_to_csv(const LogStatistics& stats);
    static std::string statistics_to_json(const LogStatistics& stats);

private:
    static std::string escape_csv(const std::string& field);
    static std::string escape_json(const std::string& s);
};
