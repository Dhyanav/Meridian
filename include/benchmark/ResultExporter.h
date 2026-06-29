#pragma once

#include "utils/Metrics.h"

#include <string>
#include <vector>

namespace meridian {

/// Accumulates per-run Metrics and exports them to CSV and JSON.
///
/// Algorithms and generators never interact with this class directly.
/// BenchmarkRunner is the sole writer; the exported files are consumed by
/// Python visualisation scripts.
class ResultExporter {
public:
    explicit ResultExporter(const std::string& outputDir);

    /// Record one completed benchmark run.
    void addResult(const Metrics& metrics);

    /// Write all accumulated results to a CSV file inside outputDir.
    void exportCSV(const std::string& filename) const;

    /// Write a JSON summary (per-algorithm aggregate statistics) to outputDir.
    void exportJSON(const std::string& filename) const;

    /// Convenience: call both exportCSV and exportJSON.
    void exportAll(const std::string& csvFile, const std::string& jsonFile) const;

    /// Read-only access to raw results (used by tests).
    [[nodiscard]] const std::vector<Metrics>& results() const noexcept;

private:
    void ensureOutputDir() const;

    std::string          m_outputDir;
    std::vector<Metrics> m_results;
};

} // namespace meridian
