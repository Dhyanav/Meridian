#include "algorithms/DFSTopoSort.h"
#include "utils/Timer.h"

#include <algorithm>
#include <vector>

namespace meridian {

// Vertex colouring for cycle detection.
static constexpr int WHITE = 0;   // unvisited
static constexpr int GRAY  = 1;   // on the current DFS path (back edge → cycle)
static constexpr int BLACK = 2;   // fully processed

AlgorithmResult DFSTopoSort::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;   // unused
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;

    std::vector<int> color(static_cast<std::size_t>(n), WHITE);
    std::vector<int> postOrder;
    postOrder.reserve(static_cast<std::size_t>(n));

    bool hasCycle = false;

    Timer timer;
    timer.start();

    for (int v = 0; v < n && !hasCycle; ++v) {
        if (color[static_cast<std::size_t>(v)] == WHITE) {
            visit(graph, v, color, postOrder, hasCycle, metrics);
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();

    if (hasCycle) {
        result.valid           = false;
        result.errorMessage    = "Cycle detected; topological ordering does not exist.";
        metrics.topoOrderValid = false;
    } else {
        // Post-order reversed = topological order.
        std::reverse(postOrder.begin(), postOrder.end());
        result.visitOrder      = std::move(postOrder);
        metrics.topoOrderValid = true;
    }

    return result;
}

void DFSTopoSort::visit(const Graph&      graph,
                         int               v,
                         std::vector<int>& color,
                         std::vector<int>& order,
                         bool&             hasCycle,
                         Metrics&          metrics) const {
    if (hasCycle) return;

    color[static_cast<std::size_t>(v)] = GRAY;
    ++metrics.nodesVisited;

    for (const auto& [u, w] : graph.neighbors(v)) {
        ++metrics.edgeRelaxations;

        if (color[static_cast<std::size_t>(u)] == GRAY) {
            hasCycle = true;
            return;
        }
        if (color[static_cast<std::size_t>(u)] == WHITE) {
            visit(graph, u, color, order, hasCycle, metrics);
        }
    }

    color[static_cast<std::size_t>(v)] = BLACK;
    order.push_back(v);
}

} // namespace meridian
