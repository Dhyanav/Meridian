#include "benchmark/BenchmarkRunner.h"
#include "benchmark/ConfigParser.h"
#include "utils/Logger.h"

#include <exception>
#include <iostream>
#include <string>

namespace {

void printUsage(const char* argv0) {
    std::cout
        << "\nUsage:\n"
        << "  " << argv0 << " [config.json]\n\n"
        << "Examples:\n"
        << "  " << argv0 << "                          # uses configs/default.json\n"
        << "  " << argv0 << " configs/default.json\n"
        << "  " << argv0 << " configs/benchmark_suite.json\n\n"
        << "Output files (written to the 'output.dir' specified in config):\n"
        << "  benchmark_results.csv   — per-run raw metrics\n"
        << "  benchmark_summary.json  — per-algorithm aggregate statistics\n\n"
        << "Visualise results:\n"
        << "  python3 scripts/plot_results.py     results/benchmark_results.csv\n"
        << "  python3 scripts/analyze_benchmarks.py results/benchmark_results.csv\n\n";
}

} // anonymous namespace

int main(int argc, char* argv[]) {
    using namespace meridian;

    Logger::instance().setLevel(LogLevel::INFO);
    Logger::instance().enableConsole(true);

    if (argc > 1) {
        const std::string flag(argv[1]);
        if (flag == "-h" || flag == "--help") {
            printUsage(argv[0]);
            return 0;
        }
    }

    const std::string configPath =
        (argc > 1) ? std::string(argv[1]) : "configs/default.json";

    LOG_INFO("Meridian — Graph Algorithm Benchmarking Framework v1.0.0");
    LOG_INFO("Config: " + configPath);

    try {
        const BenchmarkConfig config = ConfigParser::parseFile(configPath);
        BenchmarkRunner runner(config);
        runner.run();
        return 0;
    } catch (const std::exception& ex) {
        LOG_ERROR(std::string("Fatal: ") + ex.what());
        return 1;
    }
}
