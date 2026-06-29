#include "algorithms/BFS.h"
#include "utils/Timer.h"

#include <queue>
#include <vector>

namespace meridian {

AlgorithmResult BFS::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.distances.assign(static_cast<std::size_t>(n), Graph::INF);
    result.predecessors.assign(static_cast<std::size_t>(n), -1);
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    std::vector<bool> visited(static_cast<std::size_t>(n), false);

    Timer timer;
    timer.start();

    // ── BFS from source ───────────────────────────────────────────────────
    std::queue<int> q;

    auto enqueue = [&](int v, double dist, int pred) {
        visited[static_cast<std::size_t>(v)]        = true;
        result.distances[static_cast<std::size_t>(v)]    = dist;
        result.predecessors[static_cast<std::size_t>(v)] = pred;
        q.push(v);
    };

    enqueue(source, 0.0, -1);

    while (!q.empty()) {
        const int u = q.front();
        q.pop();

        result.visitOrder.push_back(u);
        ++metrics.nodesVisited;

        for (const auto& [v, w] : graph.neighbors(u)) {
            ++metrics.edgeRelaxations;
            if (!visited[static_cast<std::size_t>(v)]) {
                enqueue(v, result.distances[static_cast<std::size_t>(u)] + 1.0, u);
            }
        }
    }

    // ── Cover any disconnected components ─────────────────────────────────
    for (int v = 0; v < n; ++v) {
        if (!visited[static_cast<std::size_t>(v)]) {
            enqueue(v, 0.0, -1);  // treat isolated component root distance as 0

            while (!q.empty()) {
                const int u = q.front();
                q.pop();
                result.visitOrder.push_back(u);
                ++metrics.nodesVisited;

                for (const auto& [nb, w] : graph.neighbors(u)) {
                    ++metrics.edgeRelaxations;
                    if (!visited[static_cast<std::size_t>(nb)]) {
                        enqueue(nb,
                                result.distances[static_cast<std::size_t>(u)] + 1.0,
                                u);
                    }
                }
            }
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    return result;
}

} // namespace meridian
