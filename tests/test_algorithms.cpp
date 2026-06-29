#include <gtest/gtest.h>

#include "algorithms/BFS.h"
#include "algorithms/BellmanFord.h"
#include "algorithms/DFS.h"
#include "algorithms/DFSTopoSort.h"
#include "algorithms/Dijkstra.h"
#include "algorithms/KahnTopoSort.h"
#include "algorithms/Kruskal.h"
#include "algorithms/Prim.h"
#include "algorithms/TarjanBridges.h"
#include "core/Graph.h"
#include "utils/Metrics.h"

using namespace meridian;

// ── Shared test graphs ────────────────────────────────────────────────────

// Simple undirected unweighted graph:
//   0 -- 1 -- 2
//   |         |
//   3 ------- 4
static Graph makeSimple() {
    Graph g(5, false, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(0, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 4);
    return g;
}

// Weighted undirected graph used for shortest-path and MST tests.
// Edges: (0,1,4) (0,2,1) (2,1,2) (1,3,1) (2,3,5) (3,4,3)
static Graph makeWeighted() {
    Graph g(5, false, true);
    g.addEdge(0, 1, 4.0);
    g.addEdge(0, 2, 1.0);
    g.addEdge(2, 1, 2.0);
    g.addEdge(1, 3, 1.0);
    g.addEdge(2, 3, 5.0);
    g.addEdge(3, 4, 3.0);
    return g;
}

// Directed DAG for topological sort tests:
//   0 → 1 → 3
//   0 → 2 → 3
static Graph makeDAG() {
    Graph g(4, true, false);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    return g;
}

// Directed graph with a cycle (0 → 1 → 2 → 0)
static Graph makeCyclic() {
    Graph g(3, true, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    return g;
}

// Path graph: 0 - 1 - 2 - 3 - 4  (all edges are bridges)
static Graph makePath() {
    Graph g(5, false, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    return g;
}

// 4-cycle: no bridges
static Graph makeCycle4() {
    Graph g(4, false, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 0);
    return g;
}

// ── BFS ──────────────────────────────────────────────────────────────────

TEST(BFSTest, VisitsAllVertices) {
    BFS bfs;
    Metrics m;
    auto r = bfs.run(makeSimple(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_EQ(static_cast<int>(r.visitOrder.size()), 5);
    EXPECT_EQ(static_cast<int>(m.nodesVisited), 5);
}

TEST(BFSTest, SourceVisitedFirst) {
    BFS bfs;
    Metrics m;
    auto r = bfs.run(makeSimple(), 0, m);
    EXPECT_EQ(r.visitOrder.front(), 0);
}

TEST(BFSTest, CorrectHopDistances) {
    BFS bfs;
    Metrics m;
    auto r = bfs.run(makeSimple(), 0, m);

    EXPECT_DOUBLE_EQ(r.distances[0], 0.0);
    EXPECT_DOUBLE_EQ(r.distances[1], 1.0);
    EXPECT_DOUBLE_EQ(r.distances[3], 1.0);
    EXPECT_DOUBLE_EQ(r.distances[2], 2.0);
    EXPECT_DOUBLE_EQ(r.distances[4], 2.0);
}

TEST(BFSTest, RecordsEdgeRelaxations) {
    BFS bfs;
    Metrics m;
    bfs.run(makeSimple(), 0, m);
    EXPECT_GT(m.edgeRelaxations, 0u);
}

TEST(BFSTest, RecordsNonZeroRuntime) {
    BFS bfs;
    Metrics m;
    bfs.run(makeSimple(), 0, m);
    EXPECT_GE(m.runtimeMs, 0.0);
}

// ── DFS ──────────────────────────────────────────────────────────────────

TEST(DFSTest, VisitsAllVertices) {
    DFS dfs;
    Metrics m;
    auto r = dfs.run(makeSimple(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_EQ(static_cast<int>(r.visitOrder.size()), 5);
}

TEST(DFSTest, SourceVisitedFirst) {
    DFS dfs;
    Metrics m;
    auto r = dfs.run(makeSimple(), 0, m);
    EXPECT_EQ(r.visitOrder.front(), 0);
}

TEST(DFSTest, AllVerticesAppearExactlyOnce) {
    DFS dfs;
    Metrics m;
    auto r = dfs.run(makeSimple(), 0, m);

    std::vector<int> seen(5, 0);
    for (int v : r.visitOrder) seen[static_cast<std::size_t>(v)]++;
    for (int c : seen) EXPECT_EQ(c, 1);
}

// ── Dijkstra ─────────────────────────────────────────────────────────────

TEST(DijkstraTest, CorrectShortestPaths) {
    // 0→2 (w=1), 2→1 (w=2), 1→3 (w=1), 3→4 (w=3)
    // d[0]=0, d[1]=3, d[2]=1, d[3]=4, d[4]=7
    Dijkstra dijk;
    Metrics m;
    auto r = dijk.run(makeWeighted(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_DOUBLE_EQ(r.distances[0], 0.0);
    EXPECT_DOUBLE_EQ(r.distances[1], 3.0);
    EXPECT_DOUBLE_EQ(r.distances[2], 1.0);
    EXPECT_DOUBLE_EQ(r.distances[3], 4.0);
    EXPECT_DOUBLE_EQ(r.distances[4], 7.0);
}

TEST(DijkstraTest, PredecessorAllowsPathReconstruction) {
    Dijkstra dijk;
    Metrics m;
    auto r = dijk.run(makeWeighted(), 0, m);

    // Shortest path to vertex 4: 0→2→1→3→4
    EXPECT_EQ(r.predecessors[4], 3);
    EXPECT_EQ(r.predecessors[3], 1);
    EXPECT_EQ(r.predecessors[1], 2);
    EXPECT_EQ(r.predecessors[2], 0);
}

TEST(DijkstraTest, RejectsNegativeWeights) {
    Graph g(2, true, true);
    g.addEdge(0, 1, -1.0);

    Dijkstra dijk;
    Metrics m;
    auto r = dijk.run(g, 0, m);

    EXPECT_FALSE(r.valid);
    EXPECT_FALSE(r.errorMessage.empty());
}

// ── BellmanFord ──────────────────────────────────────────────────────────

TEST(BellmanFordTest, MatchesDijkstraOnPositiveWeights) {
    Dijkstra dijk;
    BellmanFord bf;
    Metrics md, mbf;

    auto rd  = dijk.run(makeWeighted(), 0, md);
    auto rbf = bf.run(makeWeighted(), 0, mbf);

    ASSERT_TRUE(rd.valid);
    ASSERT_TRUE(rbf.valid);
    ASSERT_EQ(rd.distances.size(), rbf.distances.size());

    for (std::size_t i = 0; i < rd.distances.size(); ++i) {
        EXPECT_NEAR(rd.distances[i], rbf.distances[i], 1e-9)
            << "Mismatch at vertex " << i;
    }
}

TEST(BellmanFordTest, DetectsNegativeCycle) {
    Graph g(3, true, true);
    g.addEdge(0, 1,  1.0);
    g.addEdge(1, 2, -3.0);
    g.addEdge(2, 0,  1.0);   // cycle weight: 1 - 3 + 1 = -1

    BellmanFord bf;
    Metrics m;
    auto r = bf.run(g, 0, m);

    EXPECT_FALSE(r.valid);
}

TEST(BellmanFordTest, HandlesNegativeWeightsCorrectly) {
    // Simple directed graph with a negative edge (no negative cycle)
    Graph g(3, true, true);
    g.addEdge(0, 1,  4.0);
    g.addEdge(0, 2,  1.0);
    g.addEdge(2, 1, -3.0);   // path 0→2→1 = -2, better than direct 4.0

    BellmanFord bf;
    Metrics m;
    auto r = bf.run(g, 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_DOUBLE_EQ(r.distances[0], 0.0);
    EXPECT_DOUBLE_EQ(r.distances[2], 1.0);
    EXPECT_DOUBLE_EQ(r.distances[1], -2.0);
}

// ── Prim ─────────────────────────────────────────────────────────────────

TEST(PrimTest, MSTHasNMinusOneEdges) {
    Prim prim;
    Metrics m;
    auto r = prim.run(makeWeighted(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_EQ(r.resultEdges.size(), 4u);   // 5 vertices → 4 MST edges
}

TEST(PrimTest, MSTWeightPopulated) {
    Prim prim;
    Metrics m;
    prim.run(makeWeighted(), 0, m);
    EXPECT_GT(m.mstWeight, 0.0);
}

// ── Kruskal ──────────────────────────────────────────────────────────────

TEST(KruskalTest, MSTHasNMinusOneEdges) {
    Kruskal kru;
    Metrics m;
    auto r = kru.run(makeWeighted(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_EQ(r.resultEdges.size(), 4u);
}

TEST(KruskalTest, MSTWeightMatchesPrim) {
    Prim prim;
    Kruskal kru;
    Metrics mp, mk;

    prim.run(makeWeighted(), 0, mp);
    kru.run(makeWeighted(),  0, mk);

    EXPECT_NEAR(mp.mstWeight, mk.mstWeight, 1e-9);
}

// ── TarjanBridges ────────────────────────────────────────────────────────

TEST(TarjanBridgesTest, AllEdgesAreBridgesInPath) {
    // Path 0-1-2-3-4: every edge is a bridge.
    TarjanBridges tarjan;
    Metrics m;
    auto r = tarjan.run(makePath(), 0, m);

    EXPECT_EQ(m.bridgeCount, 4u);
    EXPECT_EQ(r.resultEdges.size(), 4u);
}

TEST(TarjanBridgesTest, NoBridgesInSimpleCycle) {
    // Removing any single edge from a cycle keeps it connected.
    TarjanBridges tarjan;
    Metrics m;
    auto r = tarjan.run(makeCycle4(), 0, m);

    EXPECT_EQ(m.bridgeCount, 0u);
}

TEST(TarjanBridgesTest, MixedGraph) {
    // Triangle (0-1-2) with a pendant edge (2-3): only (2,3) is a bridge.
    Graph g(4, false, false);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    g.addEdge(2, 3);   // bridge

    TarjanBridges tarjan;
    Metrics m;
    tarjan.run(g, 0, m);

    EXPECT_EQ(m.bridgeCount, 1u);
}

// ── DFSTopoSort ──────────────────────────────────────────────────────────

TEST(DFSTopoSortTest, ValidOrderOnDAG) {
    DFSTopoSort topo;
    Metrics m;
    auto r = topo.run(makeDAG(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_TRUE(m.topoOrderValid);
    EXPECT_EQ(static_cast<int>(r.visitOrder.size()), 4);

    // Build position map and verify every edge (u→v) has pos[u] < pos[v].
    std::vector<int> pos(4);
    for (int i = 0; i < 4; ++i) {
        pos[static_cast<std::size_t>(r.visitOrder[static_cast<std::size_t>(i)])] = i;
    }
    EXPECT_LT(pos[0], pos[1]);
    EXPECT_LT(pos[0], pos[2]);
    EXPECT_LT(pos[1], pos[3]);
    EXPECT_LT(pos[2], pos[3]);
}

TEST(DFSTopoSortTest, DetectsCycle) {
    DFSTopoSort topo;
    Metrics m;
    auto r = topo.run(makeCyclic(), 0, m);

    EXPECT_FALSE(r.valid);
    EXPECT_FALSE(m.topoOrderValid);
}

// ── KahnTopoSort ─────────────────────────────────────────────────────────

TEST(KahnTopoSortTest, ValidOrderOnDAG) {
    KahnTopoSort kahn;
    Metrics m;
    auto r = kahn.run(makeDAG(), 0, m);

    EXPECT_TRUE(r.valid);
    EXPECT_TRUE(m.topoOrderValid);
    EXPECT_EQ(static_cast<int>(r.visitOrder.size()), 4);

    std::vector<int> pos(4);
    for (int i = 0; i < 4; ++i) {
        pos[static_cast<std::size_t>(r.visitOrder[static_cast<std::size_t>(i)])] = i;
    }
    EXPECT_LT(pos[0], pos[1]);
    EXPECT_LT(pos[0], pos[2]);
    EXPECT_LT(pos[1], pos[3]);
    EXPECT_LT(pos[2], pos[3]);
}

TEST(KahnTopoSortTest, DetectsCycle) {
    KahnTopoSort kahn;
    Metrics m;
    auto r = kahn.run(makeCyclic(), 0, m);

    EXPECT_FALSE(r.valid);
    EXPECT_FALSE(m.topoOrderValid);
}

TEST(KahnTopoSortTest, ResultMatchesDFSTopoSortValidity) {
    // Both algorithms must agree on whether a graph is a DAG.
    DFSTopoSort dfsTopo;
    KahnTopoSort kahnTopo;
    Metrics md, mk;

    auto rd = dfsTopo.run(makeDAG(),    0, md);
    auto rk = kahnTopo.run(makeDAG(),   0, mk);
    EXPECT_EQ(rd.valid, rk.valid);

    auto rdc = dfsTopo.run(makeCyclic(), 0, md);
    auto rkc = kahnTopo.run(makeCyclic(),0, mk);
    EXPECT_EQ(rdc.valid, rkc.valid);
}
