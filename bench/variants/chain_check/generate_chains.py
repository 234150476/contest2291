"""结构化训练题：多段有向协作链，以及带组间接力的交错协作群。"""

import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[1]))
from generate import SCORER, official_validate, validate_internal


CASES = (("chains", 7301, 120), ("chains", 7303, 420),
         ("groups", 7401, 120), ("groups", 7403, 420))


def make_case(family, seed, n):
    rng = random.Random(seed)
    initial = rng.randint(10_000, 100_000)
    agents = [(rng.randint(15, 85), rng.randint(250, 5000), rng.randint(10, 500),
               rng.randint(5, 250)) for _ in range(n)]
    order = list(range(n))
    rng.shuffle(order)
    order.sort(key=lambda u: (agents[u][1] / agents[u][2]) * 2 ** rng.uniform(-2, 2))

    # 先确定可行顺序，再在相邻的宽分区中打乱节点，避免直接泄露协作顺序。
    latent = []
    for start in range(0, n, 30):
        chunk = order[start:start + 30]
        rng.shuffle(chunk)
        latent.extend(chunk)
    rank = {u: i for i, u in enumerate(latent)}
    size = 10 if family == "chains" else 6
    group_count = n // size

    def affinity(u, v):
        i, j = rank[u], rank[v]
        if family == "chains":
            if j == i + 1:
                return 97 if j % size else 82
            if i // size == j // size and j > i:
                return 65
            if j == i - 1:
                return 53
        else:
            # 每个分区交错分布五个群的成员，群内接力优先，邻群单向衔接。
            g, part = divmod(i, 30)
            h, other = divmod(j, 30)
            a, b = 5 * g + part % 5, 5 * h + other % 5
            if a == b:
                return 93 if other > part else 74
            if b == (a + 1) % group_count:
                return 83
            if b == (a + 2) % group_count:
                return 62
        return rng.randint(6, 40)

    gains, risks = [], []
    for u in range(n):
        gain_row, risk_row = [], []
        for v in range(n):
            if u == v:
                gain_row.append("0")
                risk_row.append("0")
                continue
            strength = affinity(u, v)
            # 少量高收益、高风险的捷径，让单看收益的策略有机会选错。
            if strength <= 40 and rng.randrange(70) == 0:
                gain, risk = rng.uniform(90, 100), rng.uniform(.72, 1)
            else:
                gain = max(0, min(100, strength + rng.uniform(-6, 6)))
                risk = max(0, min(1, .95 - .009 * strength + rng.uniform(-.09, .09)))
            gain_row.append(f"{gain:.3f}")
            risk_row.append(f"{risk:.3f}")
        gains.append(" ".join(gain_row))
        risks.append(" ".join(risk_row))

    edges = set()
    while len(edges) < (n if family == "chains" else 2 * n):
        i, j = sorted(rng.sample(range(n), 2))
        edges.add((order[i] + 1, order[j] + 1))
    windows = [(1, n)] * n
    cost, length = 0, initial
    for pos, u in enumerate(order, 1):
        _, out, pin, pout = agents[u]
        cost += pin * length + pout * out
        length += out
        if rng.random() < .65:
            left = max(1, pos - rng.randint(n // 5, n // 2))
            right = min(n, pos + rng.randint(n // 5, n // 2))
            windows[u] = (left, right)
    budget = cost * 106 // 100
    if not 1 <= budget <= 10**15:
        raise ValueError(f"预算越界：{budget}")
    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    lines.extend(gains)
    lines.extend(risks)
    lines.append(str(len(edges)))
    lines.extend(f"{u} {v}" for u, v in sorted(edges))
    lines.extend(f"{left} {right}" for left, right in windows)
    witness = " ".join(str(u + 1) for u in order) + "\n"
    return "\n".join(lines) + "\n", witness


if __name__ == "__main__":
    if not SCORER.is_file():
        raise SystemExit(f"找不到官方评分器：{SCORER}")
    directory = ROOT / "cases"
    directory.mkdir()
    for family, seed, n in CASES:
        instance, witness = make_case(family, seed, n)
        validate_internal(instance, witness)
        base = directory / family / str(seed)
        base.parent.mkdir(exist_ok=True)
        for ext, content in ((".in", instance), (".witness", witness)):
            with base.with_suffix(ext).open("x", encoding="utf-8", newline="\n") as stream:
                stream.write(content)
        official_validate(base.with_suffix(".in"), base.with_suffix(".witness"))
        print(f"{family}/{seed}: N={n}, witness valid", flush=True)
