#pragma once

#include "core/GraphGenerator.h"

namespace meridian {

/// 2-D grid graph generator.
///
/// Produces a config.rows × config.cols lattice.  Vertex (r, c) has index
/// r * cols + c.  Edges connect each vertex to its right and bottom
/// neighbours.  The total vertex count is rows × cols and the edge count
/// (undirected) is rows*(cols−1) + (rows−1)*cols.
///
/// Edge weights are drawn uniformly from [minWeight, maxWeight] when weighted.
/// Generation is reproducible for a fixed config.seed.
class GridGraph final : public GraphGenerator {
public:
    Graph generate(const GeneratorConfig& config) override;
    [[nodiscard]] std::string name() const override { return "GridGraph"; }
};

} // namespace meridian
