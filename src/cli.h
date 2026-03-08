#pragma once

#include "filter.h"
#include "exporter.h"
#include <string>
#include <optional>

struct CliOptions {
    std::string input_file;
    FilterOptions filter;

    std::optional<std::string> output_file;
    ExportFormat export_format = ExportFormat::JSON;

    // What to export: "entries" exports matched log lines, "stats" exports statistics
    std::string export_mode = "stats";

    int top_n = 10;
    bool show_help = false;
    bool verbose = false;
};

// Parse command-line arguments. Returns nullopt on error (message printed to stderr).
std::optional<CliOptions> parse_args(int argc, char* argv[]);

void print_usage(const char* program_name);
