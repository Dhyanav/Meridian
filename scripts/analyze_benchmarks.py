#!/usr/bin/env python3
"""
Meridian — Statistical Benchmark Analyser
Reads a results CSV and prints a formatted report + saves a JSON analysis file.

Usage:
    python3 scripts/analyze_benchmarks.py [results.csv] [output.json]
"""

import json
import math
import os
import sys

import pandas as pd


# ── Statistics helpers ────────────────────────────────────────────────────

def _stats(series: pd.Series) -> dict:
    s = series.dropna()
    if len(s) == 0:
        return {"mean": 0.0, "std": 0.0, "min": 0.0, "max": 0.0, "median": 0.0}
    return {
        "mean":   float(s.mean()),
        "std":    float(s.std(ddof=1)) if len(s) > 1 else 0.0,
        "min":    float(s.min()),
        "max":    float(s.max()),
        "median": float(s.median()),
    }


# ── Data loading ──────────────────────────────────────────────────────────

def load(csv_path: str) -> pd.DataFrame:
    if not os.path.exists(csv_path):
        print(f"[error] File not found: {csv_path}", file=sys.stderr)
        sys.exit(1)
    return pd.read_csv(csv_path)


# ── Analysis ──────────────────────────────────────────────────────────────

def analyse(df: pd.DataFrame) -> dict:
    report: dict = {
        "total_runs": len(df),
        "algorithms": {},
    }

    for algo in sorted(df["algorithm"].unique()):
        sub = df[df["algorithm"] == algo]
        entry: dict = {
            "runs":             int(len(sub)),
            "generator":        str(sub["generator"].iloc[0]) if "generator" in sub.columns else "?",
            "graph_size":       int(sub["graph_size"].iloc[0]),
            "num_edges":        int(sub["num_edges"].iloc[0]),
            "runtime_ms":       _stats(sub["runtime_ms"]),
            "nodes_visited":    _stats(sub["nodes_visited"]),
            "edge_relaxations": _stats(sub["edge_relaxations"]),
        }

        if "mst_weight" in sub.columns and sub["mst_weight"].sum() > 0:
            entry["mst_weight"] = _stats(sub["mst_weight"])

        if "bridge_count" in sub.columns and sub["bridge_count"].sum() > 0:
            entry["bridge_count"] = _stats(sub["bridge_count"])

        if "topo_order_valid" in sub.columns:
            entry["topo_order_valid"] = bool(sub["topo_order_valid"].any())

        report["algorithms"][algo] = entry

    return report


# ── Console report ────────────────────────────────────────────────────────

SEP  = "═" * 70
SEP2 = "─" * 70

def print_report(report: dict) -> None:
    print(f"\n{SEP}")
    print("  MERIDIAN — BENCHMARK ANALYSIS REPORT")
    print(f"  Total runs : {report['total_runs']}")
    print(SEP)

    for algo, entry in sorted(report["algorithms"].items()):
        rt = entry["runtime_ms"]
        nv = entry["nodes_visited"]
        er = entry["edge_relaxations"]

        print(f"\n{SEP2}")
        print(f"  {algo}")
        print(SEP2)
        print(f"  Runs            : {entry['runs']}")
        print(f"  Generator       : {entry['generator']}")
        print(f"  Graph size      : V={entry['graph_size']}  E={entry['num_edges']}")
        print(f"  Runtime         : {rt['mean']:.4f} ms  ± {rt['std']:.4f}")
        print(f"  Runtime range   : [{rt['min']:.4f},  {rt['max']:.4f}] ms")
        print(f"  Runtime median  : {rt['median']:.4f} ms")
        print(f"  Nodes visited   : {nv['mean']:,.0f}  (max {nv['max']:,.0f})")
        print(f"  Edge relax.     : {er['mean']:,.0f}  (max {er['max']:,.0f})")

        if "mst_weight" in entry:
            mw = entry["mst_weight"]
            print(f"  MST weight      : {mw['mean']:.4f}  (± {mw['std']:.4f})")

        if "bridge_count" in entry:
            bc = entry["bridge_count"]
            print(f"  Bridges found   : {bc['mean']:.0f}")

        if "topo_order_valid" in entry:
            valid = "✓ yes" if entry["topo_order_valid"] else "✗ no"
            print(f"  Topo valid      : {valid}")

    print(f"\n{SEP}\n")


# ── Entry point ───────────────────────────────────────────────────────────

def main() -> None:
    csv_path  = sys.argv[1] if len(sys.argv) > 1 else "results/benchmark_results.csv"
    json_path = sys.argv[2] if len(sys.argv) > 2 else "results/analysis_report.json"

    df     = load(csv_path)
    report = analyse(df)
    print_report(report)

    os.makedirs(os.path.dirname(json_path) or ".", exist_ok=True)
    with open(json_path, "w") as f:
        json.dump(report, f, indent=2)
    print(f"Analysis JSON saved: {json_path}")


if __name__ == "__main__":
    main()
