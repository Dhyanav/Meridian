#include "generators/CompleteGraph.h"

#include <cstdint>
#include <random>
#include <stdexcept>

namespace meridian {

Graph CompleteGraph::generate(const GeneratorConfig& config) {
    if (config.numVertices <= 0) {
        throw std::invalid_argument(
            "CompleteGraph: numVertices must be positive, got " +
            std::to_string(config.numVertices));
    }

    const int n = config.numVertices;
    Graph g(n, config.directed, config.weighted);

    std::mt19937_64 rng(static_cast<std::uint64_t>(config.seed));
    std::uniform_real_distribution<double> weightDist(config.minWeight, config.maxWeight);

    for (int u = 0; u < n; ++u) {
        // Directed: connect u to every other vertex (both directions).
        // Undirected: only v > u to avoid duplicate edges.
        const int vStart = config.directed ? 0 : u + 1;

        for (int v = vStart; v < n; ++v) {
            if (u == v) continue;   // no self-loops
            const double w = config.weighted ? weightDist(rng) : 1.0;
            g.addEdge(u, v, w);
        }
    }

    return g;
}

} // namespace meridian
