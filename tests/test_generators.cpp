#include <gtest/gtest.h>

#include "generators/CompleteGraph.h"
#include "generators/GridGraph.h"
#include "generators/RandomDAG.h"
#include "generators/RandomGraph.h"
#include "generators/RandomTree.h"
#include "core/UnionFind.h"

using namespace meridian;

// ── Helper: check connectivity via UnionFind ──────────────────────────────
static bool isConnected(const Graph& g) {
    if (g.numVertices() <= 1) return true;
    UnionFind uf(g.numVertices());
    for (const auto& e : g.edges()) {
        uf.unite(e.from, e.to);
    }
    return uf.components() == 1;
}

// ── RandomGraph ──────────────────────────────────────────────────────────

TEST(RandomGraphTest, CorrectVertexCount) {
    GeneratorConfig cfg;
    cfg.numVertices = 50;
    cfg.probability = 0.2;
    cfg.seed        = 42;

    RandomGraph gen;
    EXPECT_EQ(gen.generate(cfg).numVertices(), 50);
}

TEST(RandomGraphTest, DeterministicWithSameSeed) {
    GeneratorConfig cfg;
    cfg.numVertices = 30;
    cfg.probability = 0.3;
    cfg.seed        = 7;

    RandomGraph gen;
    EXPECT_EQ(gen.generate(cfg).numEdges(), gen.generate(cfg).numEdges());
}

TEST(RandomGraphTest, ZeroProbabilityNoEdges) {
    GeneratorConfig cfg;
    cfg.numVertices = 20;
    cfg.probability = 0.0;
    cfg.seed        = 1;

    RandomGraph gen;
    EXPECT_EQ(gen.generate(cfg).numEdges(), 0);
}

TEST(RandomGraphTest, FullProbabilityUndirectedAllEdges) {
    GeneratorConfig cfg;
    cfg.numVertices = 10;
    cfg.probability = 1.0;
    cfg.directed    = false;
    cfg.seed        = 1;

    RandomGraph gen;
    const int n = cfg.numVertices;
    EXPECT_EQ(gen.generate(cfg).numEdges(), n * (n - 1) / 2);
}

TEST(RandomGraphTest, FullProbabilityDirectedAllArcs) {
    GeneratorConfig cfg;
    cfg.numVertices = 8;
    cfg.probability = 1.0;
    cfg.directed    = true;
    cfg.seed        = 1;

    RandomGraph gen;
    const int n = cfg.numVertices;
    EXPECT_EQ(gen.generate(cfg).numEdges(), n * (n - 1));
}

TEST(RandomGraphTest, NoSelfLoops) {
    GeneratorConfig cfg;
    cfg.numVertices = 15;
    cfg.probability = 1.0;
    cfg.directed    = true;
    cfg.seed        = 3;

    RandomGraph gen;
    const Graph g = gen.generate(cfg);
    for (int u = 0; u < g.numVertices(); ++u) {
        for (const auto& [v, w] : g.neighbors(u)) {
            EXPECT_NE(u, v) << "Self-loop detected at vertex " << u;
        }
    }
}

// ── RandomTree ───────────────────────────────────────────────────────────

TEST(RandomTreeTest, ExactlyNMinusOneEdges) {
    GeneratorConfig cfg;
    cfg.numVertices = 25;
    cfg.directed    = false;
    cfg.weighted    = false;
    cfg.seed        = 42;

    RandomTree gen;
    const Graph g = gen.generate(cfg);
    EXPECT_EQ(g.numVertices(), 25);
    EXPECT_EQ(g.numEdges(),    24);  // tree has V−1 edges
}

TEST(RandomTreeTest, IsConnected) {
    GeneratorConfig cfg;
    cfg.numVertices = 30;
    cfg.seed        = 99;

    RandomTree gen;
    EXPECT_TRUE(isConnected(gen.generate(cfg)));
}

TEST(RandomTreeTest, SingleVertex) {
    GeneratorConfig cfg;
    cfg.numVertices = 1;
    cfg.seed        = 1;

    RandomTree gen;
    const Graph g = gen.generate(cfg);
    EXPECT_EQ(g.numEdges(), 0);
}

TEST(RandomTreeTest, TwoVertices) {
    GeneratorConfig cfg;
    cfg.numVertices = 2;
    cfg.seed        = 1;

    RandomTree gen;
    const Graph g = gen.generate(cfg);
    EXPECT_EQ(g.numEdges(), 1);
}

// ── RandomDAG ────────────────────────────────────────────────────────────

TEST(RandomDAGTest, IsAlwaysDirected) {
    GeneratorConfig cfg;
    cfg.numVertices = 20;
    cfg.probability = 0.4;
    cfg.directed    = false;  // should be overridden
    cfg.seed        = 5;

    RandomDAG gen;
    EXPECT_TRUE(gen.generate(cfg).isDirected());
}

TEST(RandomDAGTest, NoSelfLoops) {
    GeneratorConfig cfg;
    cfg.numVertices = 12;
    cfg.probability = 1.0;
    cfg.seed        = 1;

    RandomDAG gen;
    const Graph g = gen.generate(cfg);
    for (int u = 0; u < g.numVertices(); ++u) {
        for (const auto& [v, w] : g.neighbors(u)) {
            EXPECT_NE(u, v);
        }
    }
}

TEST(RandomDAGTest, EdgesOnlyForwardInIndex) {
    // Acyclicity guaranteed: all edges go from lower to higher index.
    GeneratorConfig cfg;
    cfg.numVertices = 15;
    cfg.probability = 1.0;
    cfg.seed        = 2;

    RandomDAG gen;
    const Graph g = gen.generate(cfg);
    for (const auto& e : g.edges()) {
        EXPECT_LT(e.from, e.to)
            << "Back-edge found: " << e.from << " -> " << e.to;
    }
}

// ── GridGraph ────────────────────────────────────────────────────────────

TEST(GridGraphTest, CorrectVertexCount) {
    GeneratorConfig cfg;
    cfg.rows = 4;
    cfg.cols = 6;
    cfg.seed = 1;

    GridGraph gen;
    EXPECT_EQ(gen.generate(cfg).numVertices(), 24);
}

TEST(GridGraphTest, CorrectEdgeCountUndirected) {
    GeneratorConfig cfg;
    cfg.rows     = 4;
    cfg.cols     = 5;
    cfg.directed = false;
    cfg.seed     = 1;

    // Horizontal: 4*(5-1)=16, Vertical: (4-1)*5=15, Total=31
    GridGraph gen;
    EXPECT_EQ(gen.generate(cfg).numEdges(), 31);
}

TEST(GridGraphTest, IsConnected) {
    GeneratorConfig cfg;
    cfg.rows     = 5;
    cfg.cols     = 5;
    cfg.directed = false;
    cfg.seed     = 1;

    GridGraph gen;
    EXPECT_TRUE(isConnected(gen.generate(cfg)));
}

TEST(GridGraphTest, InvalidDimensionsThrows) {
    GeneratorConfig cfg;
    cfg.rows = 0;
    cfg.cols = 5;

    GridGraph gen;
    EXPECT_THROW(gen.generate(cfg), std::invalid_argument);
}

// ── CompleteGraph ────────────────────────────────────────────────────────

TEST(CompleteGraphTest, UndirectedEdgeCount) {
    GeneratorConfig cfg;
    cfg.numVertices = 7;
    cfg.directed    = false;
    cfg.seed        = 1;

    CompleteGraph gen;
    const int n = cfg.numVertices;
    EXPECT_EQ(gen.generate(cfg).numEdges(), n * (n - 1) / 2);
}

TEST(CompleteGraphTest, DirectedEdgeCount) {
    GeneratorConfig cfg;
    cfg.numVertices = 6;
    cfg.directed    = true;
    cfg.seed        = 1;

    CompleteGraph gen;
    const int n = cfg.numVertices;
    EXPECT_EQ(gen.generate(cfg).numEdges(), n * (n - 1));
}

TEST(CompleteGraphTest, EachVertexHasCorrectDegree) {
    GeneratorConfig cfg;
    cfg.numVertices = 5;
    cfg.directed    = false;
    cfg.seed        = 1;

    CompleteGraph gen;
    const Graph g = gen.generate(cfg);
    for (int v = 0; v < g.numVertices(); ++v) {
        // Each vertex in K_n is adjacent to n-1 others.
        EXPECT_EQ(static_cast<int>(g.neighbors(v).size()),
                  g.numVertices() - 1)
            << "Vertex " << v << " has wrong degree";
    }
}

TEST(CompleteGraphTest, WeightsInRange) {
    GeneratorConfig cfg;
    cfg.numVertices = 5;
    cfg.directed    = false;
    cfg.weighted    = true;
    cfg.minWeight   = 2.0;
    cfg.maxWeight   = 8.0;
    cfg.seed        = 42;

    CompleteGraph gen;
    const Graph g = gen.generate(cfg);
    for (const auto& e : g.edges()) {
        EXPECT_GE(e.weight, 2.0);
        EXPECT_LE(e.weight, 8.0);
    }
}
