#include "cli.h"
#include <iostream>
#include <cstring>
#include <algorithm>

void print_usage(const char* prog) {
    std::cout
        << "logtool - Log file analysis tool\n\n"
        << "Usage:\n"
        << "  " << prog << " [OPTIONS] <logfile>\n\n"
        << "Options:\n"
        << "  --start=DATE       Only include entries from this date onward\n"
        << "                     (YYYY-MM-DD or \"YYYY-MM-DD HH:MM:SS\")\n"
        << "  --end=DATE         Only include entries up to this date\n"
        << "  --level=LEVEL      Filter by exact log level\n"
        << "                     (DEBUG, INFO, WARNING, ERROR, FATAL)\n"
        << "  --min-level=LEVEL  Filter by minimum severity level\n"
        << "  --keyword=TEXT     Only include entries whose message contains TEXT\n"
        << "  --out=FILE         Export results to a file\n"
        << "  --format=FORMAT    Export format: json (default) or csv\n"
        << "  --export=MODE      What to export: stats (default) or entries\n"
        << "  --top=N            Number of top error messages to show (default: 10)\n"
        << "  --verbose          Show extra details during processing\n"
        << "  --help             Show this help message\n\n"
        << "Examples:\n"
        << "  " << prog << " server.log\n"
        << "  " << prog << " --level=ERROR --out=errors.csv --format=csv server.log\n"
        << "  " << prog << " --start=2024-01-01 --end=2024-01-31 app.log\n"
        << "  " << prog << " --min-level=WARNING --export=entries --out=warnings.json app.log\n";
}

// Helper: extract value from "--key=value" style arguments
static std::optional<std::string> extract_value(const std::string& arg, const std::string& prefix) {
    if (arg.rfind(prefix, 0) == 0) {
        return arg.substr(prefix.size());
    }
    return std::nullopt;
}

std::optional<CliOptions> parse_args(int argc, char* argv[]) {
    CliOptions opts;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            opts.show_help = true;
            return opts;
        }
        if (arg == "--verbose" || arg == "-v") {
            opts.verbose = true;
            continue;
        }

        if (auto val = extract_value(arg, "--start=")) {
            opts.filter.start_date = *val;
        } else if (auto val = extract_value(arg, "--end=")) {
            opts.filter.end_date = *val;
        } else if (auto val = extract_value(arg, "--level=")) {
            std::string upper = *val;
            std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
            LogLevel lvl = string_to_level(upper);
            if (lvl == LogLevel::UNKNOWN) {
                std::cerr << "Error: unknown log level '" << *val << "'\n";
                return std::nullopt;
            }
            opts.filter.level = lvl;
        } else if (auto val = extract_value(arg, "--min-level=")) {
            std::string upper = *val;
            std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
            LogLevel lvl = string_to_level(upper);
            if (lvl == LogLevel::UNKNOWN) {
                std::cerr << "Error: unknown log level '" << *val << "'\n";
                return std::nullopt;
            }
            opts.filter.min_level = lvl;
        } else if (auto val = extract_value(arg, "--keyword=")) {
            opts.filter.keyword = *val;
        } else if (auto val = extract_value(arg, "--out=")) {
            opts.output_file = *val;
        } else if (auto val = extract_value(arg, "--format=")) {
            std::string lower = *val;
            std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            if (lower == "csv") {
                opts.export_format = ExportFormat::CSV;
            } else if (lower == "json") {
                opts.export_format = ExportFormat::JSON;
            } else {
                std::cerr << "Error: unknown format '" << *val << "' (use csv or json)\n";
                return std::nullopt;
            }
        } else if (auto val = extract_value(arg, "--export=")) {
            std::string lower = *val;
            std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            if (lower != "stats" && lower != "entries") {
                std::cerr << "Error: unknown export mode '" << *val << "' (use stats or entries)\n";
                return std::nullopt;
            }
            opts.export_mode = lower;
        } else if (auto val = extract_value(arg, "--top=")) {
            try {
                opts.top_n = std::stoi(*val);
            } catch (...) {
                std::cerr << "Error: --top expects a number\n";
                return std::nullopt;
            }
        } else if (arg[0] == '-') {
            std::cerr << "Error: unknown option '" << arg << "'\n";
            return std::nullopt;
        } else {
            if (!opts.input_file.empty()) {
                std::cerr << "Error: multiple input files not supported\n";
                return std::nullopt;
            }
            opts.input_file = arg;
        }
    }

    if (!opts.show_help && opts.input_file.empty()) {
        std::cerr << "Error: no input file specified\n";
        return std::nullopt;
    }

    return opts;
}
