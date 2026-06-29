#pragma once

#include "core/GraphAlgorithm.h"
#include <vector>

namespace meridian {

/// Recursive Depth-First Search.
///
/// Produces:
///   visitOrder   — vertices in DFS discovery order.
///   predecessors — DFS-tree predecessor array.
///
/// All components of the graph are visited; the source component is explored
/// first, then remaining unvisited vertices in ascending index order.
class DFS final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "DFS"; }

private:
    void visit(const Graph& graph,
               int v,
               std::vector<bool>&  visited,
               AlgorithmResult&    result,
               Metrics&            metrics) const;
};

} // namespace meridian
