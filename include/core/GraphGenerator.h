#pragma once

#include "core/Graph.h"

#include <memory>
#include <string>

namespace meridian {

// ── GeneratorConfig ───────────────────────────────────────────────────────
/// All parameters that govern graph generation.
///
/// Populated by ConfigParser from JSON and passed through GeneratorFactory
/// to each concrete GraphGenerator.
struct GeneratorConfig {
    int    numVertices{100};
    double probability{0.1};   ///< Edge probability (Erdős–Rényi, DAG)
    bool   directed{false};
    bool   weighted{false};
    double minWeight{1.0};
    double maxWeight{10.0};
    int    seed{42};
    int    rows{10};           ///< Grid graph row count
    int    cols{10};           ///< Grid graph column count
};

// ── GraphGenerator ────────────────────────────────────────────────────────
/// Abstract Strategy interface for graph generators.
///
/// Concrete generators produce a fully-constructed Graph from a
/// GeneratorConfig without performing any I/O.
class GraphGenerator {
public:
    virtual ~GraphGenerator() = default;

    virtual Graph generate(const GeneratorConfig& config) = 0;

    [[nodiscard]] virtual std::string name() const = 0;
};

} // namespace meridian
