#include "algorithms/KahnTopoSort.h"
#include "utils/Timer.h"

#include <queue>
#include <vector>

namespace meridian {

AlgorithmResult KahnTopoSort::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;   // unused
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    Timer timer;
    timer.start();

    // ── Compute in-degrees ────────────────────────────────────────────────
    std::vector<int> inDegree(static_cast<std::size_t>(n), 0);

    for (int u = 0; u < n; ++u) {
        for (const auto& [v, w] : graph.neighbors(u)) {
            ++inDegree[static_cast<std::size_t>(v)];
        }
    }

    // ── Seed queue with all zero-in-degree vertices ───────────────────────
    std::queue<int> q;
    for (int v = 0; v < n; ++v) {
        if (inDegree[static_cast<std::size_t>(v)] == 0) {
            q.push(v);
        }
    }

    // ── Process ───────────────────────────────────────────────────────────
    while (!q.empty()) {
        const int u = q.front();
        q.pop();

        result.visitOrder.push_back(u);
        ++metrics.nodesVisited;

        for (const auto& [v, w] : graph.neighbors(u)) {
            ++metrics.edgeRelaxations;
            if (--inDegree[static_cast<std::size_t>(v)] == 0) {
                q.push(v);
            }
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();

    // If not all vertices were processed, there is a cycle.
    if (static_cast<int>(result.visitOrder.size()) != n) {
        result.valid           = false;
        result.errorMessage    = "Cycle detected; topological ordering does not exist.";
        metrics.topoOrderValid = false;
    } else {
        metrics.topoOrderValid = true;
    }

    return result;
}

} // namespace meridian
