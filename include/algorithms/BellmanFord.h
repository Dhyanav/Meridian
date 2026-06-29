#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Bellman-Ford single-source shortest-path algorithm.
///
/// Complexity: O(V · E)
///
/// Handles negative-weight edges.  Detects negative-weight cycles and sets
/// result.valid = false when one is reachable from source.
///
/// Produces:
///   distances    — shortest distance from source to every vertex.
///   predecessors — shortest-path tree predecessor array.
///   visitOrder   — all vertices reachable from source.
///
/// For undirected graphs both directions of each edge are relaxed.
/// Early termination is applied when a full pass produces no update.
class BellmanFord final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "BellmanFord"; }
};

} // namespace meridian
