#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Dijkstra's single-source shortest-path algorithm (binary min-heap).
///
/// Complexity: O((V + E) log V)
///
/// Produces:
///   distances    — shortest distance from source to every vertex.
///   predecessors — shortest-path tree predecessor array.
///   visitOrder   — vertices in order of settlement.
///
/// Sets result.valid = false and returns immediately when the graph contains
/// negative-weight edges.
class Dijkstra final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "Dijkstra"; }
};

} // namespace meridian
