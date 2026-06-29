#pragma once

#include "benchmark/AlgorithmFactory.h"
#include "benchmark/ConfigParser.h"
#include "benchmark/GeneratorFactory.h"
#include "benchmark/ResultExporter.h"
#include "utils/Logger.h"

namespace meridian {

/// Orchestrates the complete benchmarking pipeline.
///
/// Execution order:
///   1. Read BenchmarkConfig (already parsed by ConfigParser).
///   2. Generate the graph via GeneratorFactory.
///   3. For each algorithm × iteration:
///        a. Instantiate algorithm via AlgorithmFactory.
///        b. Run algorithm, collecting Metrics (including wall-clock and RSS).
///        c. Push Metrics into ResultExporter.
///   4. Export CSV + JSON via ResultExporter.
///
/// Algorithms and generators are selected purely by name strings from the
/// config — no recompilation required to switch workloads.
class BenchmarkRunner {
public:
    explicit BenchmarkRunner(const BenchmarkConfig& config);

    /// Execute the full suite.  Logs progress via Logger::instance().
    void run();

    /// Read-only access to the exporter after run() completes.
    [[nodiscard]] const ResultExporter& exporter() const noexcept;

private:
    void runSingleIteration(const Graph&       graph,
                            const std::string& algorithmName,
                            int                iteration);

    BenchmarkConfig m_config;
    ResultExporter  m_exporter;
};

} // namespace meridian
