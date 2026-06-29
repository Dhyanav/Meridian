#include "algorithms/Kruskal.h"
#include "core/UnionFind.h"
#include "utils/Timer.h"

#include <algorithm>

namespace meridian {

AlgorithmResult Kruskal::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;   // unused by Kruskal
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    if (n == 0) return result;

    Timer timer;
    timer.start();

    // Sort edges by weight ascending.
    auto allEdges = graph.edges();
    std::sort(allEdges.begin(), allEdges.end());   // uses Edge::operator<

    UnionFind uf(n);
    double totalMSTWeight = 0.0;
    const int targetEdges = n - 1;   // MST has exactly V−1 edges

    for (const auto& e : allEdges) {
        ++metrics.edgeRelaxations;

        if (uf.unite(e.from, e.to)) {
            result.resultEdges.push_back(e);
            totalMSTWeight += e.weight;
            ++metrics.nodesVisited;   // count edges added to MST

            if (static_cast<int>(result.resultEdges.size()) == targetEdges) {
                break;   // MST complete
            }
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    metrics.mstWeight = totalMSTWeight;
    return result;
}

} // namespace meridian
