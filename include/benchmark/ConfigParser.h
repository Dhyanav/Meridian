#pragma once

#include "core/GraphGenerator.h"   // GeneratorConfig

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace meridian {

/// Aggregated benchmark run descriptor loaded from a JSON config file.
struct BenchmarkConfig {
    // Generator
    std::string   generator{"RandomGraph"};
    GeneratorConfig generatorConfig{};

    // Algorithms to benchmark (in order)
    std::vector<std::string> algorithms{"BFS"};

    // Run control
    int  iterations{5};
    int  sourceVertex{0};
    bool verbose{false};

    // Output paths
    std::string outputDir{"results"};
    std::string csvFilename{"benchmark_results.csv"};
    std::string jsonFilename{"benchmark_summary.json"};
};

/// Parses BenchmarkConfig from a JSON file on disk or from a pre-loaded
/// nlohmann::json object.  Unknown keys are silently ignored to allow
/// forward-compatible config files.
class ConfigParser {
public:
    [[nodiscard]] static BenchmarkConfig parseFile(const std::string& path);
    [[nodiscard]] static BenchmarkConfig parseJson(const nlohmann::json& j);

private:
    [[nodiscard]] static GeneratorConfig parseGeneratorConfig(const nlohmann::json& j);
};

} // namespace meridian
