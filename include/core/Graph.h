#pragma once

#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace meridian {

// ── Edge ──────────────────────────────────────────────────────────────────
/// Plain-data edge descriptor.  Used by algorithm result sets and generators.
struct Edge {
    int    from{-1};
    int    to{-1};
    double weight{1.0};

    /// Natural ordering by weight (used by Kruskal's sort).
    bool operator<(const Edge& o) const noexcept { return weight < o.weight; }
};

// ── Graph ─────────────────────────────────────────────────────────────────
/// Adjacency-list graph.
///
/// Supports directed / undirected, weighted / unweighted configurations.
/// All vertex indices are 0-based.  For unweighted graphs every stored weight
/// is canonically 1.0 regardless of what the caller supplies.
class Graph {
public:
    /// Sentinel distance value (infinity).
    static constexpr double INF = std::numeric_limits<double>::infinity();

    // ── Construction ──────────────────────────────────────────────────────
    explicit Graph(int numVertices, bool directed = false, bool weighted = false);

    // ── Mutation ──────────────────────────────────────────────────────────
    /// Add an edge from @p from to @p to with the given @p weight.
    /// For undirected graphs the reverse arc is also inserted.
    /// Weights are ignored (stored as 1.0) when isWeighted() == false.
    void addEdge(int from, int to, double weight = 1.0);

    // ── Queries ───────────────────────────────────────────────────────────
    [[nodiscard]] const std::vector<std::pair<int, double>>& neighbors(int v) const;

    [[nodiscard]] int  numVertices()       const noexcept;
    [[nodiscard]] int  numEdges()          const noexcept;
    [[nodiscard]] bool isDirected()        const noexcept;
    [[nodiscard]] bool isWeighted()        const noexcept;
    [[nodiscard]] bool hasNegativeWeights() const noexcept;

    /// Return all edges as a flat list.
    /// For undirected graphs each logical edge appears exactly once (from ≤ to).
    /// For directed graphs every arc is included.
    [[nodiscard]] std::vector<Edge> edges() const;

private:
    void validateVertex(int v) const;

    int  m_numVertices;
    int  m_numEdges{0};
    bool m_directed;
    bool m_weighted;
    bool m_hasNegativeWeights{false};

    std::vector<std::vector<std::pair<int, double>>> m_adjList;
};

} // namespace meridian
