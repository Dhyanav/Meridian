#include "generators/RandomTree.h"

#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

namespace meridian {

Graph RandomTree::generate(const GeneratorConfig& config) {
    if (config.numVertices <= 0) {
        throw std::invalid_argument(
            "RandomTree: numVertices must be positive, got " +
            std::to_string(config.numVertices));
    }

    const int n = config.numVertices;
    Graph g(n, config.directed, config.weighted);

    // Trivial cases.
    if (n == 1) return g;

    std::mt19937_64 rng(static_cast<std::uint64_t>(config.seed));
    std::uniform_real_distribution<double> weightDist(config.minWeight, config.maxWeight);

    if (n == 2) {
        const double w = config.weighted ? weightDist(rng) : 1.0;
        g.addEdge(0, 1, w);
        return g;
    }

    // ── Prüfer sequence decode ─────────────────────────────────────────────
    // A random Prüfer sequence of length n−2 encodes a uniformly random
    // labelled tree on n vertices.
    std::uniform_int_distribution<int> nodeDist(0, n - 1);

    std::vector<int> prufer(static_cast<std::size_t>(n - 2));
    for (auto& p : prufer) p = nodeDist(rng);

    // Compute degree of each vertex in the tree (degree[v] = 1 + occurrences in prufer).
    std::vector<int> degree(static_cast<std::size_t>(n), 1);
    for (int p : prufer) {
        ++degree[static_cast<std::size_t>(p)];
    }

    // Decode: for each label in the sequence, find the minimum leaf and add an edge.
    for (int p : prufer) {
        for (int v = 0; v < n; ++v) {
            if (degree[static_cast<std::size_t>(v)] == 1) {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(v, p, w);
                --degree[static_cast<std::size_t>(v)];
                --degree[static_cast<std::size_t>(p)];
                break;
            }
        }
    }

    // Add the final edge between the two remaining degree-1 vertices.
    int first = -1;
    for (int v = 0; v < n; ++v) {
        if (degree[static_cast<std::size_t>(v)] == 1) {
            if (first == -1) {
                first = v;
            } else {
                const double w = config.weighted ? weightDist(rng) : 1.0;
                g.addEdge(first, v, w);
                break;
            }
        }
    }

    return g;
}

} // namespace meridian
