"""Reading the results back and computing the tables.

Everything here is derived after the fact from what the runs wrote, so the analysis
can be corrected and re-run without touching hardware.

The headline is solve rate by signal class against feedback modality: which kind of
observation fixes which kind of bug.
"""

import csv
from collections import defaultdict
from pathlib import Path

import config
from common import read_json
from embedbench import load_case

SIGNAL_CLASS = {
    "led": "digital static",
    "led-bar-graph": "digital static",
    "pushbutton": "digital event",
    "rgb-led": "analog",
    "slide-potentiometer": "analog",
    "servo": "time encoded",
    "7segment": "clocked serial",
    "74hc595": "clocked serial",
}


def signal_classes(case) -> set[str]:
    return {SIGNAL_CLASS[part.kind] for part in case.components if part.kind in SIGNAL_CLASS}


def load_results() -> list[dict]:
    """One row per model, case and condition."""
    rows = []
    if not config.RESULTS.exists():
        return rows
    for model_dir in sorted(config.RESULTS.iterdir()):
        if not model_dir.is_dir():
            continue
        for case_dir in sorted(model_dir.glob("case_*")):
            summary = read_json(case_dir / "summary.json", {}) or {}
            case_id = int(case_dir.name.split("_")[1])
            for condition, body in summary.items():
                rows.append({
                    "model": model_dir.name,
                    "case": case_id,
                    "condition": condition,
                    **body,
                })
    return rows


def by_condition(rows: list[dict]) -> dict[str, dict]:
    stats: dict[str, dict] = {}
    for row in rows:
        entry = stats.setdefault(row["condition"], {
            "runs": 0, "solved": 0, "seconds": 0.0, "attempts": [],
            "tokens": 0, "categories": defaultdict(int),
        })
        entry["runs"] += 1
        entry["seconds"] += float(row.get("seconds", 0))
        entry["tokens"] += int(row.get("prompt_tokens", 0)) + int(row.get("reply_tokens", 0))
        entry["categories"][row.get("category") or "unknown"] += 1
        if row.get("status") == "solved":
            entry["solved"] += 1
            entry["attempts"].append(attempts_used(row))
    return stats


def attempts_used(row: dict) -> int:
    """How many attempts a condition actually took.

    A0 and A1 record no behavioural attempts, so their build attempts are the
    number that matters.
    """
    behavioural = int(row.get("behaviour_attempts", 0))
    return behavioural or max(1, int(row.get("build_attempts", 1)))


def table(title: str, headers: list[str], body: list[list[str]]) -> str:
    widths = [len(h) for h in headers]
    for line in body:
        for index, cell in enumerate(line):
            widths[index] = max(widths[index], len(cell))
    out = [f"\n{title}"]
    out.append("  " + "  ".join(h.ljust(widths[i]) for i, h in enumerate(headers)))
    out.append("  " + "  ".join("-" * w for w in widths))
    for line in body:
        out.append("  " + "  ".join(c.ljust(widths[i]) for i, c in enumerate(line)))
    return "\n".join(out)


def report(rows: list[dict] = None) -> str:
    rows = load_results() if rows is None else rows
    if not rows:
        return f"no results under {config.RESULTS}"

    models = sorted({row["model"] for row in rows})
    cases = sorted({row["case"] for row in rows})
    out = [f"{len(rows)} runs across {len(cases)} cases and {len(models)} model(s)"]

    stats = by_condition(rows)
    out.append(table(
        "Solve rate by condition",
        ["cond", "feedback", "runs", "solved", "rate", "attempts", "mean time"],
        [[
            condition,
            config.CONDITION_LABEL[condition],
            str(stats[condition]["runs"]) if condition in stats else "0",
            str(stats[condition]["solved"]) if condition in stats else "0",
            f"{stats[condition]['solved'] / stats[condition]['runs']:.0%}"
            if condition in stats and stats[condition]["runs"] else "-",
            f"{sum(stats[condition]['attempts']) / len(stats[condition]['attempts']):.1f}"
            if condition in stats and stats[condition]["attempts"] else "-",
            f"{stats[condition]['seconds'] / stats[condition]['runs']:.0f}s"
            if condition in stats and stats[condition]["runs"] else "-",
        ] for condition in config.CONDITIONS],
    ))

    # The poster's main figure.
    grid: dict[tuple[str, str], list[bool]] = defaultdict(list)
    levels: dict[tuple[int, str], list[bool]] = defaultdict(list)
    for row in rows:
        case = load_case(row["case"])
        solved = row.get("status") == "solved"
        for name in signal_classes(case):
            grid[(name, row["condition"])].append(solved)
        levels[(case.level(), row["condition"])].append(solved)

    out.append(table(
        "Solve rate by signal class and feedback modality",
        ["signal class", *config.CONDITIONS],
        [[
            name,
            *[f"{sum(grid[(name, c)])}/{len(grid[(name, c)])}"
              if (name, c) in grid else "-" for c in config.CONDITIONS],
        ] for name in sorted({key[0] for key in grid})],
    ))

    out.append(table(
        "Solve rate by complexity level",
        ["level", *config.CONDITIONS],
        [[
            str(level),
            *[f"{sum(levels[(level, c)])}/{len(levels[(level, c)])}"
              if (level, c) in levels else "-" for c in config.CONDITIONS],
        ] for level in sorted({key[0] for key in levels})],
    ))

    if len(models) > 1:
        out.append(table(
            "Solve rate by model",
            ["model", *config.CONDITIONS],
            [[
                model,
                *[_rate(rows, model, condition) for condition in config.CONDITIONS],
            ] for model in models],
        ))

    solved_by = {
        condition: {row["case"] for row in rows
                    if row["condition"] == condition and row.get("status") == "solved"}
        for condition in config.CONDITIONS
    }
    traces, cameras = solved_by.get("A2", set()), solved_by.get("A3", set())
    out.append(
        f"\nModality overlap: both {sorted(traces & cameras)}, "
        f"traces only {sorted(traces - cameras)}, camera only {sorted(cameras - traces)}"
    )

    categories: dict[str, dict[str, int]] = defaultdict(lambda: defaultdict(int))
    for row in rows:
        categories[row.get("category") or "unknown"][row["condition"]] += 1
    out.append(table(
        "Failure categories",
        ["category", *config.CONDITIONS],
        [[name, *[str(counts.get(c, 0)) for c in config.CONDITIONS]]
         for name, counts in sorted(categories.items())],
    ))

    return "\n".join(out)


def _rate(rows: list[dict], model: str, condition: str) -> str:
    matching = [r for r in rows if r["model"] == model and r["condition"] == condition]
    if not matching:
        return "-"
    solved = sum(1 for r in matching if r.get("status") == "solved")
    return f"{solved}/{len(matching)}"


def write_csv(path: Path = None) -> Path:
    path = path or config.RESULTS / "results.csv"
    rows = load_results()
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.writer(handle)
        writer.writerow([
            "model", "case", "signal_classes", "level", "condition", "status",
            "build_attempts", "behaviour_attempts", "checks_passed", "checks_total",
            "category", "prompt_tokens", "reply_tokens", "seconds",
        ])
        for row in rows:
            case = load_case(row["case"])
            writer.writerow([
                row["model"], row["case"], "|".join(sorted(signal_classes(case))),
                case.level(), row["condition"], row.get("status", ""),
                row.get("build_attempts", 0), row.get("behaviour_attempts", 0),
                row.get("checks_passed", 0), row.get("checks_total", 0),
                row.get("category", ""), row.get("prompt_tokens", 0),
                row.get("reply_tokens", 0), row.get("seconds", 0),
            ])
    return path


if __name__ == "__main__":
    print(report())
    print(f"\ncsv written to {write_csv()}")
