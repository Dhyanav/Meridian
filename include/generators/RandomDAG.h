#pragma once

#include "core/GraphGenerator.h"

namespace meridian {

/// Random Directed Acyclic Graph (DAG) generator.
///
/// Vertices are ordered 0 … n−1.  Each directed edge (u → v) with u < v is
/// included independently with probability config.probability.  Acyclicity
/// is guaranteed by construction: edges only go from lower to higher indices.
///
/// config.directed is overridden to true regardless of the JSON value.
/// Edge weights are drawn uniformly from [minWeight, maxWeight] when weighted.
/// Generation is reproducible for a fixed config.seed.
class RandomDAG final : public GraphGenerator {
public:
    Graph generate(const GeneratorConfig& config) override;
    [[nodiscard]] std::string name() const override { return "RandomDAG"; }
};

} // namespace meridian
