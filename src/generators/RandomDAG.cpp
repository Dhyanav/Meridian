#include "generators/RandomDAG.h"

#include <cstdint>
#include <random>
#include <stdexcept>

namespace meridian {

Graph RandomDAG::generate(const GeneratorConfig& config) {
    if (config.numVertices <= 0) {
        throw std::invalid_argument(
            "RandomDAG: numVertices must be positive, got " +
            std::to_string(config.numVertices));
    }

    // DAGs are inherently directed; override regardless of config.directed.
    Graph g(config.numVertices, /*directed=*/true, config.weighted);

    std::mt19937_64 rng(static_cast<std::uint64_t>(config.seed));
    std::uniform_real_distribution<double> probDist(0.0, 1.0);
    std::uniform_real_distribution<double> weightDist(config.minWeight, config.maxWeight);

    const int n = config.numVertices;

    // Add a directed edge u → v only when u < v, guaranteeing acyclicity.
    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            if (probDist(rng) < config.probability) {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(u, v, w);
            }
        }
    }

    return g;
}

} // namespace meridian
