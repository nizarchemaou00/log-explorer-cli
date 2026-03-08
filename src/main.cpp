#include "cli.h"
#include "log_parser.h"
#include "filter.h"
#include "statistics.h"
#include "exporter.h"

#include <iostream>
#include <filesystem>
#include <chrono>
#include <iomanip>

namespace fs = std::filesystem;

static void print_separator() {
    std::cout << std::string(60, '-') << "\n";
}

static void print_statistics(const LogStatistics& stats, const CliOptions& opts) {
    print_separator();
    std::cout << "  Log Analysis Report\n";
    print_separator();

    std::cout << "  Total entries analysed : " << stats.matched_lines << "\n";

    if (!stats.earliest_timestamp.empty()) {
        std::cout << "  Time range            : " << stats.earliest_timestamp
                  << "  ->  " << stats.latest_timestamp << "\n";
    }

    std::cout << "\n  Level breakdown:\n";
    LogLevel levels[] = { LogLevel::DEBUG, LogLevel::INFO, LogLevel::WARNING,
                          LogLevel::ERROR, LogLevel::FATAL };
    for (auto lvl : levels) {
        auto it = stats.level_counts.find(lvl);
        int count = (it != stats.level_counts.end()) ? it->second : 0;
        if (count > 0) {
            std::cout << "    " << std::left << std::setw(10) << level_to_string(lvl)
                      << " : " << count << "\n";
        }
    }

    if (!stats.top_messages.empty()) {
        std::cout << "\n  Top " << stats.top_messages.size()
                  << " most frequent error/fatal messages:\n";
        for (size_t i = 0; i < stats.top_messages.size(); i++) {
            const auto& [msg, count] = stats.top_messages[i];
            std::cout << "    " << (i + 1) << ". (" << count << "x) " << msg << "\n";
        }
    }

    print_separator();
}

int main(int argc, char* argv[]) {
    auto maybe_opts = parse_args(argc, argv);
    if (!maybe_opts) {
        std::cerr << "Run with --help for usage information.\n";
        return 1;
    }
    auto opts = *maybe_opts;

    if (opts.show_help) {
        print_usage(argv[0]);
        return 0;
    }

    if (!fs::exists(opts.input_file)) {
        std::cerr << "Error: file not found: " << opts.input_file << "\n";
        return 1;
    }
    if (!fs::is_regular_file(opts.input_file)) {
        std::cerr << "Error: not a regular file: " << opts.input_file << "\n";
        return 1;
    }

    auto start_time = std::chrono::high_resolution_clock::now();

    // Parse the log file
    int skipped = 0;
    auto entries = LogParser::parse_file(opts.input_file, skipped);

    int total_parsed = static_cast<int>(entries.size());

    if (opts.verbose) {
        std::cout << "Parsed " << total_parsed << " valid entries ("
                  << skipped << " lines skipped).\n";
    }

    // Apply filters
    LogFilter filter(opts.filter);
    auto filtered = filter.apply(entries);

    if (opts.verbose && total_parsed != static_cast<int>(filtered.size())) {
        std::cout << "After filtering: " << filtered.size() << " entries.\n";
    }

    // Compute statistics on the filtered set
    StatisticsCollector collector;
    for (const auto& entry : filtered) {
        collector.add(entry);
    }
    auto stats = collector.build(opts.top_n);
    stats.total_lines = total_parsed;

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // Display results
    print_statistics(stats, opts);

    if (skipped > 0) {
        std::cout << "  Note: " << skipped << " line(s) did not match the expected format.\n";
        print_separator();
    }

    std::cout << "  Processed in " << duration.count() << " ms.\n";

    // Export if requested
    if (opts.output_file) {
        bool ok;
        if (opts.export_mode == "entries") {
            ok = Exporter::export_entries(filtered, *opts.output_file, opts.export_format);
        } else {
            ok = Exporter::export_statistics(stats, *opts.output_file, opts.export_format);
        }

        if (ok) {
            std::cout << "  Results exported to " << *opts.output_file << "\n";
        } else {
            std::cerr << "  Error: could not write to " << *opts.output_file << "\n";
            return 1;
        }
    }

    return 0;
}
