"""Figures from a results.csv.

    python figures.py runs/trial_04/results/results.csv

Writes a .pdf and a 300 dpi .png for each figure into a figures/ folder beside the
csv.
"""

import csv
import sys
from collections import defaultdict
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Patch
from matplotlib.ticker import PercentFormatter

CONDITIONS = ["A0", "A1", "A2", "A3", "A4"]
CONDITION_LABEL = {
    "A0": "A0\nno feedback",
    "A1": "A1\ncompiler only",
    "A2": "A2\npin traces",
    "A3": "A3\ncamera",
    "A4": "A4\ntraces + camera",
}
MODELS = ["coder-1.5b", "general-1.7b", "coder-7b", "general-8b"]
CLASSES = ["digital static", "digital event", "analog", "time encoded",
           "clocked serial"]

# Okabe-Ito, distinguishable under every common form of colour blindness, each
# paired with a hatch, marker and line style so colour is never the only cue.
COLOURS = ["#0072B2", "#E69F00", "#009E73", "#D55E00"]
HATCHES = ["", "///", "...", "xxx"]
MARKERS = ["o", "s", "^", "D"]
STYLES = ["-", "--", "-.", ":"]

plt.rcParams.update({
    "font.size": 9,
    "axes.titlesize": 10,
    "axes.labelsize": 9,
    "axes.spines.top": False,
    "axes.spines.right": False,
    "figure.dpi": 300,
    "savefig.dpi": 300,
    "savefig.bbox": "tight",
    "legend.frameon": False,
    "hatch.linewidth": 0.6,
})


def load(path: Path) -> list[dict]:
    rows = list(csv.DictReader(open(path)))
    for row in rows:
        row["case"] = int(row["case"])
        row["level"] = int(row["level"])
        row["solved"] = row["status"] == "solved"
        total = int(row["checks_total"])
        # A build failure reaches no checks, which counts as none passed.
        row["fraction"] = int(row["checks_passed"]) / total if total else 0.0
    return rows


def save(figure, out: Path, name: str) -> None:
    figure.savefig(out / f"{name}.pdf")
    figure.savefig(out / f"{name}.png")
    plt.close(figure)


def solved_share(rows, **where) -> tuple[int, int]:
    sub = [r for r in rows if all(r[k] == v for k, v in where.items())]
    return sum(1 for r in sub if r["solved"]), len(sub)


def figure_solve_rate(rows, out: Path) -> None:
    figure, axis = plt.subplots(figsize=(6.4, 3.4))
    width = 0.2

    for index, model in enumerate(MODELS):
        shares, counts = [], []
        for condition in CONDITIONS:
            solved, total = solved_share(rows, model=model, condition=condition)
            shares.append(solved / total if total else 0)
            counts.append(str(solved))
        bars = axis.bar(
            [position + (index - 1.5) * width for position in range(len(CONDITIONS))],
            shares, width, label=model, color=COLOURS[index],
            hatch=HATCHES[index], edgecolor="white",
        )
        for bar, count in zip(bars, counts):
            axis.text(bar.get_x() + bar.get_width() / 2, bar.get_height() + 0.008,
                      count, ha="center", va="bottom", fontsize=7)

    axis.set_xticks(range(len(CONDITIONS)))
    axis.set_xticklabels([CONDITION_LABEL[c] for c in CONDITIONS])
    axis.set_xlabel("Feedback given to the model after each attempt")
    axis.set_ylabel("Circuits solved")
    axis.yaxis.set_major_formatter(PercentFormatter(1.0, decimals=0))
    axis.set_ylim(0, 0.58)
    axis.legend(title="Model", ncol=4, loc="upper left", fontsize=8,
                title_fontsize=8)
    axis.set_title("Circuits solved out of 15, by model and feedback")
    save(figure, out, "solve_rate")


def figure_signal_class(rows, out: Path) -> None:
    grid = defaultdict(lambda: defaultdict(list))
    for row in rows:
        for name in row["signal_classes"].split("|"):
            grid[name][row["condition"]].append(row["solved"])

    names = [name for name in CLASSES if name in grid]
    shares = [[sum(grid[n][c]) / len(grid[n][c]) if grid[n][c] else 0
               for c in CONDITIONS] for n in names]

    figure, axis = plt.subplots(figsize=(6.4, 3.0))
    image = axis.imshow(shares, cmap="cividis", vmin=0, vmax=0.3, aspect="auto")

    for row_index, name in enumerate(names):
        for column, condition in enumerate(CONDITIONS):
            values = grid[name][condition]
            if not values:
                continue
            share = sum(values) / len(values)
            axis.text(column, row_index, f"{sum(values)}/{len(values)}",
                      ha="center", va="center", fontsize=8,
                      color="black" if share > 0.17 else "white")

    axis.set_xticks(range(len(CONDITIONS)))
    axis.set_xticklabels([CONDITION_LABEL[c] for c in CONDITIONS], fontsize=8)
    axis.set_yticks(range(len(names)))
    axis.set_yticklabels(names)
    axis.set_xlabel("Feedback given to the model after each attempt")
    axis.set_ylabel("Signal class of the circuit")
    axis.set_title("Circuits solved, by signal class and feedback")
    bar = figure.colorbar(image, ax=axis, shrink=0.85)
    bar.set_label("Fraction solved")
    save(figure, out, "signal_class")


def figure_partial_credit(rows, out: Path) -> None:
    figure, axis = plt.subplots(figsize=(6.4, 3.2))
    highest = 0.0

    for index, model in enumerate(MODELS):
        shares = []
        for condition in CONDITIONS:
            sub = [r for r in rows
                   if r["model"] == model and r["condition"] == condition]
            shares.append(sum(r["fraction"] for r in sub) / len(sub) if sub else 0)
        axis.plot(range(len(CONDITIONS)), shares, marker=MARKERS[index],
                  linestyle=STYLES[index], color=COLOURS[index], markersize=5,
                  linewidth=1.6, label=model)
        highest = max(highest, max(shares))

    axis.set_xticks(range(len(CONDITIONS)))
    axis.set_xticklabels([CONDITION_LABEL[c] for c in CONDITIONS])
    axis.set_xlabel("Feedback given to the model after each attempt")
    axis.set_ylabel("Mean share of checks passed")
    axis.yaxis.set_major_formatter(PercentFormatter(1.0, decimals=0))
    # Headroom for the legend above the tallest line.
    axis.set_ylim(0, highest * 1.45)
    axis.legend(title="Model", ncol=2, loc="upper left", fontsize=8,
                title_fontsize=8)
    axis.set_title("Share of individual checks passed, by model and feedback")
    save(figure, out, "partial_credit")


def figure_failures(rows, out: Path) -> None:
    counts = defaultdict(lambda: defaultdict(int))
    for row in rows:
        if not row["solved"]:
            counts[row["category"]][row["condition"]] += 1

    order = sorted(counts, key=lambda key: -sum(counts[key].values()))
    shades = plt.cm.cividis([0.05, 0.3, 0.5, 0.7, 0.88, 1.0])
    hatches = ["", "///", "...", "xxx", "\\\\\\", "+++"]

    figure, axis = plt.subplots(figsize=(7.4, 3.2))
    bottom = [0] * len(CONDITIONS)
    handles = []
    for index, category in enumerate(order):
        values = [counts[category][c] for c in CONDITIONS]
        axis.bar(range(len(CONDITIONS)), values, 0.55, bottom=bottom,
                 color=shades[index % len(shades)],
                 hatch=hatches[index % len(hatches)], edgecolor="white")
        handles.append(Patch(facecolor=shades[index % len(shades)],
                             hatch=hatches[index % len(hatches)],
                             edgecolor="white",
                             label=category.replace("_", " ")))
        bottom = [base + value for base, value in zip(bottom, values)]

    axis.set_xticks(range(len(CONDITIONS)))
    axis.set_xticklabels([CONDITION_LABEL[c] for c in CONDITIONS])
    axis.set_xlabel("Feedback given to the model after each attempt")
    axis.set_ylabel("Unsolved runs")
    # Outside the axes: the bars fill the plot, so an inset legend sits on top of them.
    axis.legend(handles=handles, title="Reason", fontsize=8, title_fontsize=8,
                loc="upper left", bbox_to_anchor=(1.02, 1.0))
    axis.set_title("Reason each unsolved run failed")
    save(figure, out, "failures")


def main() -> int:
    source = Path(sys.argv[1] if len(sys.argv) > 1 else "results.csv")
    if not source.exists():
        print(f"no results at {source}")
        return 1

    rows = load(source)
    out = source.parent / "figures"
    out.mkdir(exist_ok=True)

    figure_solve_rate(rows, out)
    figure_signal_class(rows, out)
    figure_partial_credit(rows, out)
    figure_failures(rows, out)

    for condition in CONDITIONS:
        solved, total = solved_share(rows, condition=condition)
        sub = [r for r in rows if r["condition"] == condition]
        partial = sum(r["fraction"] for r in sub) / len(sub)
        print(f"{condition}  {solved:2d}/{total}  {solved / total:5.1%}  "
              f"checks {partial:.3f}")
    print(f"\nwritten to {out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
