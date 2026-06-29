#include "algorithms/BellmanFord.h"
#include "utils/Timer.h"

#include <vector>

namespace meridian {

AlgorithmResult BellmanFord::run(const Graph& graph, int source, Metrics& metrics) {
    metrics.reset();
    metrics.algorithmName = name();
    metrics.sourceVertex  = source;
    metrics.graphSize     = graph.numVertices();
    metrics.numEdges      = graph.numEdges();

    const int n = graph.numVertices();

    AlgorithmResult result;
    result.distances.assign(static_cast<std::size_t>(n), Graph::INF);
    result.predecessors.assign(static_cast<std::size_t>(n), -1);

    Timer timer;
    timer.start();

    result.distances[static_cast<std::size_t>(source)] = 0.0;

    // Fetch edge list once (O(E) allocation shared across iterations).
    const auto allEdges = graph.edges();

    // ── Relax all edges V−1 times ─────────────────────────────────────────
    for (int iter = 0; iter < n - 1; ++iter) {
        bool updated = false;

        for (const auto& e : allEdges) {
            // Forward direction (always)
            ++metrics.edgeRelaxations;
            if (result.distances[static_cast<std::size_t>(e.from)] < Graph::INF) {
                const double nd =
                    result.distances[static_cast<std::size_t>(e.from)] + e.weight;
                if (nd < result.distances[static_cast<std::size_t>(e.to)]) {
                    result.distances[static_cast<std::size_t>(e.to)]    = nd;
                    result.predecessors[static_cast<std::size_t>(e.to)] = e.from;
                    updated = true;
                }
            }

            // Reverse direction (undirected graphs: edge list has each edge once)
            if (!graph.isDirected()) {
                ++metrics.edgeRelaxations;
                if (result.distances[static_cast<std::size_t>(e.to)] < Graph::INF) {
                    const double nd =
                        result.distances[static_cast<std::size_t>(e.to)] + e.weight;
                    if (nd < result.distances[static_cast<std::size_t>(e.from)]) {
                        result.distances[static_cast<std::size_t>(e.from)]    = nd;
                        result.predecessors[static_cast<std::size_t>(e.from)] = e.to;
                        updated = true;
                    }
                }
            }
        }

        // Early termination: no updates → already converged.
        if (!updated) break;
    }

    // ── Negative-cycle check ──────────────────────────────────────────────
    for (const auto& e : allEdges) {
        if (result.distances[static_cast<std::size_t>(e.from)] < Graph::INF) {
            const double nd =
                result.distances[static_cast<std::size_t>(e.from)] + e.weight;
            if (nd < result.distances[static_cast<std::size_t>(e.to)]) {
                result.valid        = false;
                result.errorMessage = "Negative-weight cycle detected.";
                break;
            }
        }
        if (!graph.isDirected() &&
            result.distances[static_cast<std::size_t>(e.to)] < Graph::INF) {
            const double nd =
                result.distances[static_cast<std::size_t>(e.to)] + e.weight;
            if (nd < result.distances[static_cast<std::size_t>(e.from)]) {
                result.valid        = false;
                result.errorMessage = "Negative-weight cycle detected.";
                break;
            }
        }
    }

    // Populate visitOrder with reachable vertices.
    for (int v = 0; v < n; ++v) {
        if (result.distances[static_cast<std::size_t>(v)] < Graph::INF) {
            result.visitOrder.push_back(v);
            ++metrics.nodesVisited;
        }
    }

    timer.stop();
    metrics.runtimeMs = timer.elapsedMs();
    return result;
}

} // namespace meridian
