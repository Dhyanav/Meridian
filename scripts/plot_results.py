#!/usr/bin/env python3
"""
Meridian — Benchmark Visualisation
Reads benchmark_results.csv and writes five plots to plots/.

Usage:
    python3 scripts/plot_results.py results/benchmark_results.csv
"""

import sys
import os
import pandas as pd
import matplotlib
matplotlib.use("Agg")          # headless / CI-friendly backend
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
import numpy as np

# ── Configuration ─────────────────────────────────────────────────────────
PLOTS_DIR   = "plots"
DPI         = 150
STYLE_CYCLE = plt.rcParams["axes.prop_cycle"].by_key()["color"]
FONT_TITLE  = {"fontsize": 14, "fontweight": "bold"}
FONT_LABEL  = {"fontsize": 12}

os.makedirs(PLOTS_DIR, exist_ok=True)


# ── Data loading ──────────────────────────────────────────────────────────

def load(csv_path: str) -> pd.DataFrame:
    if not os.path.exists(csv_path):
        print(f"[error] CSV not found: {csv_path}", file=sys.stderr)
        sys.exit(1)
    df = pd.read_csv(csv_path)
    print(f"Loaded {len(df)} rows from {csv_path}")
    print(f"Algorithms: {sorted(df['algorithm'].unique())}\n")
    return df


# ── Plot 1: Runtime vs Graph Size ─────────────────────────────────────────

def plot_runtime_vs_size(df: pd.DataFrame) -> None:
    fig, ax = plt.subplots(figsize=(10, 6))
    algos = sorted(df["algorithm"].unique())

    for i, algo in enumerate(algos):
        sub = df[df["algorithm"] == algo]
        grp = (
            sub.groupby("graph_size")["runtime_ms"]
            .agg(["mean", "std"])
            .reset_index()
        )
        grp["std"] = grp["std"].fillna(0)
        color = STYLE_CYCLE[i % len(STYLE_CYCLE)]
        ax.errorbar(
            grp["graph_size"], grp["mean"],
            yerr=grp["std"],
            label=algo, marker="o", capsize=4,
            color=color, linewidth=1.8
        )

    ax.set_xlabel("Graph Size (vertices)", **FONT_LABEL)
    ax.set_ylabel("Runtime (ms)", **FONT_LABEL)
    ax.set_title("Algorithm Runtime vs Graph Size", **FONT_TITLE)
    ax.legend(fontsize=9, loc="upper left")
    ax.grid(True, alpha=0.3)
    ax.yaxis.set_minor_locator(ticker.AutoMinorLocator())
    plt.tight_layout()
    out = os.path.join(PLOTS_DIR, "runtime_vs_size.png")
    plt.savefig(out, dpi=DPI)
    plt.close()
    print(f"  saved: {out}")


# ── Plot 2: Mean Runtime Bar Chart ────────────────────────────────────────

def plot_runtime_bar(df: pd.DataFrame) -> None:
    fig, ax = plt.subplots(figsize=(10, 6))
    grp = df.groupby("algorithm")["runtime_ms"].mean().sort_values(ascending=False)
    std = df.groupby("algorithm")["runtime_ms"].std().reindex(grp.index).fillna(0)

    bars = ax.bar(
        grp.index, grp.values,
        yerr=std.values,
        color=STYLE_CYCLE[: len(grp)],
        edgecolor="black", linewidth=0.6,
        capsize=5, error_kw={"elinewidth": 1.2}
    )
    ax.set_xlabel("Algorithm", **FONT_LABEL)
    ax.set_ylabel("Mean Runtime (ms)", **FONT_LABEL)
    ax.set_title("Mean Runtime per Algorithm", **FONT_TITLE)
    ax.tick_params(axis="x", rotation=30)
    ax.grid(True, axis="y", alpha=0.3)
    for bar, val in zip(bars, grp.values):
        ax.text(
            bar.get_x() + bar.get_width() / 2,
            bar.get_height() + 0.005,
            f"{val:.3f}", ha="center", va="bottom", fontsize=8
        )
    plt.tight_layout()
    out = os.path.join(PLOTS_DIR, "runtime_bar.png")
    plt.savefig(out, dpi=DPI)
    plt.close()
    print(f"  saved: {out}")


# ── Plot 3: Nodes Visited ─────────────────────────────────────────────────

def plot_nodes_visited(df: pd.DataFrame) -> None:
    fig, ax = plt.subplots(figsize=(10, 6))
    grp = df.groupby("algorithm")["nodes_visited"].mean().sort_values(ascending=False)
    bars = ax.bar(
        grp.index, grp.values,
        color=STYLE_CYCLE[: len(grp)],
        edgecolor="black", linewidth=0.6
    )
    ax.set_xlabel("Algorithm", **FONT_LABEL)
    ax.set_ylabel("Mean Nodes Visited", **FONT_LABEL)
    ax.set_title("Mean Nodes Visited per Algorithm", **FONT_TITLE)
    ax.tick_params(axis="x", rotation=30)
    ax.grid(True, axis="y", alpha=0.3)
    for bar, val in zip(bars, grp.values):
        ax.text(
            bar.get_x() + bar.get_width() / 2,
            bar.get_height(),
            f"{int(val):,}", ha="center", va="bottom", fontsize=8
        )
    plt.tight_layout()
    out = os.path.join(PLOTS_DIR, "nodes_visited.png")
    plt.savefig(out, dpi=DPI)
    plt.close()
    print(f"  saved: {out}")


# ── Plot 4: Edge Relaxations ──────────────────────────────────────────────

def plot_edge_relaxations(df: pd.DataFrame) -> None:
    fig, ax = plt.subplots(figsize=(10, 6))
    grp = df.groupby("algorithm")["edge_relaxations"].mean().sort_values(ascending=False)
    bars = ax.bar(
        grp.index, grp.values,
        color=STYLE_CYCLE[: len(grp)],
        edgecolor="black", linewidth=0.6
    )
    ax.set_xlabel("Algorithm", **FONT_LABEL)
    ax.set_ylabel("Mean Edge Relaxations", **FONT_LABEL)
    ax.set_title("Mean Edge Relaxations per Algorithm", **FONT_TITLE)
    ax.tick_params(axis="x", rotation=30)
    ax.grid(True, axis="y", alpha=0.3)
    for bar, val in zip(bars, grp.values):
        ax.text(
            bar.get_x() + bar.get_width() / 2,
            bar.get_height(),
            f"{int(val):,}", ha="center", va="bottom", fontsize=8
        )
    plt.tight_layout()
    out = os.path.join(PLOTS_DIR, "edge_relaxations.png")
    plt.savefig(out, dpi=DPI)
    plt.close()
    print(f"  saved: {out}")


# ── Plot 5: Performance Heatmap ───────────────────────────────────────────

def plot_heatmap(df: pd.DataFrame) -> None:
    metrics = ["runtime_ms", "nodes_visited", "edge_relaxations"]
    labels  = ["Runtime (ms)", "Nodes Visited", "Edge Relaxations"]
    summary = df.groupby("algorithm")[metrics].mean()

    # Normalise each column to [0, 1] for visual comparison.
    normalised = (summary - summary.min()) / (summary.max() - summary.min() + 1e-12)

    n_algos = len(summary)
    fig, ax = plt.subplots(figsize=(9, max(3, n_algos * 0.65)))
    im = ax.imshow(normalised.values, cmap="YlOrRd", aspect="auto", vmin=0, vmax=1)

    ax.set_xticks(range(len(metrics)))
    ax.set_xticklabels(labels, fontsize=11)
    ax.set_yticks(range(n_algos))
    ax.set_yticklabels(summary.index, fontsize=10)
    ax.set_title("Performance Heatmap (column-normalised)", **FONT_TITLE)

    # Annotate each cell with the raw mean value.
    for i in range(n_algos):
        for j, col in enumerate(metrics):
            raw = summary.iloc[i][col]
            text = f"{raw:.1f}" if raw < 10_000 else f"{raw:,.0f}"
            ax.text(j, i, text, ha="center", va="center",
                    fontsize=7.5, color="black")

    plt.colorbar(im, ax=ax, label="Normalised score")
    plt.tight_layout()
    out = os.path.join(PLOTS_DIR, "performance_heatmap.png")
    plt.savefig(out, dpi=DPI)
    plt.close()
    print(f"  saved: {out}")


# ── Entry point ───────────────────────────────────────────────────────────

def main() -> None:
    csv_path = sys.argv[1] if len(sys.argv) > 1 else "results/benchmark_results.csv"
    df = load(csv_path)

    print("Generating plots...")
    plot_runtime_vs_size(df)
    plot_runtime_bar(df)
    plot_nodes_visited(df)
    plot_edge_relaxations(df)
    plot_heatmap(df)
    print(f"\nAll plots written to: {PLOTS_DIR}/")


if __name__ == "__main__":
    main()
