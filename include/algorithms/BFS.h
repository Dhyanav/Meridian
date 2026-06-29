#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Breadth-First Search.
///
/// Produces:
///   visitOrder   — vertices in BFS discovery order.
///   distances    — hop-count distance from source to every reachable vertex.
///   predecessors — shortest-path tree predecessor array.
///
/// Unreachable vertices retain distance Graph::INF and predecessor -1.
/// The entire graph is covered (disconnected components are visited in index
/// order after the source component is exhausted).
class BFS final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "BFS"; }
};

} // namespace meridian
