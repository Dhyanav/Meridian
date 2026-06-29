#include "algorithms/DFS.h"
#include "utils/Timer.h"

#include <vector>

namespace meridian {

AlgorithmResult DFS::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.predecessors.assign(static_cast<std::size_t>(n), -1);
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    std::vector<bool> visited(static_cast<std::size_t>(n), false);

    Timer timer;
    timer.start();

    // Start DFS from the requested source vertex.
    visit(graph, source, visited, result, metrics);

    // Cover any remaining disconnected components in ascending index order.
    for (int v = 0; v < n; ++v) {
        if (!visited[static_cast<std::size_t>(v)]) {
            visit(graph, v, visited, result, metrics);
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    return result;
}

void DFS::visit(const Graph&       graph,
                int                v,
                std::vector<bool>& visited,
                AlgorithmResult&   result,
                Metrics&           metrics) const {
    visited[static_cast<std::size_t>(v)] = true;
    result.visitOrder.push_back(v);
    ++metrics.nodesVisited;

    for (const auto& [u, w] : graph.neighbors(v)) {
        ++metrics.edgeRelaxations;
        if (!visited[static_cast<std::size_t>(u)]) {
            result.predecessors[static_cast<std::size_t>(u)] = v;
            visit(graph, u, visited, result, metrics);
        }
    }
}

} // namespace meridian
