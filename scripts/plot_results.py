#!/usr/bin/env python3
"""Generate analysis plots from CSV outputs."""

from pathlib import Path
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTS = Path("results")
METRICS = RESULTS / "metrics.csv"
CLUSTERS = RESULTS / "clusters.csv"
COMPONENTS = RESULTS / "component_metrics.csv"


def ensure_inputs() -> None:
    """Check that CSV files exist."""
    if not METRICS.exists():
        raise FileNotFoundError(f"missing metrics file: {METRICS}")
    if not CLUSTERS.exists():
        raise FileNotFoundError(f"missing clusters file: {CLUSTERS}")
    if not COMPONENTS.exists():
        raise FileNotFoundError(f"missing component metrics file: {COMPONENTS}")


def plot_connectivity(metrics_df) -> None:
    """Plot components, isolated stations, and lambda2 across datasets."""
    if "removal_percent" in metrics_df.columns:
        summary_df = metrics_df[metrics_df["removal_percent"].isin([0, 10])].copy()
        if summary_df.empty:
            summary_df = metrics_df.copy()
    else:
        summary_df = metrics_df.copy()

    datasets = summary_df["dataset"].tolist()
    components = summary_df["components"].tolist()
    isolated = summary_df["isolated_stations"].tolist()
    lambda2 = summary_df["lambda2_laplacian"].tolist()

    fig, axes = plt.subplots(1, 3, figsize=(14, 5))

    axes[0].bar(range(len(datasets)), components, color="steelblue", alpha=0.7)
    axes[0].set_title("Components", fontsize=12, fontweight="bold")
    axes[0].set_ylabel("Count")
    axes[0].set_xticks(range(len(datasets)))
    axes[0].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[0].grid(axis="y", alpha=0.3)

    axes[1].bar(range(len(datasets)), isolated, color="coral", alpha=0.7)
    axes[1].set_title("Isolated Stations", fontsize=12, fontweight="bold")
    axes[1].set_ylabel("Count")
    axes[1].set_xticks(range(len(datasets)))
    axes[1].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[1].grid(axis="y", alpha=0.3)

    axes[2].bar(range(len(datasets)), lambda2, color="lightgreen", alpha=0.7)
    axes[2].set_title(
        "Algebraic Connectivity (lambda2)", fontsize=12, fontweight="bold"
    )
    axes[2].set_ylabel("lambda2 Value")
    axes[2].set_xticks(range(len(datasets)))
    axes[2].set_xticklabels(datasets, rotation=45, ha="right", fontsize=9)
    axes[2].grid(axis="y", alpha=0.3)
    axes[2].axhline(y=0, color="red", linestyle="--", linewidth=1, alpha=0.5)

    plt.tight_layout()
    plt.savefig(
        RESULTS / "fig_connectivity_comparison.png", dpi=180, bbox_inches="tight"
    )
    plt.close()
    print("Generated fig_connectivity_comparison.png")


def plot_scenario_impact(metrics_df) -> None:
    """Plot baseline vs 10% removal impact."""
    import matplotlib.pyplot as plt

    baseline_data = metrics_df[
        metrics_df["dataset"].str.contains("baseline", case=False)
    ]
    scenario_data = metrics_df[
        metrics_df["dataset"].str.contains("scenario_10pct_removed", case=False)
    ]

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


def plot_removal_sweep(metrics_df) -> None:
    """Plot how metrics evolve as 1-50% of weighted edges are removed."""
    sweep = metrics_df[metrics_df["removal_percent"] > 0].copy()
    if sweep.empty:
        print("⚠ Skipping sweep plot: no scenario rows found")
        return

    sweep = sweep.sort_values("removal_percent")

    fig, axes = plt.subplots(2, 2, figsize=(12, 8))

    axes[0, 0].plot(
        sweep["removal_percent"],
        sweep["components"],
        marker="o",
        markersize=3,
        color="firebrick",
    )
    axes[0, 0].set_title("Connected Components vs Edge Removal %")
    axes[0, 0].set_xlabel("Edge removal (%)")
    axes[0, 0].set_ylabel("Components")
    axes[0, 0].grid(alpha=0.3)

    axes[0, 1].plot(
        sweep["removal_percent"],
        sweep["isolated_stations"],
        marker="o",
        markersize=3,
        color="darkorange",
    )
    axes[0, 1].set_title("Isolated Stations vs Edge Removal %")
    axes[0, 1].set_xlabel("Edge removal (%)")
    axes[0, 1].set_ylabel("Isolated stations")
    axes[0, 1].grid(alpha=0.3)

    axes[1, 0].plot(
        sweep["removal_percent"],
        sweep["cycle_rank"],
        marker="o",
        markersize=3,
        color="slateblue",
    )
    axes[1, 0].set_title("Cycle Rank vs Edge Removal %")
    axes[1, 0].set_xlabel("Edge removal (%)")
    axes[1, 0].set_ylabel("Cycle rank")
    axes[1, 0].grid(alpha=0.3)

    axes[1, 1].plot(
        sweep["removal_percent"],
        sweep["lambda1_adjacency"],
        marker="o",
        markersize=3,
        color="seagreen",
    )
    axes[1, 1].set_title("Leading Adjacency Eigenvalue vs Edge Removal %")
    axes[1, 1].set_xlabel("Edge removal (%)")
    axes[1, 1].set_ylabel("lambda1(A)")
    axes[1, 1].grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(RESULTS / "fig_removal_sweep.png", dpi=180, bbox_inches="tight")
    plt.close()
    print("✓ Generated fig_removal_sweep.png")


def plot_fiedler_distribution(clusters_df) -> None:
    """Plot Fiedler values and zero/non-zero split for disconnected graphs."""
    import matplotlib.pyplot as plt

    fiedler_vals = clusters_df["fiedler_value"].dropna().tolist()

    if not fiedler_vals:
        print("⚠ Skipping Fiedler plot: no Fiedler values found")
        return

    eps = 1e-9
    zero_count = sum(1 for val in fiedler_vals if abs(val) <= eps)
    non_zero_count = len(fiedler_vals) - zero_count

    fig, axes = plt.subplots(1, 2, figsize=(13, 5))

    axes[0].hist(
        fiedler_vals, bins=30, color="mediumslateblue", alpha=0.7, edgecolor="black"
    )
    axes[0].axvline(
        x=0, color="red", linestyle="--", linewidth=2, label="split threshold (0)"
    )
    axes[0].set_title("Fiedler Value Histogram")
    axes[0].set_xlabel("Fiedler value")
    axes[0].set_ylabel("Station count")
    axes[0].legend(fontsize=9)
    axes[0].grid(axis="y", alpha=0.3)

    bars = axes[1].bar(
        ["near-zero", "non-zero"],
        [zero_count, non_zero_count],
        color=["steelblue", "orangered"],
        alpha=0.8,
    )
    axes[1].set_title("Fiedler Degeneracy Check")
    axes[1].set_ylabel("Station count")
    axes[1].grid(axis="y", alpha=0.3)

    total = len(fiedler_vals)
    for bar, count in zip(bars, [zero_count, non_zero_count]):
        pct = 100.0 * count / total if total else 0.0
        axes[1].text(
            bar.get_x() + bar.get_width() / 2,
            count,
            f"{count} ({pct:.1f}%)",
            ha="center",
            va="bottom",
            fontsize=9,
        )

    plt.tight_layout()
    plt.savefig(RESULTS / "fig_fiedler_distribution.png", dpi=180, bbox_inches="tight")
    plt.close()
    print("✓ Generated fig_fiedler_distribution.png")


def plot_component_breakdown(component_df) -> None:
    """Plot per-component metrics for disconnected baseline clusters."""
    if component_df.empty:
        print("⚠ Skipping component breakdown: no component rows found")
        return

    comp = component_df.copy()
    if "removal_percent" in comp.columns:
        comp = comp[comp["removal_percent"] == 0].copy()
    if comp.empty:
        print("⚠ Skipping component breakdown: no baseline component rows found")
        return

    comp = comp.sort_values("stations", ascending=False).reset_index(drop=True)
    comp["component_id"] = [i + 1 for i in range(len(comp))]

    fig, axes = plt.subplots(1, 2, figsize=(13, 5))

    axes[0].bar(comp["component_id"], comp["stations"], color="steelblue", alpha=0.8)
    axes[0].set_title("Stations per Connected Component")
    axes[0].set_xlabel("Component (sorted by size)")
    axes[0].set_ylabel("Station count")
    axes[0].grid(axis="y", alpha=0.3)

    axes[1].plot(
        comp["component_id"],
        comp["edges"],
        marker="o",
        label="edges",
        color="firebrick",
    )
    axes[1].plot(
        comp["component_id"],
        comp["cycle_rank"],
        marker="s",
        label="cycle rank",
        color="seagreen",
    )
    axes[1].set_title("Edges and Cycle Rank per Component")
    axes[1].set_xlabel("Component (sorted by size)")
    axes[1].set_ylabel("Value")
    axes[1].legend()
    axes[1].grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(RESULTS / "fig_component_breakdown.png", dpi=180, bbox_inches="tight")
    plt.close()
    print("✓ Generated fig_component_breakdown.png")


def plot_largest_component_sweep(component_df) -> None:
    """Track the largest connected component across removal percentages."""
    if component_df.empty or "removal_percent" not in component_df.columns:
        print("⚠ Skipping largest component sweep: component data missing removal %")
        return

    comp = component_df.copy()
    comp = comp.sort_values(["removal_percent", "stations"], ascending=[True, False])
    largest = comp.groupby("removal_percent", as_index=False).first()
    if largest.empty:
        print("⚠ Skipping largest component sweep: no grouped rows")
        return

    fig, axes = plt.subplots(1, 3, figsize=(14, 4.8))

    axes[0].plot(
        largest["removal_percent"], largest["stations"], marker="o", markersize=3
    )
    axes[0].set_title("Largest Component Size")
    axes[0].set_xlabel("Edge removal (%)")
    axes[0].set_ylabel("Stations")
    axes[0].grid(alpha=0.3)

    axes[1].plot(
        largest["removal_percent"],
        largest["lambda2_laplacian"],
        marker="o",
        markersize=3,
        color="firebrick",
    )
    axes[1].set_title("Largest Component lambda2")
    axes[1].set_xlabel("Edge removal (%)")
    axes[1].set_ylabel("lambda2(L)")
    axes[1].grid(alpha=0.3)

    axes[2].plot(
        largest["removal_percent"],
        largest["cycle_rank"],
        marker="o",
        markersize=3,
        color="seagreen",
    )
    axes[2].set_title("Largest Component Cycle Rank")
    axes[2].set_xlabel("Edge removal (%)")
    axes[2].set_ylabel("cycle rank")
    axes[2].grid(alpha=0.3)

    plt.tight_layout()
    plt.savefig(
        RESULTS / "fig_largest_component_sweep.png", dpi=180, bbox_inches="tight"
    )
    plt.close()
    print("✓ Generated fig_largest_component_sweep.png")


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
    component_metrics = pd.read_csv(COMPONENTS)

    print("Generating plots...")
    plot_connectivity(metrics)
    plot_scenario_impact(metrics)
    plot_removal_sweep(metrics)
    plot_fiedler_distribution(clusters)
    plot_component_breakdown(component_metrics)
    plot_largest_component_sweep(component_metrics)

    print("\n✓ All plots generated successfully!")
    print(f"Output directory: {RESULTS.resolve()}")


if __name__ == "__main__":
    main()
