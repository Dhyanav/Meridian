#include "algorithms/TarjanBridges.h"
#include "utils/Timer.h"

#include <algorithm>
#include <vector>

namespace meridian {

AlgorithmResult TarjanBridges::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    std::vector<int> disc(static_cast<std::size_t>(n), -1);
    std::vector<int> low(static_cast<std::size_t>(n),  -1);

    Timer timer;
    timer.start();

    int timer_val = 0;

    // Traverse all components (graph may be disconnected).
    for (int v = 0; v < n; ++v) {
        if (disc[static_cast<std::size_t>(v)] == -1) {
            dfs(graph, v, /*parent=*/-1, timer_val, disc, low, result, metrics);
        }
    }

    timer.stop();
    metrics.runtimeMs  = timer.elapsedMs();
    metrics.bridgeCount = result.resultEdges.size();
    return result;
}

void TarjanBridges::dfs(const Graph&      graph,
                         int               u,
                         int               parent,
                         int&              timer_val,
                         std::vector<int>& disc,
                         std::vector<int>& low,
                         AlgorithmResult&  result,
                         Metrics&          metrics) const {
    disc[static_cast<std::size_t>(u)] =
    low[static_cast<std::size_t>(u)]  = timer_val++;

    result.visitOrder.push_back(u);
    ++metrics.nodesVisited;

    for (const auto& [v, w] : graph.neighbors(u)) {
        ++metrics.edgeRelaxations;

        if (disc[static_cast<std::size_t>(v)] == -1) {
            // Tree edge: recurse.
            dfs(graph, v, u, timer_val, disc, low, result, metrics);

            low[static_cast<std::size_t>(u)] =
                std::min(low[static_cast<std::size_t>(u)],
                         low[static_cast<std::size_t>(v)]);

            // Bridge condition: no back-edge from v's subtree reaches u or above.
            if (low[static_cast<std::size_t>(v)] >
                disc[static_cast<std::size_t>(u)]) {
                result.resultEdges.push_back(Edge{u, v, w});
            }
        } else if (v != parent) {
            // Back edge: update low[u] with disc[v].
            low[static_cast<std::size_t>(u)] =
                std::min(low[static_cast<std::size_t>(u)],
                         disc[static_cast<std::size_t>(v)]);
        }
    }
}

} // namespace meridian
