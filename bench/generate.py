"""Generate deterministic local instances and validate their planted witnesses."""

from __future__ import annotations

import argparse
import random
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parent
SCORER = ROOT.parent / "local_scorer" / "local_scorer.exe"
FAMILIES = ("collaboration", "risk", "cost", "tight", "dependency", "mixed")
OFFSETS = {name: (index + 1) * 10_000_019 for index, name in enumerate(FAMILIES)}
SEEDS = {"smoke": (101,), "train": (1001, 1003, 1007), "holdout": (2001, 2003)}


def parameters(family: str, set_name: str) -> tuple[int, int, float, float, float, float]:
    small = set_name == "smoke"
    ranges = {
        "collaboration": (8, 11) if small else (13, 18),
        "risk": (9, 12) if small else (14, 19),
        "cost": (9, 12) if small else (14, 20),
        "tight": (8, 11) if small else (12, 17),
        "dependency": (10, 14) if small else (16, 22),
        "mixed": (10, 14) if small else (15, 21),
    }
    density = {"collaboration": .14, "risk": .16, "cost": .10,
               "tight": .18, "dependency": .38, "mixed": .24}[family]
    gain_scale = {"collaboration": 70, "risk": 18, "cost": 35,
                  "tight": 32, "dependency": 42, "mixed": 55}[family]
    risk_scale = {"collaboration": 5, "risk": 65, "cost": 12,
                  "tight": 18, "dependency": 30, "mixed": 45}[family]
    margin = {"collaboration": .22, "risk": .20, "cost": .035,
              "tight": .018, "dependency": .16, "mixed": .10}[family]
    return (*ranges[family], density, gain_scale, risk_scale, margin)


def make_case(family: str, seed: int, set_name: str) -> tuple[str, str]:
    rng = random.Random(seed * 1009 + OFFSETS[family])
    lo, hi, density, gain_scale, risk_scale, margin = parameters(family, set_name)
    n = rng.randint(lo, hi)
    order = list(range(1, n + 1))
    rng.shuffle(order)
    position = {agent: pos + 1 for pos, agent in enumerate(order)}
    initial = rng.randint(5, 45)
    rows: list[tuple[float, int, int, int]] = []
    for _ in range(n):
        q = rng.randint(20, 80) + rng.random()
        length = rng.randint(2, 28)
        if family == "cost":
            pin, pout = rng.randint(4, 12), rng.randint(0, 5)
        elif family == "mixed":
            pin, pout = rng.randint(1, 9), rng.randint(0, 5)
        else:
            pin, pout = rng.randint(1, 5), rng.randint(0, 3)
        rows.append((q, length, pin, pout))

    gain = [[0.0] * n for _ in range(n)]
    risk = [[0.0] * n for _ in range(n)]
    for i in range(n):
        for j in range(n):
            if i == j:
                continue
            gain[i][j] = rng.random() * gain_scale
            risk[i][j] = rng.random() * risk_scale
    if family in ("collaboration", "mixed"):
        for left, right in zip(order, order[1:]):
            gain[left - 1][right - 1] += gain_scale * (1.5 + rng.random())
            risk[left - 1][right - 1] *= .35
    if family == "risk":
        for left, right in zip(order, order[1:]):
            risk[left - 1][right - 1] += risk_scale * (1.0 + rng.random())

    edges: list[tuple[int, int]] = []
    for i, left in enumerate(order):
        for right in order[i + 1:]:
            if rng.random() < density:
                edges.append((left, right))
    intervals: list[tuple[int, int]] = []
    for agent in range(1, n + 1):
        pos = position[agent]
        if family == "tight":
            radius = 1 if rng.random() < .86 else 2
        elif family == "mixed":
            radius = rng.randint(1, max(2, n // 3))
        else:
            radius = rng.randint(max(1, n // 4), max(2, n // 2))
        intervals.append((max(1, pos - radius), min(n, pos + radius)))

    context = initial
    witness_cost = 0
    for agent in order:
        _, length, pin, pout = rows[agent - 1]
        witness_cost += pin * context + pout * length
        context += length
    extra = max(20, int(witness_cost * margin))
    budget = witness_cost + extra
    if budget <= witness_cost or budget >= 2**62:
        raise ValueError(f"bad budget for {family}/{seed}")
    lines = [f"{n} {initial} {budget}"]
    lines += [f"{q:.3f} {length} {pin} {pout}" for q, length, pin, pout in rows]
    lines += [" ".join(f"{value:.3f}" for value in row) for row in gain]
    lines += [" ".join(f"{value:.3f}" for value in row) for row in risk]
    lines.append(str(len(edges)))
    lines += [f"{left} {right}" for left, right in edges]
    lines += [f"{left} {right}" for left, right in intervals]
    witness = " ".join(map(str, order)) + "\n"
    return "\n".join(lines) + "\n", witness


def validate_internal(instance: str, witness: str) -> None:
    tokens = instance.split()
    at = 0
    n, initial, budget = map(int, tokens[:3])
    at = 3
    rows = []
    for _ in range(n):
        q, length, pin, pout = tokens[at:at + 4]
        rows.append((int(length), int(pin), int(pout)))
        at += 4
    at += n * n * 2
    edge_count = int(tokens[at]); at += 1
    edges = [(int(tokens[at + i * 2]), int(tokens[at + i * 2 + 1]))
             for i in range(edge_count)]
    at += edge_count * 2
    intervals = [(int(tokens[at + i * 2]), int(tokens[at + i * 2 + 1]))
                 for i in range(n)]
    order = [int(value) for value in witness.split()]
    if len(order) != n or sorted(order) != list(range(1, n + 1)):
        raise ValueError("witness is not a permutation")
    pos = {agent: index + 1 for index, agent in enumerate(order)}
    for agent, (left, right) in enumerate(intervals, 1):
        if not left <= pos[agent] <= right:
            raise ValueError("witness violates interval")
    if any(pos[left] >= pos[right] for left, right in edges):
        raise ValueError("witness violates dependency")
    context, cost = initial, 0
    for agent in order:
        length, pin, pout = rows[agent - 1]
        cost += pin * context + pout * length
        context += length
    if cost > budget:
        raise ValueError("witness exceeds budget")


def official_validate(instance_path: Path, witness_path: Path) -> None:
    try:
        result = subprocess.run([str(SCORER), str(instance_path), str(witness_path)],
                                capture_output=True, text=True, timeout=8, check=False)
    except (OSError, subprocess.TimeoutExpired) as exc:
        raise RuntimeError(f"official scorer failed: {exc}") from exc
    if result.returncode != 0 or "valid: yes" not in result.stdout:
        raise RuntimeError(f"official scorer rejected {instance_path}: {result.stdout.strip()}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate fixed Codeforces 2291 local cases")
    parser.add_argument("--set", dest="set_name", choices=sorted(SEEDS), required=True)
    args = parser.parse_args()
    if not SCORER.is_file():
        raise SystemExit(f"missing official scorer: {SCORER}")
    targets: list[tuple[Path, str, str]] = []
    for family in FAMILIES:
        for seed in SEEDS[args.set_name]:
            instance, witness = make_case(family, seed, args.set_name)
            validate_internal(instance, witness)
            directory = ROOT / "cases" / args.set_name / family
            targets.append((directory / f"{seed}.in", instance, witness))
    for instance_path, _, _ in targets:
        witness_path = instance_path.with_suffix(".witness")
        if instance_path.exists() or witness_path.exists():
            raise SystemExit(f"refusing to overwrite existing case: {instance_path}")
    for instance_path, instance, witness in targets:
        instance_path.parent.mkdir(parents=True, exist_ok=True)
        instance_path.write_text(instance, encoding="utf-8", newline="\n")
        instance_path.with_suffix(".witness").write_text(witness, encoding="utf-8", newline="\n")
    for instance_path, _, _ in targets:
        official_validate(instance_path, instance_path.with_suffix(".witness"))
    print(f"generated and validated {len(targets)} cases in cases/{args.set_name}")


if __name__ == "__main__":
    main()
