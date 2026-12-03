#include "random_formula.h"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

namespace {

struct Options {
    int num_vars = 50;
    int num_clauses = 200;
    int min_clause_length = 2;
    int max_clause_length = 4;
    int count = 1;
    std::uint32_t seed = std::random_device{}();
    bool has_seed = false;
    std::filesystem::path output;
    std::filesystem::path output_dir = "tests/cnf";
};

int parse_integer(const std::string& value, const std::string& option) {
    std::size_t parsed = 0;
    int result;
    try {
        result = std::stoi(value, &parsed);
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid integer for " + option + ": " + value);
    }
    if (parsed != value.size()) {
        throw std::invalid_argument("Invalid integer for " + option + ": " + value);
    }
    return result;
}

void print_usage(const char* executable) {
    std::cout
        << "Usage: " << executable << " [options]\n"
        << "  --vars N                 Number of variables (default: 50)\n"
        << "  --clauses N              Number of clauses (default: 200)\n"
        << "  --min-clause-length N    Minimum clause length (default: 2)\n"
        << "  --max-clause-length N    Maximum clause length (default: 4)\n"
        << "  --seed N                 Seed for reproducible output\n"
        << "  -o, --output FILE        Output file (when generating one file)\n"
        << "  --count N                Number of files (default: 1)\n"
        << "  --output-dir DIR         Output directory (default: tests/cnf)\n";
}

Options parse_options(int argc, char* argv[]) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--help" || argument == "-h") {
            print_usage(argv[0]);
            std::exit(0);
        }
        if (i + 1 >= argc) {
            throw std::invalid_argument("Missing value for " + argument);
        }
        const std::string value = argv[++i];
        if (argument == "--vars") {
            options.num_vars = parse_integer(value, argument);
        } else if (argument == "--clauses") {
            options.num_clauses = parse_integer(value, argument);
        } else if (argument == "--min-clause-length") {
            options.min_clause_length = parse_integer(value, argument);
        } else if (argument == "--max-clause-length") {
            options.max_clause_length = parse_integer(value, argument);
        } else if (argument == "--seed") {
            const int seed = parse_integer(value, argument);
            options.seed = static_cast<std::uint32_t>(seed);
            options.has_seed = true;
        } else if (argument == "-o" || argument == "--output") {
            options.output = value;
        } else if (argument == "--count") {
            options.count = parse_integer(value, argument);
        } else if (argument == "--output-dir") {
            options.output_dir = value;
        } else {
            throw std::invalid_argument("Unknown option: " + argument);
        }
    }

    if (options.num_vars < 0 || options.num_clauses < 0) {
        throw std::invalid_argument("--vars and --clauses must be non-negative");
    }
    if (options.count < 1) {
        throw std::invalid_argument("--count must be at least 1");
    }
    if (options.min_clause_length < 1 ||
        options.max_clause_length < options.min_clause_length) {
        throw std::invalid_argument("Clause lengths must satisfy 1 <= min <= max");
    }
    if (!options.output.empty() && options.count != 1) {
        throw std::invalid_argument("--output can only be used with --count 1");
    }
    return options;
}

std::filesystem::path unique_path(
    const std::filesystem::path& directory,
    const std::string& base_name
) {
    auto path = directory / (base_name + ".cnf");
    for (int suffix = 1; std::filesystem::exists(path); ++suffix) {
        path = directory / (base_name + " (" + std::to_string(suffix) + ").cnf");
    }
    return path;
}

void write_dimacs(
    const std::filesystem::path& path,
    const Formula& formula,
    int num_vars,
    int max_clause_length
) {
    if (!path.parent_path().empty()) {
        std::filesystem::create_directories(path.parent_path());
    }
    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open output file: " + path.string());
    }

    file << "c Random " << max_clause_length << "-SAT\n"
         << "c vars=" << num_vars << " clauses=" << formula.size() << '\n'
         << "p cnf " << num_vars << ' ' << formula.size() << '\n';
    for (const Clause& clause : formula) {
        for (int literal : clause) {
            file << literal << ' ';
        }
        file << "0\n";
    }
    if (!file) {
        throw std::runtime_error("Failed writing output file: " + path.string());
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const Options options = parse_options(argc, argv);
        std::mt19937 random(options.has_seed ? options.seed : std::random_device{}());

        if (options.output.empty()) {
            std::filesystem::create_directories(options.output_dir);
        }
        for (int i = 0; i < options.count; ++i) {
            std::filesystem::path path;
            if (!options.output.empty()) {
                path = options.output;
            } else {
                const std::string suffix = options.count > 1
                    ? "_" + std::to_string(i + 1)
                    : "";
                const std::string base_name =
                    "random_" + std::to_string(options.num_vars) + "_" +
                    std::to_string(options.num_clauses) + suffix;
                path = unique_path(options.output_dir, base_name);
            }

            const Formula formula = generate_random_formula(
                options.num_vars,
                options.num_clauses,
                options.min_clause_length,
                options.max_clause_length,
                random
            );
            write_dimacs(path, formula, options.num_vars, options.max_clause_length);
            std::cout << "Generated: " << path.string() << '\n'
                      << "  Variables: " << options.num_vars
                      << ", Clauses: " << formula.size() << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
