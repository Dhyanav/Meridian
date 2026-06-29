#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Kruskal's minimum spanning tree algorithm (Union-Find).
///
/// Complexity: O(E log E)
///
/// Produces:
///   resultEdges — edges selected for the MST, in order of addition.
///   mstWeight   — total MST edge weight (stored in Metrics).
///
/// Works correctly on disconnected graphs (produces a minimum spanning
/// forest).  The source parameter is unused.
class Kruskal final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "Kruskal"; }
};

} // namespace meridian
