#include "algorithms/Prim.h"
#include "utils/Timer.h"

#include <queue>
#include <tuple>
#include <vector>

namespace meridian {

AlgorithmResult Prim::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    if (n == 0) return result;

    result.predecessors.assign(static_cast<std::size_t>(n), -1);
    result.visitOrder.reserve(static_cast<std::size_t>(n));

    std::vector<double> key(static_cast<std::size_t>(n), Graph::INF);
    std::vector<bool>   inMST(static_cast<std::size_t>(n), false);

    // Min-heap: (edge weight, vertex, parent vertex)
    using PQEntry = std::tuple<double, int, int>;
    std::priority_queue<PQEntry,
                        std::vector<PQEntry>,
                        std::greater<PQEntry>> pq;

    Timer timer;
    timer.start();

    key[static_cast<std::size_t>(source)] = 0.0;
    pq.emplace(0.0, source, -1);

    double totalMSTWeight = 0.0;

    while (!pq.empty()) {
        const auto [edgeW, u, parent] = pq.top();
        pq.pop();

        if (inMST[static_cast<std::size_t>(u)]) continue;

        inMST[static_cast<std::size_t>(u)] = true;
        result.visitOrder.push_back(u);
        ++metrics.nodesVisited;

        // Add MST edge (skip the root, which has no parent).
        if (parent != -1) {
            result.resultEdges.push_back(Edge{parent, u, edgeW});
            result.predecessors[static_cast<std::size_t>(u)] = parent;
            totalMSTWeight += edgeW;
        }

        for (const auto& [v, w] : graph.neighbors(u)) {
            ++metrics.edgeRelaxations;
            if (!inMST[static_cast<std::size_t>(v)] &&
                w < key[static_cast<std::size_t>(v)]) {
                key[static_cast<std::size_t>(v)] = w;
                pq.emplace(w, v, u);
            }
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    metrics.mstWeight = totalMSTWeight;
    return result;
}

} // namespace meridian
