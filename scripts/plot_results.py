#!/usr/bin/env python3
"""
Plot analysis results from CSV outputs.
Generates connectivity comparison, scenario impact, and Fiedler distribution figures.
"""

from pathlib import Path
import sys

# Use non-interactive backend to avoid display issues
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTS = Path("results")
METRICS = RESULTS / "metrics.csv"
CLUSTERS = RESULTS / "clusters.csv"


def ensure_inputs() -> None:
    """Verify required CSV files exist."""
    if not METRICS.exists():
        raise FileNotFoundError(f"missing metrics file: {METRICS}")
    if not CLUSTERS.exists():
        raise FileNotFoundError(f"missing clusters file: {CLUSTERS}")


def plot_connectivity(metrics_df) -> None:
    """Plot connectivity comparison across datasets."""
    import matplotlib.pyplot as plt
    import numpy as np

    datasets = metrics_df["dataset"].tolist()
    components = metrics_df["components"].tolist()
    isolated = metrics_df["isolated_stations"].tolist()
    lambda2 = metrics_df["lambda2_laplacian"].tolist()

    fig, axes = plt.subplots(1, 3, figsize=(14, 5))

    # Components bar chart
    axes[0].bar(range(len(datasets)), components, color="steelblue", alpha=0.7)
    axes[0].set_title("Number of Components", fontsize=12, fontweight="bold")
    axes[0].set_ylabel("Count")
    axes[0].set_xticks(range(len(datasets)))
    axes[0].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[0].grid(axis="y", alpha=0.3)

    # Isolated stations bar chart
    axes[1].bar(range(len(datasets)), isolated, color="coral", alpha=0.7)
    axes[1].set_title("Isolated Stations", fontsize=12, fontweight="bold")
    axes[1].set_ylabel("Count")
    axes[1].set_xticks(range(len(datasets)))
    axes[1].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[1].grid(axis="y", alpha=0.3)

    # Lambda2 bar chart (algebraic connectivity)
    axes[2].bar(range(len(datasets)), lambda2, color="lightgreen", alpha=0.7)
    axes[2].set_title("Algebraic Connectivity (λ₂)", fontsize=12, fontweight="bold")
    axes[2].set_ylabel("λ₂ Value")
    axes[2].set_xticks(range(len(datasets)))
    axes[2].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[2].grid(axis="y", alpha=0.3)
    axes[2].axhline(y=0, color="red", linestyle="--", linewidth=1, alpha=0.5)

    plt.tight_layout()
    plt.savefig(
        RESULTS / "fig_connectivity_comparison.png", dpi=180, bbox_inches="tight"
    )
    plt.close()
    print("✓ Generated fig_connectivity_comparison.png")


def plot_scenario_impact(metrics_df) -> None:
    """Plot baseline vs scenario removal impact."""
    import matplotlib.pyplot as plt

    baseline_data = metrics_df[
        metrics_df["dataset"].str.contains("baseline", case=False)
    ]
    scenario_data = metrics_df[metrics_df["dataset"].str.contains("remove", case=False)]

    if len(baseline_data) == 0 or len(scenario_data) == 0:
        print("⚠ Skipping scenario plot: baseline or removal scenario not found")
        return

    baseline = baseline_data.iloc[0]
    scenario = scenario_data.iloc[0]

    metrics_names = ["edges", "components", "isolated_stations"]
    baseline_vals = [baseline[m] for m in metrics_names]
    scenario_vals = [scenario[m] for m in metrics_names]

    fig, ax = plt.subplots(figsize=(10, 6))

    x = range(len(metrics_names))
    width = 0.35

    bars1 = ax.bar(
        [i - width / 2 for i in x],
        baseline_vals,
        width,
        label="Baseline",
        color="steelblue",
        alpha=0.8,
    )
    bars2 = ax.bar(
        [i + width / 2 for i in x],
        scenario_vals,
        width,
        label="Top 10% Edges Removed",
        color="orangered",
        alpha=0.8,
    )

    ax.set_title(
        "Impact of Removing Top 10% Weighted Edges", fontsize=13, fontweight="bold"
    )
    ax.set_ylabel("Count / Value")
    ax.set_xticks(x)
    ax.set_xticklabels(["Edges", "Components", "Isolated Stations"])
    ax.legend(fontsize=10)
    ax.grid(axis="y", alpha=0.3)

    # Add value labels on bars
    for bars in [bars1, bars2]:
        for bar in bars:
            height = bar.get_height()
            ax.text(
                bar.get_x() + bar.get_width() / 2.0,
                height,
                f"{int(height)}",
                ha="center",
                va="bottom",
                fontsize=9,
            )

    plt.tight_layout()
    plt.savefig(RESULTS / "fig_scenario_impact.png", dpi=180, bbox_inches="tight")
    plt.close()
    print("✓ Generated fig_scenario_impact.png")


def plot_fiedler_distribution(clusters_df) -> None:
    """Plot Fiedler vector value distribution."""
    import matplotlib.pyplot as plt

    fiedler_vals = clusters_df["fiedler_value"].dropna().tolist()

    if not fiedler_vals:
        print("⚠ Skipping Fiedler plot: no Fiedler values found")
        return

    fig, ax = plt.subplots(figsize=(10, 6))

    ax.hist(
        fiedler_vals, bins=30, color="mediumslateblue", alpha=0.7, edgecolor="black"
    )
    ax.axvline(
        x=0, color="red", linestyle="--", linewidth=2, label="Split threshold (0)"
    )
    ax.set_title(
        "Fiedler Vector Distribution (Spectral Clustering)",
        fontsize=13,
        fontweight="bold",
    )
    ax.set_xlabel("Fiedler Value")
    ax.set_ylabel("Frequency (Number of Stations)")
    ax.legend(fontsize=10)
    ax.grid(axis="y", alpha=0.3)

    plt.tight_layout()
    plt.savefig(RESULTS / "fig_fiedler_distribution.png", dpi=180, bbox_inches="tight")
    plt.close()
    print("✓ Generated fig_fiedler_distribution.png")


def main() -> None:
    """Main entry point."""
    try:
        import pandas as pd
    except ImportError as exc:
        raise SystemExit(
            "Error: plotting requires pandas. Install with: pip install pandas matplotlib"
        ) from exc

    try:
        import matplotlib.pyplot as plt
    except ImportError as exc:
        raise SystemExit(
            "Error: plotting requires matplotlib. Install with: pip install pandas matplotlib"
        ) from exc

    ensure_inputs()

    print("Loading CSV outputs...")
    metrics = pd.read_csv(METRICS)
    clusters = pd.read_csv(CLUSTERS)

    print("Generating plots...")
    plot_connectivity(metrics)
    plot_scenario_impact(metrics)
    plot_fiedler_distribution(clusters)

    print("\n✓ All plots generated successfully!")
    print(f"Output directory: {RESULTS.resolve()}")


if __name__ == "__main__":
    main()
