#pragma once

#include "core/GraphGenerator.h"

namespace meridian {

/// Random labeled tree generator using Prüfer sequence decoding.
///
/// Generates a uniformly random labeled tree on config.numVertices vertices
/// with exactly numVertices − 1 edges.  The resulting graph is always
/// connected and acyclic.
///
/// Edge weights are drawn uniformly from [minWeight, maxWeight] when weighted.
/// Generation is reproducible for a fixed config.seed.
class RandomTree final : public GraphGenerator {
public:
    Graph generate(const GeneratorConfig& config) override;
    [[nodiscard]] std::string name() const override { return "RandomTree"; }
};

} // namespace meridian
