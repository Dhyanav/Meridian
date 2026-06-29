#pragma once

#include "core/GraphAlgorithm.h"
#include <vector>

namespace meridian {

/// DFS-based topological sort (Cormen et al., CLRS §22.4).
///
/// Complexity: O(V + E)
///
/// Vertices are appended to the result in post-order and then reversed to
/// produce a valid topological ordering.  A back-edge (GRAY → GRAY) during
/// DFS indicates a cycle.
///
/// Produces:
///   visitOrder     — vertices in topological order (if acyclic).
///   topoOrderValid — true iff the graph is a DAG (stored in Metrics).
///
/// Sets result.valid = false when a cycle is detected.
/// The source parameter is unused; all vertices are covered.
class DFSTopoSort final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "DFSTopoSort"; }

private:
    void visit(const Graph&      graph,
               int               v,
               std::vector<int>& color,
               std::vector<int>& order,
               bool&             hasCycle,
               Metrics&          metrics) const;
};

} // namespace meridian
