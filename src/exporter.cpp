#include "exporter.h"
#include <fstream>
#include <sstream>

std::string Exporter::escape_csv(const std::string& field) {
    if (field.find(',') == std::string::npos &&
        field.find('"') == std::string::npos &&
        field.find('\n') == std::string::npos) {
        return field;
    }
    std::string escaped = "\"";
    for (char c : field) {
        if (c == '"') escaped += "\"\"";
        else escaped += c;
    }
    escaped += "\"";
    return escaped;
}

std::string Exporter::escape_json(const std::string& s) {
    std::string result;
    for (char c : s) {
        switch (c) {
            case '"':  result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n";  break;
            case '\r': result += "\\r";  break;
            case '\t': result += "\\t";  break;
            default:   result += c;
        }
    }
    return result;
}

// --- CSV formatting ---

std::string Exporter::entries_to_csv(const std::vector<LogEntry>& entries) {
    std::ostringstream out;
    out << "line,timestamp,level,message\n";
    for (const auto& e : entries) {
        out << e.line_number << ","
            << e.timestamp << ","
            << level_to_string(e.level) << ","
            << escape_csv(e.message) << "\n";
    }
    return out.str();
}

std::string Exporter::statistics_to_csv(const LogStatistics& stats) {
    std::ostringstream out;
    out << "metric,value\n";
    out << "total_lines," << stats.total_lines << "\n";
    out << "matched_lines," << stats.matched_lines << "\n";
    out << "time_range," << escape_csv(stats.earliest_timestamp + " to " + stats.latest_timestamp) << "\n";

    for (const auto& [level, count] : stats.level_counts) {
        out << level_to_string(level) << "," << count << "\n";
    }

    if (!stats.top_messages.empty()) {
        out << "\ntop_error_messages\n";
        out << "message,count\n";
        for (const auto& [msg, count] : stats.top_messages) {
            out << escape_csv(msg) << "," << count << "\n";
        }
    }

    return out.str();
}

// --- JSON formatting ---

std::string Exporter::entries_to_json(const std::vector<LogEntry>& entries) {
    std::ostringstream out;
    out << "[\n";
    for (size_t i = 0; i < entries.size(); i++) {
        const auto& e = entries[i];
        out << "  {\n"
            << "    \"line\": " << e.line_number << ",\n"
            << "    \"timestamp\": \"" << escape_json(e.timestamp) << "\",\n"
            << "    \"level\": \"" << level_to_string(e.level) << "\",\n"
            << "    \"message\": \"" << escape_json(e.message) << "\"\n"
            << "  }";
        if (i + 1 < entries.size()) out << ",";
        out << "\n";
    }
    out << "]\n";
    return out.str();
}

std::string Exporter::statistics_to_json(const LogStatistics& stats) {
    std::ostringstream out;
    out << "{\n";
    out << "  \"total_lines\": " << stats.total_lines << ",\n";
    out << "  \"matched_lines\": " << stats.matched_lines << ",\n";
    out << "  \"time_range\": {\n"
        << "    \"from\": \"" << escape_json(stats.earliest_timestamp) << "\",\n"
        << "    \"to\": \"" << escape_json(stats.latest_timestamp) << "\"\n"
        << "  },\n";

    out << "  \"level_counts\": {\n";
    size_t idx = 0;
    for (const auto& [level, count] : stats.level_counts) {
        out << "    \"" << level_to_string(level) << "\": " << count;
        if (++idx < stats.level_counts.size()) out << ",";
        out << "\n";
    }
    out << "  },\n";

    out << "  \"top_error_messages\": [\n";
    for (size_t i = 0; i < stats.top_messages.size(); i++) {
        const auto& [msg, count] = stats.top_messages[i];
        out << "    { \"message\": \"" << escape_json(msg) << "\", \"count\": " << count << " }";
        if (i + 1 < stats.top_messages.size()) out << ",";
        out << "\n";
    }
    out << "  ]\n";
    out << "}\n";

    return out.str();
}

// --- File export ---

bool Exporter::export_entries(const std::vector<LogEntry>& entries,
                               const std::string& filepath,
                               ExportFormat format) {
    std::ofstream file(filepath);
    if (!file.is_open()) return false;

    if (format == ExportFormat::CSV)
        file << entries_to_csv(entries);
    else
        file << entries_to_json(entries);

    return file.good();
}

bool Exporter::export_statistics(const LogStatistics& stats,
                                  const std::string& filepath,
                                  ExportFormat format) {
    std::ofstream file(filepath);
    if (!file.is_open()) return false;

    if (format == ExportFormat::CSV)
        file << statistics_to_csv(stats);
    else
        file << statistics_to_json(stats);

    return file.good();
}
