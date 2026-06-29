#pragma once

#include "core/GraphAlgorithm.h"

namespace meridian {

/// Kahn's topological sort (BFS / in-degree approach).
///
/// Complexity: O(V + E)
///
/// Maintains a queue of vertices with in-degree zero.  A complete ordering
/// is only possible when all V vertices are processed; a shorter result
/// indicates a cycle.
///
/// Produces:
///   visitOrder     — vertices in topological order (if acyclic).
///   topoOrderValid — true iff the graph is a DAG (stored in Metrics).
///
/// Sets result.valid = false when a cycle is detected.
/// The source parameter is unused; all vertices are covered.
class KahnTopoSort final : public GraphAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) override;
    [[nodiscard]] std::string name() const override { return "KahnTopoSort"; }
};

} // namespace meridian
