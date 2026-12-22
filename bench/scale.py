"""固定规模与种子的大实例；训练和留出使用同一组参数。"""

from __future__ import annotations

import argparse
import random
from dataclasses import dataclass

from generate import OFFSETS, ROOT, SCORER, official_validate, validate_internal


@dataclass(frozen=True)
class Profile:
    sizes: tuple[int, int]
    edges_per_node: float
    gain_max: int
    risk_max: float
    slack_pct: float


PROFILES = {
    "collaboration": Profile((80, 320), 0, 100, .08, 35),
    "risk": Profile((120, 500), .5, 20, 1, 24),
    "cost": Profile((160, 400), .75, 45, .4, .5),
    "tight": Profile((100, 360), 1, 95, .8, 1),
    "dependency": Profile((180, 480), 10, 100, 1, 15),
    "mixed": Profile((200, 500), 2, 100, 1, 4),
}
SEEDS = {
    "scaleTrain": (4101, 4103),
    "scaleHoldout": (5101, 5103),
    "scaleAudit": (6101, 6103),
    "scaleBlind": (7101, 7103),
    "scaleRelay": (8101, 8103),
}


def make_case(family: str, seed: int, size_index: int) -> tuple[str, str]:
    profile = PROFILES[family]
    n = profile.sizes[size_index]
    rng = random.Random(seed * 1009 + OFFSETS[family])
    initial = rng.randint(1, 200_000)
    rows = []
    for _ in range(n):
        if family in ("cost", "mixed"):
            length = rng.randint(0, 50_000)
            pin = rng.randint(1, 10_000)
        elif family in ("collaboration", "risk"):
            length = rng.randint(750, 1250)
            pin = rng.randint(75, 125)
        else:
            length = rng.randint(0, 4000)
            pin = rng.randint(1, 200)
        rows.append((rng.uniform(10, 90), length, pin, rng.randint(1, 2 * min(pin, 5000))))

    order = list(range(n))
    rng.shuffle(order)
    if family in ("cost", "mixed"):
        # 预算以较省钱但非最优的顺序为准，避免随机排列下预算几乎不起作用。
        spread = 1.2 if family == "cost" else 2.5
        order.sort(key=lambda u: (rows[u][1] + 1) / rows[u][2] * 2 ** rng.uniform(-spread, spread))
    cost, context = 0, initial
    intervals = [(1, n)] * n
    for pos, u in enumerate(order, 1):
        _, length, pin, pout = rows[u]
        cost += pin * context + pout * length
        context += length
        if family == "tight":
            radius = 7
        elif family == "mixed":
            radius = rng.choice((n // 15, n // 3, n))
        elif family == "collaboration" or rng.random() < .5:
            continue
        else:
            radius = n
        intervals[u] = (max(1, pos - rng.randint(0, radius)), min(n, pos + rng.randint(0, radius)))
    budget = cost + int(cost * profile.slack_pct / 100)
    if not 1 <= budget <= 10**15:
        raise ValueError(f"budget out of range: {family}/{seed}")

    # 按已知排列定向，采样不重复的先后关系。矩阵不依赖该排列。
    edges = set()
    while len(edges) < int(n * profile.edges_per_node):
        i, j = sorted(rng.sample(range(n), 2))
        edges.add((order[i] + 1, order[j] + 1))
    lines = [f"{n} {initial} {budget}"]
    lines.extend(f"{q:.3f} {length} {pin} {pout}" for q, length, pin, pout in rows)
    for limit in (profile.gain_max, profile.risk_max):
        for i in range(n):
            lines.append(" ".join("0" if i == j else f"{rng.random() * limit:.3f}" for j in range(n)))
    lines.append(str(len(edges)))
    lines.extend(f"{u} {v}" for u, v in sorted(edges))
    lines.extend(f"{lo} {hi}" for lo, hi in intervals)
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n"


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--set", choices=SEEDS, required=True, dest="split")
    split = parser.parse_args().split
    if not SCORER.is_file():
        raise SystemExit(f"missing official scorer: {SCORER}")
    directory = ROOT / "cases" / split
    cases = [(family, seed, index, directory / family / f"{seed}.in")
             for family in PROFILES for index, seed in enumerate(SEEDS[split])]
    for _, _, _, path in cases:
        if path.exists() or path.with_suffix(".witness").exists():
            raise SystemExit(f"refusing to overwrite existing case: {path}")
    for family, seed, index, path in cases:
        instance, witness = make_case(family, seed, index)
        validate_internal(instance, witness)
        path.parent.mkdir(parents=True, exist_ok=True)
        witness_path = path.with_suffix(".witness")
        for target, content in ((path, instance), (witness_path, witness)):
            with target.open("x", encoding="utf-8", newline="\n") as stream:
                stream.write(content)
        official_validate(path, witness_path)
        print(f"{split}/{family}/{seed}: N={PROFILES[family].sizes[index]}, witness valid", flush=True)


if __name__ == "__main__":
    main()
