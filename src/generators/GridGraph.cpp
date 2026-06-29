#include "generators/GridGraph.h"

#include <cstdint>
#include <random>
#include <stdexcept>

namespace meridian {

Graph GridGraph::generate(const GeneratorConfig& config) {
    const int rows = config.rows;
    const int cols = config.cols;

    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument(
            "GridGraph: rows and cols must be positive, got rows=" +
            std::to_string(rows) + " cols=" + std::to_string(cols));
    }

    const int n = rows * cols;
    Graph g(n, config.directed, config.weighted);

    std::mt19937_64 rng(static_cast<std::uint64_t>(config.seed));
    std::uniform_real_distribution<double> weightDist(config.minWeight, config.maxWeight);

    // Convert (row, col) to flat vertex index.
    auto idx = [cols](int r, int c) -> int { return r * cols + c; };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Right neighbour
            if (c + 1 < cols) {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(idx(r, c), idx(r, c + 1), w);
            }
            // Bottom neighbour
            if (r + 1 < rows) {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(idx(r, c), idx(r + 1, c), w);
            }
        }
    }

    return g;
}

} // namespace meridian
