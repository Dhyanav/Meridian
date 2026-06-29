# Meridian — Architecture

## Component Map

```
┌─────────────────────────────────────────────────────────────────────┐
│                          src/main.cpp                               │
│             (CLI entry-point, ConfigParser → BenchmarkRunner)       │
└──────────────────────────────┬──────────────────────────────────────┘
                               │
                               ▼
┌──────────────────────────────────────────────────────────────────┐
│                       BenchmarkRunner                            │
│  Orchestrates: generate → [run × iterations] → export           │
└─────┬───────────────┬───────────────────┬────────────────────────┘
      │               │                   │
      ▼               ▼                   ▼
┌──────────┐  ┌──────────────┐  ┌────────────────┐
│Generator │  │  Algorithm   │  │ ResultExporter │
│ Factory  │  │  Factory     │  │  (CSV + JSON)  │
└────┬─────┘  └──────┬───────┘  └────────────────┘
     │               │
     ▼               ▼
┌───────────────┐ ┌──────────────────────────────────────────────┐
│ GraphGenerator│ │              GraphAlgorithm                  │
│  (abstract)   │ │               (abstract)                     │
└───────┬───────┘ └──────────────────────┬───────────────────────┘
        │                                │
   ┌────┴────────────┐         ┌─────────┴────────────────────────┐
   │  Implementations│         │          Implementations          │
   │  ─────────────  │         │  ──────────────────────────────  │
   │  RandomGraph    │         │  BFS              Prim           │
   │  RandomTree     │         │  DFS              Kruskal        │
   │  RandomDAG      │         │  Dijkstra         TarjanBridges  │
   │  GridGraph      │         │  BellmanFord      DFSTopoSort    │
   │  CompleteGraph  │         │                   KahnTopoSort   │
   └─────────────────┘         └──────────────────────────────────┘
           │                                │
           └──────────────┬─────────────────┘
                          ▼
                   ┌─────────────┐
                   │    Graph    │  ← adjacency list (core data structure)
                   └─────────────┘
                          │
              ┌───────────┴──────────┐
              ▼                      ▼
        ┌──────────┐         ┌────────────┐
        │UnionFind │         │  Metrics   │
        │(Kruskal) │         │  Timer     │
        └──────────┘         │  Logger    │
                             └────────────┘
```

## Design Patterns

| Pattern   | Where used |
|-----------|-----------|
| Strategy  | `GraphAlgorithm` — every algorithm is interchangeable |
| Strategy  | `GraphGenerator` — every generator is interchangeable |
| Factory   | `AlgorithmFactory`, `GeneratorFactory` — name → instance |
| Singleton | `AlgorithmFactory`, `GeneratorFactory`, `Logger` |
| Pipeline  | `BenchmarkRunner` orchestrates generate → run → export |

## Data Flow

```
JSON config
    │
    ▼ ConfigParser::parseFile()
BenchmarkConfig
    │
    ▼ GeneratorFactory::create()
GraphGenerator::generate()
    │
    ▼
Graph  ────────────────────────────────────────────┐
    │                                              │
    ▼ AlgorithmFactory::create() × iterations     │
GraphAlgorithm::run(graph, source, metrics)        │
    │                                              │
    ▼                                              │
AlgorithmResult   Metrics                          │
                      │                            │
                      ▼ ResultExporter::addResult()│
                  ResultExporter                   │
                      │                            │
              ┌───────┴──────────┐                 │
              ▼                  ▼                 │
          CSV file           JSON file             │
              │                  │                 │
              ▼                  ▼                 │
       plot_results.py    analyze_benchmarks.py ◄──┘
              │
              ▼
          plots/*.png
```

## Key Design Invariants

1. **Algorithms never write files** — only BenchmarkRunner/ResultExporter do.
2. **Generators never run algorithms** — they produce a Graph and return.
3. **Graph is immutable after construction** (algorithms take `const Graph&`).
4. **Metrics ownership** — BenchmarkRunner owns all Metrics objects; algorithms only
   write into a reference passed to them.
5. **JSON config drives everything** — no recompilation needed to change
   graph size, algorithm selection, iteration count, or output paths.
