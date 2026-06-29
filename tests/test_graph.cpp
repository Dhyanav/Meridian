#include <gtest/gtest.h>

#include "core/Graph.h"

#include <cmath>
#include <stdexcept>

using namespace meridian;

// ── Construction ──────────────────────────────────────────────────────────

TEST(GraphTest, DefaultConstruction) {
    Graph g(5);
    EXPECT_EQ(g.numVertices(), 5);
    EXPECT_EQ(g.numEdges(),    0);
    EXPECT_FALSE(g.isDirected());
    EXPECT_FALSE(g.isWeighted());
}

TEST(GraphTest, ZeroVertices) {
    Graph g(0);
    EXPECT_EQ(g.numVertices(), 0);
    EXPECT_EQ(g.numEdges(),    0);
    EXPECT_EQ(g.edges().size(), 0u);
}

TEST(GraphTest, NegativeVerticesThrows) {
    EXPECT_THROW(Graph(-1), std::invalid_argument);
}

// ── Undirected edge insertion ─────────────────────────────────────────────

TEST(GraphTest, UndirectedAddEdgeBothDirections) {
    Graph g(4, /*directed=*/false, /*weighted=*/false);
    g.addEdge(0, 1);

    EXPECT_EQ(g.numEdges(), 1);

    // Both adjacency entries must exist.
    const auto& n0 = g.neighbors(0);
    ASSERT_EQ(n0.size(), 1u);
    EXPECT_EQ(n0[0].first, 1);

    const auto& n1 = g.neighbors(1);
    ASSERT_EQ(n1.size(), 1u);
    EXPECT_EQ(n1[0].first, 0);
}

TEST(GraphTest, UndirectedEdgeCountCorrect) {
    Graph g(5, false, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    EXPECT_EQ(g.numEdges(), 3);
}

// ── Directed edge insertion ───────────────────────────────────────────────

TEST(GraphTest, DirectedAddEdgeOneDirection) {
    Graph g(4, /*directed=*/true, /*weighted=*/false);
    g.addEdge(0, 1);
    g.addEdge(0, 2);

    EXPECT_EQ(g.numEdges(), 2);
    EXPECT_EQ(g.neighbors(0).size(), 2u);
    EXPECT_EQ(g.neighbors(1).size(), 0u);  // no reverse arc
    EXPECT_EQ(g.neighbors(2).size(), 0u);
}

// ── Weighted edges ────────────────────────────────────────────────────────

TEST(GraphTest, WeightedEdgeStoresWeight) {
    Graph g(3, false, /*weighted=*/true);
    g.addEdge(0, 1, 7.5);
    g.addEdge(1, 2, 3.14);

    EXPECT_DOUBLE_EQ(g.neighbors(0)[0].second, 7.5);
    EXPECT_DOUBLE_EQ(g.neighbors(1).back().second, 3.14);
    EXPECT_TRUE(g.isWeighted());
}

TEST(GraphTest, UnweightedEdgeIgnoresSuppliedWeight) {
    Graph g(2, false, /*weighted=*/false);
    g.addEdge(0, 1, 999.0);  // weight should be coerced to 1.0
    EXPECT_DOUBLE_EQ(g.neighbors(0)[0].second, 1.0);
}

// ── Negative weight detection ─────────────────────────────────────────────

TEST(GraphTest, NegativeWeightFlagInitiallyFalse) {
    Graph g(3, true, true);
    EXPECT_FALSE(g.hasNegativeWeights());
}

TEST(GraphTest, NegativeWeightFlagSetOnNegativeEdge) {
    Graph g(3, true, true);
    g.addEdge(0, 1,  5.0);
    EXPECT_FALSE(g.hasNegativeWeights());
    g.addEdge(1, 2, -1.0);
    EXPECT_TRUE(g.hasNegativeWeights());
}

// ── edges() flat list ─────────────────────────────────────────────────────

TEST(GraphTest, EdgesUndirectedReturnedOnce) {
    Graph g(4, false, true);
    g.addEdge(0, 1, 1.0);
    g.addEdge(1, 2, 2.0);
    g.addEdge(2, 3, 3.0);

    const auto ev = g.edges();
    ASSERT_EQ(ev.size(), 3u);

    // Each returned edge must satisfy from <= to (canonical form).
    for (const auto& e : ev) {
        EXPECT_LE(e.from, e.to);
    }
}

TEST(GraphTest, EdgesDirectedReturnAllArcs) {
    Graph g(3, true, false);
    g.addEdge(0, 1);
    g.addEdge(1, 0);
    g.addEdge(0, 2);

    EXPECT_EQ(g.edges().size(), 3u);
}

// ── Out-of-range protection ───────────────────────────────────────────────

TEST(GraphTest, AddEdgeInvalidFromThrows) {
    Graph g(3);
    EXPECT_THROW(g.addEdge(-1, 0), std::out_of_range);
}

TEST(GraphTest, AddEdgeInvalidToThrows) {
    Graph g(3);
    EXPECT_THROW(g.addEdge(0, 5), std::out_of_range);
}

TEST(GraphTest, NeighborsInvalidVertexThrows) {
    Graph g(3);
    EXPECT_THROW({ (void)g.neighbors(10); }, std::out_of_range);
}

// ── INF constant ─────────────────────────────────────────────────────────

TEST(GraphTest, INFIsPositiveInfinity) {
    EXPECT_TRUE(std::isinf(Graph::INF));
    EXPECT_GT(Graph::INF, 0.0);
}
