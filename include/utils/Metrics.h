#pragma once

#include <cstddef>
#include <string>

namespace meridian {

/// Per-algorithm-run performance counters.
///
/// Populated by algorithm implementations during Graph::run() and consumed by
/// BenchmarkRunner / ResultExporter.  reset() brings the object back to a
/// pristine state for reuse across iterations.
struct Metrics {
    // ── Timing ────────────────────────────────────────────────────────────
    double runtimeMs{0.0};

    // ── Memory ────────────────────────────────────────────────────────────
    std::size_t peakMemoryBytes{0};

    // ── Work counters ─────────────────────────────────────────────────────
    std::size_t nodesVisited{0};
    std::size_t edgeRelaxations{0};

    // ── Algorithm-specific results ────────────────────────────────────────
    double      mstWeight{0.0};
    std::size_t bridgeCount{0};
    bool        topoOrderValid{false};

    // ── Context (filled by BenchmarkRunner before passing to algorithm) ───
    std::string algorithmName;
    std::string generatorName;
    int         graphSize{0};
    int         numEdges{0};
    int         iteration{0};
    int         sourceVertex{0};

    // ── Helpers ───────────────────────────────────────────────────────────
    void reset() noexcept;

    [[nodiscard]] static std::string csvHeader();
    [[nodiscard]]        std::string csvRow() const;
};

} // namespace meridian
