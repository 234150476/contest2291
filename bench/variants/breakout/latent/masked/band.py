"""交叉测试近固定窗口与强边类型。每轮只改变随机种子。"""

import argparse
import random
import sys
from pathlib import Path

BASE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BASE.parents[2]))
from generate import official_validate, validate_internal


PROFILES = ("faint", "veiled", "tiles", "uniform")
ROUNDS = {"degree": 114100, "check": 115100, "repeat": 116100}


def make_case(seed, family, level):
    rng = random.Random(seed)
    initial = rng.randint(1000, 70000)
    n = (448, 492)[level]
    agents = [(rng.randint(8, 63), rng.randint(0, 5000), rng.randint(5, 340),
               rng.randint(5, 260)) for _ in range(n)]
    order = rng.sample(range(n), n)
    windows = [(1, n)] * n
    cost, context = 0, initial
    for i, u in enumerate(order, 1):
        _, length, price, pout = agents[u]
        cost += context * price + length * pout
        context += length
        selector = rng.random()
        if selector < .008 and level:
            windows[u] = i, i
        elif selector < (.13 if level else .04):
            windows[u] = max(1, i - rng.randint(1, 4)), min(n, i + rng.randint(1, 4))
        elif selector < .78:
            size = n // (3 + 3 * level)
            windows[u] = max(1, i - rng.randint(1, size)), min(n, i + rng.randint(1, size))

    budget = cost * (114 if level else 122) // 100
    edges = set()
    while len(edges) < (2 + level) * n // 2:
        i, j = sorted(rng.sample(range(n), 2))
        edges.add((order[i] + 1, order[j] + 1))

    # 强边的方向并非都与窗口一致：局部打乱后，先后关系可能将同组节点隔开。
    group = [0] * n
    for i, u in enumerate(order):
        group[u] = i // 12
    if family == "tiles":
        for _ in range(n // 8):
            i = rng.randrange(n - 24)
            u, v = order[i], order[i + rng.randint(6, 23)]
            group[u], group[v] = group[v], group[u]
    chain = dict(zip(order, order[1:]))

    def affinity(u, v):
        if u == v:
            return 0, 0
        if family == "uniform":
            return rng.uniform(0, 100), rng.random()
        if family == "tiles" and group[u] == group[v]:
            return rng.uniform(68, 100), rng.uniform(.005, .36)
        if family == "faint" and chain.get(u) == v:
            return rng.uniform(72, 100), rng.uniform(.005, .19)
        if rng.random() < (5 + level * 2) / n:
            return rng.uniform(74, 100), rng.uniform(.005, .19)
        if rng.random() < .095:
            return rng.uniform(75, 100), rng.uniform(.68, 1)
        return rng.uniform(3, 51), rng.uniform(.15, .93)

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    risks = []
    for u in range(n):
        g, e = zip(*(affinity(u, v) for v in range(n)))
        lines.append(" ".join(f"{x:.3f}" for x in g))
        risks.append(" ".join(f"{x:.3f}" for x in e))
    lines.extend(risks)
    lines.append(str(len(edges)))
    lines.extend(f"{u} {v}" for u, v in sorted(edges))
    lines.extend(f"{lo} {hi}" for lo, hi in windows)
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=ROUNDS)
    args = parser.parse_args()
    for k, family in enumerate(PROFILES):
        for level in range(2):
            seed = ROUNDS[args.split] + 2 * k + level + 1
            instance, witness = make_case(seed, family, level)
            validate_internal(instance, witness)
            folder = BASE / "lab" / "data" / args.split / family
            folder.mkdir(parents=True, exist_ok=True)
            for ext, text in (("in", instance), ("witness", witness)):
                path = folder / f"{seed}.{ext}"
                if path.exists():
                    if path.read_text(encoding="utf-8") != text:
                        raise RuntimeError(f"种子复现不一致：{path}")
                else:
                    with path.open("x", encoding="utf-8", newline="\n") as stream:
                        stream.write(text)
            official_validate(folder / f"{seed}.in", folder / f"{seed}.witness")
            print(f"{family}/{seed}: witness valid", flush=True)
