#pragma once

#include "core/GraphAlgorithm.h"
#include <vector>

namespace meridian {

/// Tarjan's bridge-finding algorithm.
///
/// Complexity: O(V + E)
///
/// A bridge (cut edge) is an edge whose removal increases the number of
/// connected components.  Designed for undirected simple graphs.
///
/// Produces:
///   resultEdges — all bridges found, stored as Edge{u, v, weight}.
///   visitOrder  — vertices in DFS discovery order.
///   bridgeCount — number of bridges (stored in Metrics).
///
/// All connected components are traversed; the source parameter selects the
/// starting vertex but does not limit coverage.
class TarjanBridges final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "TarjanBridges"; }

private:
    void dfs(const Graph&      graph,
             int               u,
             int               parent,
             int&              timer,
             std::vector<int>& disc,
             std::vector<int>& low,
             AlgorithmResult&  result,
             Metrics&          metrics) const;
};

} // namespace meridian
