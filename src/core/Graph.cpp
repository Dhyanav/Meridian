#include "core/Graph.h"

#include <stdexcept>
#include <string>

namespace meridian {

// ── File-local guard ──────────────────────────────────────────────────────
// Called inside the member-initialiser list so the validation fires BEFORE
// m_adjList attempts to allocate static_cast<size_t>(-1) elements.
static int guardVertices(int n) {
    if (n < 0) {
        throw std::invalid_argument(
            "Graph: numVertices must be non-negative, got " + std::to_string(n));
    }
    return n;
}

// ── Construction ──────────────────────────────────────────────────────────

Graph::Graph(int numVertices, bool directed, bool weighted)
    : m_numVertices(guardVertices(numVertices))   // throws before vector is sized
    , m_directed(directed)
    , m_weighted(weighted)
    , m_adjList(static_cast<std::size_t>(m_numVertices))  // safe: m_numVertices ≥ 0
{}

// ── Mutation ──────────────────────────────────────────────────────────────

void Graph::addEdge(int from, int to, double weight) {
    validateVertex(from);
    validateVertex(to);

    // Unweighted graphs always store 1.0 regardless of the supplied weight.
    const double storedWeight = m_weighted ? weight : 1.0;

    m_adjList[static_cast<std::size_t>(from)].emplace_back(to, storedWeight);

    if (!m_directed) {
        m_adjList[static_cast<std::size_t>(to)].emplace_back(from, storedWeight);
    }

    ++m_numEdges;

    if (storedWeight < 0.0) {
        m_hasNegativeWeights = true;
    }
}

// ── Queries ───────────────────────────────────────────────────────────────

const std::vector<std::pair<int, double>>& Graph::neighbors(int v) const {
    validateVertex(v);
    return m_adjList[static_cast<std::size_t>(v)];
}

int  Graph::numVertices()        const noexcept { return m_numVertices; }
int  Graph::numEdges()           const noexcept { return m_numEdges;    }
bool Graph::isDirected()         const noexcept { return m_directed;    }
bool Graph::isWeighted()         const noexcept { return m_weighted;    }
bool Graph::hasNegativeWeights() const noexcept { return m_hasNegativeWeights; }

std::vector<Edge> Graph::edges() const {
    std::vector<Edge> result;
    result.reserve(static_cast<std::size_t>(m_numEdges));

    for (int u = 0; u < m_numVertices; ++u) {
        for (const auto& [v, w] : m_adjList[static_cast<std::size_t>(u)]) {
            // For undirected graphs emit each logical edge exactly once.
            if (m_directed || u <= v) {
                result.push_back(Edge{u, v, w});
            }
        }
    }
    return result;
}

// ── Private ───────────────────────────────────────────────────────────────

void Graph::validateVertex(int v) const {
    if (v < 0 || v >= m_numVertices) {
        throw std::out_of_range(
            "Graph: vertex " + std::to_string(v) +
            " out of range [0, " + std::to_string(m_numVertices) + ")");
    }
}

} // namespace meridian
