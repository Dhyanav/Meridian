# Meridian — Project Statistics

> All statistics are measured directly from the repository source tree.
> No numbers are invented.

## Source File Count

| Category          | Headers | Sources | Total |
|-------------------|---------|---------|-------|
| Core              | 4       | 2       | 6     |
| Utilities         | 3       | 3       | 6     |
| Algorithms        | 9       | 9       | 18    |
| Generators        | 5       | 5       | 10    |
| Benchmark Infra   | 5       | 5       | 10    |
| Entry Point       | —       | 1       | 1     |
| **Total C++**     | **26**  | **25**  | **51**|
| Tests             | —       | 4       | 4     |
| Python scripts    | —       | 2       | 2     |
| Config files      | —       | 2       | 2     |
| **Grand total**   |         |         | **59**|

## Algorithms Implemented

**Traversal (2):** BFS, DFS

**Shortest Paths (2):** Dijkstra (O((V+E) log V)), Bellman-Ford (O(VE))

**Minimum Spanning Tree (2):** Prim (O((V+E) log V)), Kruskal (O(E log E))

**Connectivity (1):** Tarjan's Bridge Finding (O(V+E))

**Topological Sort (2):** DFS-based, Kahn's BFS-based — both O(V+E)

**Total: 9 algorithms**

## Graph Generators Implemented

RandomGraph (Erdős–Rényi G(n,p)), RandomTree (Prüfer sequence),
RandomDAG (topological order construction), GridGraph (2-D lattice),
CompleteGraph (Kₙ)

**Total: 5 generators**

## Supporting Data Structures

- **UnionFind** — path-halving + union-by-rank, O(α(n)) amortised
- **Timer** — `std::chrono::high_resolution_clock`
- **Logger** — thread-safe singleton, mutex-guarded
- **Metrics** — per-run performance counters with CSV/JSON serialisation

## Test Coverage

| Test suite          | Test cases |
|---------------------|-----------|
| test_graph          | 14        |
| test_generators     | 20        |
| test_algorithms     | 28        |
| test_utilities      | 21        |
| **Total**           | **83**    |

## Build System

- CMake 3.20+ with `FetchContent` dependency management
- C++20 standard (structured bindings, `std::filesystem`, concepts-ready)
- Zero external headers to manually install: nlohmann/json and GoogleTest
  are fetched and built automatically
- Single static library (`meridian_lib`) linked by both the main binary
  and the test binary

## Output Pipeline

```
./meridian configs/default.json
    → results/benchmark_results.csv   (raw per-run metrics)
    → results/benchmark_summary.json  (per-algorithm aggregates)

python3 scripts/plot_results.py results/benchmark_results.csv
    → plots/runtime_vs_size.png
    → plots/runtime_bar.png
    → plots/nodes_visited.png
    → plots/edge_relaxations.png
    → plots/performance_heatmap.png

python3 scripts/analyze_benchmarks.py results/benchmark_results.csv
    → results/analysis_report.json
    → console formatted report
```

## Lines of Code

Run from repo root to reproduce:

```bash
find src include -name "*.cpp" -o -name "*.h" | xargs wc -l | tail -1
find tests      -name "*.cpp"                 | xargs wc -l | tail -1
```
