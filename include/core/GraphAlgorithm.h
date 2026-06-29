#pragma once

#include "core/Graph.h"
#include "utils/Metrics.h"

#include <memory>
#include <string>
#include <vector>

namespace meridian {

// ── AlgorithmResult ───────────────────────────────────────────────────────
/// Unified result container returned by every graph algorithm.
///
/// Not every field is meaningful for every algorithm; algorithms document
/// which fields they populate.
struct AlgorithmResult {
    /// BFS/DFS visit order; topological ordering for topo-sort algorithms.
    std::vector<int> visitOrder;

    /// Shortest distances from source (Dijkstra, Bellman-Ford, BFS hop count).
    std::vector<double> distances;

    /// Predecessor array for path reconstruction.
    std::vector<int> predecessors;

    /// MST edges (Prim, Kruskal) or bridge edges (Tarjan).
    std::vector<Edge> resultEdges;

    /// False when the algorithm cannot produce a valid result (e.g. negative
    /// cycle detected, graph is not a DAG).
    bool valid{true};

    /// Human-readable reason when valid == false.
    std::string errorMessage;
};

// ── GraphAlgorithm ────────────────────────────────────────────────────────
/// Abstract Strategy interface for all graph algorithms.
///
/// Concrete algorithms inherit from this class, implement run(), and report
/// performance counters into the supplied Metrics reference.
class GraphAlgorithm {
public:
    virtual ~GraphAlgorithm() = default;

    /// Execute the algorithm.
    ///
    /// @param graph   Input graph (never modified).
    /// @param source  Source vertex. Algorithms that are source-agnostic
    ///                (Kruskal, Tarjan, topo-sort) ignore this parameter.
    /// @param metrics Output metrics; reset() is called at the start of each
    ///                implementation.
    /// @return        Populated AlgorithmResult.
    virtual AlgorithmResult run(const Graph& graph, int source, Metrics& metrics) = 0;

    /// Short identifier string, e.g. "BFS", "Dijkstra".
    [[nodiscard]] virtual std::string name() const = 0;
};

} // namespace meridian
