# Meridian

> **C++ Framework for Graph Generation, Algorithm Benchmarking, and Performance Analysis**

Meridian is a production-quality C++20 framework that generates graphs, executes
nine classic graph algorithms, collects fine-grained performance metrics, exports
structured CSV/JSON results, and drives a Python visualisation pipeline — all
controlled through a single JSON config file with no recompilation required.

---

## Quick Start

```bash
# 1. Clone and enter
git clone <repo-url> Meridian && cd Meridian

# 2. Configure + build (Release, ~2 min first time — fetches dependencies)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

# 3. Run default benchmark (500-vertex random weighted graph)
./build/meridian configs/default.json

# 4. Visualise
pip install -r scripts/requirements.txt
python3 scripts/plot_results.py     results/benchmark_results.csv
python3 scripts/analyze_benchmarks.py results/benchmark_results.csv

# 5. Run all tests
ctest --test-dir build --output-on-failure
```

---

## Features

| Category | Details |
|---|---|
| **Algorithms** | BFS, DFS, Dijkstra, Bellman-Ford, Prim, Kruskal, Tarjan Bridges, DFS Topo Sort, Kahn Topo Sort |
| **Generators** | Erdős–Rényi Random, Prüfer-sequence Random Tree, Random DAG, 2-D Grid, Complete Kₙ |
| **Metrics** | Runtime (ms), peak RSS memory, nodes visited, edge relaxations, MST weight, bridge count, topo validity |
| **Output** | CSV per-run data, JSON aggregates, 5 matplotlib plots |
| **Config** | Full JSON control — graph type, size, algorithms, iterations, seed, output paths |
| **Testing** | 83 GoogleTest cases across 4 suites |
| **Build** | CMake 3.20, C++20, FetchContent (zero manual installs) |

---

## Repository Layout

```
Meridian/
├── include/
│   ├── core/           Graph.h  GraphAlgorithm.h  GraphGenerator.h  UnionFind.h
│   ├── utils/          Timer.h  Logger.h  Metrics.h
│   ├── algorithms/     BFS.h  DFS.h  Dijkstra.h  BellmanFord.h
│   │                   Prim.h  Kruskal.h  TarjanBridges.h
│   │                   DFSTopoSort.h  KahnTopoSort.h
│   ├── generators/     RandomGraph.h  RandomTree.h  RandomDAG.h
│   │                   GridGraph.h  CompleteGraph.h
│   └── benchmark/      BenchmarkRunner.h  AlgorithmFactory.h
│                       GeneratorFactory.h  ConfigParser.h  ResultExporter.h
├── src/                (mirror of include/ with .cpp implementations)
├── tests/              test_graph.cpp  test_generators.cpp
│                       test_algorithms.cpp  test_utilities.cpp
├── configs/
│   ├── default.json         # undirected weighted G(500, 0.05)
│   └── benchmark_suite.json # directed DAG, 2 000 vertices
├── scripts/
│   ├── plot_results.py      # 5 matplotlib plots
│   ├── analyze_benchmarks.py
│   └── requirements.txt
├── docs/
│   ├── architecture.md
│   └── PROJECT_STATS.md
├── results/            (generated at runtime — gitignored)
├── plots/              (generated at runtime — gitignored)
└── CMakeLists.txt
```

---

## Configuration Reference

All runtime behaviour is controlled by a JSON file:

```jsonc
{
  "generator":  "RandomGraph",          // RandomGraph | RandomTree | RandomDAG
                                        // GridGraph   | CompleteGraph
  "graph": {
    "num_vertices": 500,
    "probability":  0.05,               // Erdős–Rényi edge probability
    "directed":     false,
    "weighted":     true,
    "min_weight":   1.0,
    "max_weight":  20.0,
    "seed":        42,
    "rows":        10,                  // GridGraph only
    "cols":        10
  },
  "algorithms": ["BFS","Dijkstra","Prim","Kruskal","TarjanBridges"],
  "iterations":   5,                   // runs per algorithm (for averaging)
  "source_vertex": 0,
  "verbose":      true,
  "output": {
    "dir":  "results",
    "csv":  "benchmark_results.csv",
    "json": "benchmark_summary.json"
  }
}
```

Pass any config file as the first argument:

```bash
./build/meridian configs/benchmark_suite.json
```

---

## Available Algorithms

| Name | Class | Complexity | Notes |
|---|---|---|---|
| `BFS` | Traversal | O(V+E) | Full-graph coverage, hop-count distances |
| `DFS` | Traversal | O(V+E) | Full-graph coverage, predecessor tree |
| `Dijkstra` | Shortest Path | O((V+E) log V) | Non-negative weights only |
| `BellmanFord` | Shortest Path | O(VE) | Handles negative weights, detects negative cycles |
| `Prim` | MST | O((V+E) log V) | Min-heap; works from a source vertex |
| `Kruskal` | MST | O(E log E) | Sort + Union-Find; MST weight == Prim |
| `TarjanBridges` | Connectivity | O(V+E) | Bridge (cut-edge) detection |
| `DFSTopoSort` | Ordering | O(V+E) | Post-order DFS reverse; cycle detection |
| `KahnTopoSort` | Ordering | O(V+E) | In-degree BFS; cycle detection |

---

## Building in Debug Mode (with AddressSanitizer)

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug -j$(nproc)
ctest --test-dir build-debug --output-on-failure
```

---

## Extending Meridian

### Add a new algorithm

1. Create `include/algorithms/MyAlgo.h` inheriting `GraphAlgorithm`.
2. Create `src/algorithms/MyAlgo.cpp` implementing `run()` and `name()`.
3. Register in `src/benchmark/AlgorithmFactory.cpp`:
   ```cpp
   registerAlgorithm("MyAlgo", []{ return std::make_unique<MyAlgo>(); });
   ```
4. Add `"MyAlgo"` to any config JSON — no recompilation of other files.

### Add a new generator

Same pattern: inherit `GraphGenerator`, implement `generate()` and `name()`,
register in `GeneratorFactory.cpp`.

---

## Architecture

See [`docs/architecture.md`](docs/architecture.md) for the full component
diagram and design-pattern mapping.

**Key patterns:**

- **Strategy** — `GraphAlgorithm` and `GraphGenerator` are pure interfaces;
  concrete implementations are selected at runtime.
- **Factory + Singleton** — `AlgorithmFactory` / `GeneratorFactory` map name
  strings to `std::unique_ptr` constructors; registration happens in the
  factory constructor, requiring no external registration calls.
- **Pipeline** — `BenchmarkRunner` is the sole orchestrator. Algorithms never
  write files; generators never run algorithms.

---

## Resume Bullet Points

- Engineered a **C++20 graph benchmarking framework** with 9 algorithms,
  5 generators, and a JSON-driven pipeline that exports CSV/JSON results
  and renders matplotlib performance plots — zero recompilation needed to
  switch workloads.
- Implemented **Dijkstra, Bellman-Ford, Prim, Kruskal, and Tarjan Bridges**
  as interchangeable Strategy-pattern components sharing a uniform interface
  and instrumented with wall-clock timing and RSS memory sampling.
- Applied **Factory + Strategy design patterns** via self-registering singleton
  factories; extending the framework with a new algorithm requires touching
  exactly two files.
- Built an **83-test GoogleTest suite** covering graph correctness (edge
  counts, weight validation, path reconstruction), algorithm invariants
  (MST weight parity between Prim and Kruskal, cycle detection, bridge
  counting), and utility components.
- Authored a **reproducible CMake build** using `FetchContent` for
  nlohmann/json and GoogleTest — a clean checkout builds and passes all
  tests with a single `cmake --build` invocation.

---

## 30-Second Elevator Pitch

"Meridian is a C++20 framework I built to deeply understand graph algorithm
performance characteristics. You define a graph generator, a list of algorithms,
and an iteration count in a JSON file. The engine generates the graph, runs
every algorithm back to back, collects timing and memory metrics, and writes
CSV output that a Python script turns into five publication-quality plots.
The architecture uses the Strategy and Factory patterns, so adding a new
algorithm means implementing one virtual function and one line of registration —
no other files change. It ships with 83 unit tests and builds from scratch with
a single CMake command."

---

## Interview Explanation (5 minutes)

**"Walk me through the design."**

Start at `main.cpp`: it parses a JSON config with `ConfigParser`, hands a
`BenchmarkConfig` struct to `BenchmarkRunner`, and calls `run()`.

`BenchmarkRunner::run()` asks `GeneratorFactory::instance().create("RandomGraph")`
for a generator, calls `generate(config)` to get a `const Graph&`, then iterates
over the algorithm list. For each name it asks `AlgorithmFactory::instance().create(name)`,
snaps an RSS reading, calls `algorithm->run(graph, source, metrics)`, snaps RSS
again, and pushes the populated `Metrics` struct into `ResultExporter`.

`Graph` is a plain adjacency-list with a `std::vector<std::vector<pair<int,double>>>`.
`addEdge` inserts both directions for undirected graphs and bumps a counter once,
so `numEdges()` always returns logical edge count. `edges()` returns each undirected
edge once by only emitting arcs where `from <= to`.

Algorithms communicate results back through `AlgorithmResult` (visit order,
distances, predecessor array, MST/bridge edges) and write performance counters
into the `Metrics&` reference. They never touch files.

At the end, `ResultExporter` writes a CSV (one row per run) and a JSON summary
(per-algorithm mean/std/min/max). The Python script reads the CSV with pandas
and produces five plots.

**"Why Strategy + Factory?"**

Strategy lets the benchmarking loop be completely generic — it never imports
`Dijkstra.h` directly. The factory maps a string name (from the JSON) to a
`unique_ptr<GraphAlgorithm>`. Adding an algorithm is two files and one
`registerAlgorithm` line; no other code changes, no recompilation elsewhere.

---

## Potential Future Work

- **Parallel benchmarking** — run algorithm iterations concurrently with
  `std::jthread` and report thread-safe aggregates.
- **Additional algorithms** — A*, Floyd-Warshall, Johnson's, SCC (Tarjan/Kosaraju),
  bipartite matching, max-flow.
- **Scale sweep mode** — single JSON entry with a `sizes: [100, 500, 1000, 5000]`
  array; BenchmarkRunner generates one graph per size automatically.
- **CI integration** — GitHub Actions workflow running `cmake --build` and
  `ctest` on Ubuntu and macOS matrix.
- **Web dashboard** — replace matplotlib with a lightweight HTML/JS report
  generated directly from the JSON summary.
