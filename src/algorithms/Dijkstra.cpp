#include "algorithms/Dijkstra.h"
#include "utils/Timer.h"

#include <queue>
#include <vector>

namespace meridian {

AlgorithmResult Dijkstra::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    // Dijkstra's algorithm requires non-negative edge weights.
    if (graph.hasNegativeWeights()) {
        AlgorithmResult result;
        result.valid        = false;
        result.errorMessage = "Dijkstra requires non-negative edge weights; "
                              "use BellmanFord for graphs with negative weights.";
        return result;
    }

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.distances.assign(static_cast<std::size_t>(n), Graph::INF);
    result.predecessors.assign(static_cast<std::size_t>(n), -1);
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    // Min-heap: (tentative distance, vertex)
    using PQEntry = std::pair<double, int>;
    std::priority_queue<PQEntry, std::vector<PQEntry>, std::greater<PQEntry>> pq;

    Timer timer;
    timer.start();

    result.distances[static_cast<std::size_t>(source)] = 0.0;
    pq.emplace(0.0, source);

    while (!pq.empty()) {
        const auto [d, u] = pq.top();
        pq.pop();

        // Skip stale entries (lazy deletion).
        if (d > result.distances[static_cast<std::size_t>(u)]) {
            continue;
        }

        result.visitOrder.push_back(u);
        ++metrics.nodesVisited;

        for (const auto& [v, w] : graph.neighbors(u)) {
            ++metrics.edgeRelaxations;
            const double nd = result.distances[static_cast<std::size_t>(u)] + w;
            if (nd < result.distances[static_cast<std::size_t>(v)]) {
                result.distances[static_cast<std::size_t>(v)]    = nd;
                result.predecessors[static_cast<std::size_t>(v)] = u;
                pq.emplace(nd, v);
            }
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    return result;
}

} // namespace meridian
