#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Prim's minimum spanning tree algorithm (binary min-heap).
///
/// Complexity: O((V + E) log V)
///
/// Produces:
///   resultEdges  — edges in the MST.
///   predecessors — MST parent array.
///   visitOrder   — vertices added to the MST in order.
///   mstWeight    — total MST edge weight (stored in Metrics).
///
/// For disconnected graphs the MST spans only the component containing source.
class Prim final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "Prim"; }
};

} // namespace meridian
