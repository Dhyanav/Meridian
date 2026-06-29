#include "generators/RandomGraph.h"

#include <cstdint>
#include <random>
#include <stdexcept>

namespace meridian {

Graph RandomGraph::generate(const GeneratorConfig& config) {
    if (config.numVertices <= 0) {
        throw std::invalid_argument(
            "RandomGraph: numVertices must be positive, got " +
            std::to_string(config.numVertices));
    }

    Graph g(config.numVertices, config.directed, config.weighted);

    std::mt19937_64 rng(static_cast<std::uint64_t>(config.seed));
    std::uniform_real_distribution<double> probDist(0.0, 1.0);
    std::uniform_real_distribution<double> weightDist(config.minWeight, config.maxWeight);

    const int n = config.numVertices;

    for (int u = 0; u < n; ++u) {
        // For undirected: only iterate v > u to avoid duplicate addEdge calls.
        const int vStart = config.directed ? 0 : u + 1;

        for (int v = vStart; v < n; ++v) {
            if (u == v) continue;   // no self-loops

            if (probDist(rng) < config.probability) {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(u, v, w);
            }
        }
    }

    return g;
}

} // namespace meridian
