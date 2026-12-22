"""小规模压测：用链前缀向量求含跨链依赖、位置窗口时的精确最低成本。"""

import random
import sys
from functools import cache
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[2]))
from bench.generate import official_validate, validate_internal


def minimize(rows, edges, windows, chains, initial):
    n = len(rows)
    before = [set() for _ in rows]
    for u, v in edges:
        before[v].add(u)
    location = {u: (i, k) for i, group in enumerate(chains) for k, u in enumerate(group)}
    chosen = {}

    @cache
    def solve(state):
        step = sum(state) + 1
        if step > n:
            return 0
        ctx = initial + sum(rows[u][1] for i, c in enumerate(chains) for u in c[:state[i]])
        lowest = 10**18
        for i, chain in enumerate(chains):
            if len(chain) == state[i]:
                continue
            u = chain[state[i]]
            lo, hi = windows[u]
            if not lo <= step <= hi:
                continue
            if any(state[location[v][0]] <= location[v][1] for v in before[u]):
                continue
            _, length, pin, pout = rows[u]
            tail = state[:i] + (state[i]+1,) + state[i+1:]
            cost = pin * ctx + pout * length + solve(tail)
            if cost < lowest:
                lowest = cost
                chosen[state] = (u, tail)
        return lowest

    state = (0,) * len(chains)
    cost = solve(state)
    order = []
    while len(order) < n:
        u, state = chosen[state]
        order.append(u)
    return cost, order


def make(seed, n, width, slack, constrained):
    rng = random.Random(seed)
    initial = rng.randint(1, 10000)
    rows = [(rng.randint(2, 80), rng.randint(1, 50000), rng.randint(1, 9500),
             rng.randint(1, 700)) for _ in range(n)]
    ids = rng.sample(range(n), n)
    chains = [ids[i::width] for i in range(width)]
    edges = {(u, v) for c in chains for u, v in zip(c, c[1:])}
    windows = [(1, n)] * n
    if constrained:
        for _ in range(n // 3):
            i, j = sorted(rng.sample(range(n), 2))
            edges.add((ids[i], ids[j]))
        for i, u in enumerate(ids, 1):
            if rng.random() < .65:
                windows[u] = (rng.randint(1, i), rng.randint(i, n))
    minimum, order = minimize(rows, edges, windows, chains, initial)
    budget = minimum + minimum * slack // 10000
    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in rows)
    for maximum in (100, 1):
        for i in range(n):
            values = ["0" if i == j else f"{rng.random()*maximum:.3f}" for j in range(n)]
            lines.append(" ".join(values))
    lines.append(str(len(edges)))
    lines.extend(f"{u+1} {v+1}" for u, v in sorted(edges))
    lines.extend(f"{l} {r}" for l, r in windows)
    return "\n".join(lines)+"\n", " ".join(str(u+1) for u in order)+"\n"


def publish(folder, seed, instance, witness):
    folder.mkdir(parents=True, exist_ok=True)
    validate_internal(instance, witness)
    for ext, contents in (("in", instance), ("witness", witness)):
        path = folder / f"{seed}.{ext}"
        if not path.exists():
            with path.open("x", encoding="utf-8", newline="\n") as f:
                f.write(contents)
        elif path.read_bytes() != contents.encode("utf-8"):
            raise ValueError(f"固定种子的内容已变：{path}")
    official_validate(folder / f"{seed}.in", folder / f"{seed}.witness")


if __name__ == "__main__":
    for index, label in enumerate(("minimum", "crossed", "close", "loose")):
        for k, n in enumerate((12, 15, 17, 19, 21, 22)):
            seed = 24101 + index * 6 + k
            slack = (0, 0, 8, 1500)[index]
            publish(HERE / "cases" / label, seed, *make(seed, n, 4 + k % 3, slack, index in (1, 2)))
        print(f"{label}: 6 witnesses accepted", flush=True)
