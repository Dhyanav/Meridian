#pragma once

#include "core/GraphGenerator.h"

namespace meridian {

/// Erdős–Rényi G(n, p) random graph generator.
///
/// Each pair of distinct vertices is connected independently with probability
/// config.probability.  Edge weights are drawn uniformly from
/// [config.minWeight, config.maxWeight] when config.weighted == true.
///
/// Generation is reproducible for a fixed config.seed.
class RandomGraph final : public GraphGenerator {
public:
    Graph generate(const GeneratorConfig& config) override;
    [[nodiscard]] std::string name() const override { return "RandomGraph"; }
};

} // namespace meridian
