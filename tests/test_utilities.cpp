#include <gtest/gtest.h>

#include "benchmark/AlgorithmFactory.h"
#include "benchmark/GeneratorFactory.h"
#include "core/UnionFind.h"
#include "utils/Metrics.h"
#include "utils/Timer.h"

#include <algorithm>
#include <chrono>
#include <thread>

using namespace meridian;

// ── UnionFind ────────────────────────────────────────────────────────────

TEST(UnionFindTest, InitiallyAllDisjoint) {
    UnionFind uf(6);
    EXPECT_EQ(uf.components(), 6);
    for (int i = 0; i < 6; ++i) {
        for (int j = i + 1; j < 6; ++j) {
            EXPECT_FALSE(uf.connected(i, j))
                << "Vertices " << i << " and " << j
                << " should not be connected initially";
        }
    }
}

TEST(UnionFindTest, UniteDecrementsComponents) {
    UnionFind uf(5);
    EXPECT_TRUE(uf.unite(0, 1));
    EXPECT_EQ(uf.components(), 4);
    EXPECT_TRUE(uf.connected(0, 1));
}

TEST(UnionFindTest, UniteReturnsFalseWhenAlreadyConnected) {
    UnionFind uf(4);
    uf.unite(0, 1);
    uf.unite(1, 2);
    EXPECT_FALSE(uf.unite(0, 2));   // transitively connected
    EXPECT_EQ(uf.components(), 2);  // {0,1,2} and {3}
}

TEST(UnionFindTest, FullMerge) {
    UnionFind uf(8);
    for (int i = 0; i < 7; ++i) uf.unite(i, i + 1);
    EXPECT_EQ(uf.components(), 1);
    EXPECT_TRUE(uf.connected(0, 7));
}

TEST(UnionFindTest, SetSizeCorrect) {
    UnionFind uf(5);
    EXPECT_EQ(uf.setSize(0), 1);
    uf.unite(0, 1);
    EXPECT_EQ(uf.setSize(0), 2);
    uf.unite(1, 2);
    EXPECT_EQ(uf.setSize(0), 3);
    uf.unite(3, 4);
    EXPECT_EQ(uf.setSize(3), 2);
    uf.unite(0, 3);
    EXPECT_EQ(uf.setSize(0), 5);
}

TEST(UnionFindTest, OutOfRangeThrows) {
    UnionFind uf(3);
    EXPECT_THROW({ (void)uf.find(-1); }, std::out_of_range);
    EXPECT_THROW({ (void)uf.find(5);  }, std::out_of_range);
}

TEST(UnionFindTest, PathCompressionPreservesCorrectness) {
    // Deep chain: 0-1-2-...-9. After repeated finds, all should be connected.
    UnionFind uf(10);
    for (int i = 0; i < 9; ++i) uf.unite(i, i + 1);
    // Multiple finds to exercise path compression
    for (int rep = 0; rep < 5; ++rep) {
        EXPECT_TRUE(uf.connected(0, 9));
        EXPECT_EQ(uf.components(), 1);
    }
}

// ── Timer ────────────────────────────────────────────────────────────────

TEST(TimerTest, ElapsedMsPositiveAfterSleep) {
    Timer t;
    t.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    t.stop();

    const double ms = t.elapsedMs();
    EXPECT_GT(ms, 20.0);    // at least 20 ms (generous lower bound)
    EXPECT_LT(ms, 500.0);   // must be well under 500 ms
}

TEST(TimerTest, ElapsedSecondsConsistentWithMs) {
    Timer t;
    t.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    t.stop();

    EXPECT_NEAR(t.elapsedSeconds(), t.elapsedMs() / 1000.0, 1e-6);
}

TEST(TimerTest, MeasureHelperReturnsPositiveTime) {
    const double ms = Timer::measure([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    });
    EXPECT_GT(ms, 5.0);
    EXPECT_LT(ms, 300.0);
}

TEST(TimerTest, LiveReadingWhileRunning) {
    Timer t;
    t.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    // Don't call stop() — elapsedMs() should still return a positive value.
    EXPECT_GT(t.elapsedMs(), 0.0);
    t.stop();
}

// ── Metrics ──────────────────────────────────────────────────────────────

TEST(MetricsTest, DefaultConstructedZero) {
    Metrics m;
    EXPECT_EQ(m.nodesVisited,    0u);
    EXPECT_EQ(m.edgeRelaxations, 0u);
    EXPECT_DOUBLE_EQ(m.runtimeMs, 0.0);
    EXPECT_DOUBLE_EQ(m.mstWeight, 0.0);
    EXPECT_EQ(m.bridgeCount, 0u);
    EXPECT_FALSE(m.topoOrderValid);
}

TEST(MetricsTest, ResetRestoresZeroCounters) {
    Metrics m;
    m.nodesVisited    = 500;
    m.edgeRelaxations = 1000;
    m.runtimeMs       = 42.5;
    m.mstWeight       = 99.0;
    m.bridgeCount     = 7;
    m.topoOrderValid  = true;
    m.reset();

    EXPECT_EQ(m.nodesVisited,    0u);
    EXPECT_EQ(m.edgeRelaxations, 0u);
    EXPECT_DOUBLE_EQ(m.runtimeMs, 0.0);
    EXPECT_DOUBLE_EQ(m.mstWeight, 0.0);
    EXPECT_EQ(m.bridgeCount, 0u);
    EXPECT_FALSE(m.topoOrderValid);
}

TEST(MetricsTest, CSVHeaderAndRowSameFieldCount) {
    Metrics m;
    m.algorithmName = "TestAlgo";
    m.generatorName = "TestGen";

    const auto countCommas = [](const std::string& s) {
        return std::count(s.begin(), s.end(), ',');
    };

    EXPECT_EQ(countCommas(Metrics::csvHeader()), countCommas(m.csvRow()));
}

TEST(MetricsTest, CSVRowContainsAlgorithmName) {
    Metrics m;
    m.algorithmName = "Dijkstra";
    const std::string row = m.csvRow();
    EXPECT_NE(row.find("Dijkstra"), std::string::npos);
}

// ── AlgorithmFactory ─────────────────────────────────────────────────────

TEST(AlgorithmFactoryTest, AllNineAlgorithmsRegistered) {
    auto& af = AlgorithmFactory::instance();
    const std::vector<std::string> expected = {
        "BFS", "DFS", "Dijkstra", "BellmanFord",
        "Prim", "Kruskal", "TarjanBridges",
        "DFSTopoSort", "KahnTopoSort"
    };
    for (const auto& name : expected) {
        EXPECT_TRUE(af.isRegistered(name)) << name << " not registered";
    }
}

TEST(AlgorithmFactoryTest, CreateReturnsNonNull) {
    auto algo = AlgorithmFactory::instance().create("BFS");
    EXPECT_NE(algo, nullptr);
    EXPECT_EQ(algo->name(), "BFS");
}

TEST(AlgorithmFactoryTest, CreateUnknownThrows) {
    EXPECT_THROW(AlgorithmFactory::instance().create("NonExistent"),
                 std::invalid_argument);
}

TEST(AlgorithmFactoryTest, CreateReturnsFreshInstanceEachTime) {
    auto a1 = AlgorithmFactory::instance().create("Dijkstra");
    auto a2 = AlgorithmFactory::instance().create("Dijkstra");
    EXPECT_NE(a1.get(), a2.get());
}

// ── GeneratorFactory ─────────────────────────────────────────────────────

TEST(GeneratorFactoryTest, AllFiveGeneratorsRegistered) {
    auto& gf = GeneratorFactory::instance();
    const std::vector<std::string> expected = {
        "RandomGraph", "RandomTree", "RandomDAG",
        "GridGraph", "CompleteGraph"
    };
    for (const auto& name : expected) {
        EXPECT_TRUE(gf.isRegistered(name)) << name << " not registered";
    }
}

TEST(GeneratorFactoryTest, CreateReturnsNonNull) {
    auto gen = GeneratorFactory::instance().create("GridGraph");
    EXPECT_NE(gen, nullptr);
    EXPECT_EQ(gen->name(), "GridGraph");
}

TEST(GeneratorFactoryTest, CreateUnknownThrows) {
    EXPECT_THROW(GeneratorFactory::instance().create("Bogus"),
                 std::invalid_argument);
}
