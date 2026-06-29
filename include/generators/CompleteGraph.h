#pragma once

#include "core/GraphGenerator.h"

namespace meridian {

/// Complete graph Kₙ generator.
///
/// Every pair of distinct vertices is connected.
///   Undirected: C(n, 2) = n*(n−1)/2 edges.
///   Directed  : n*(n−1) arcs (no self-loops).
///
/// Edge weights are drawn uniformly from [minWeight, maxWeight] when weighted.
/// Generation is reproducible for a fixed config.seed.
class CompleteGraph final : public GraphGenerator {
public:
    Graph generate(const GeneratorConfig& config) override;
    [[nodiscard]] std::string name() const override { return "CompleteGraph"; }
};

} // namespace meridian
