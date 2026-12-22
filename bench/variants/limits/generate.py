"""构造预算恰为最小成本的固定开发题，并由官方程序验证 witness。"""

import random
import sys
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]))
from bench.generate import official_validate, validate_internal


def cheapest(rows, chains, initial):
    """若干保序链交错。前缀长度向量唯一确定上下文，故每个状态保留最低费用即可。"""
    start = (0,) * len(chains)
    current = {start: (0, initial)}
    last = {}
    for _ in rows:
        following = {}
        for state, (cost, ctx) in current.items():
            for k, chain in enumerate(chains):
                if state[k] == len(chain):
                    continue
                u = chain[state[k]]
                _, length, pin, pout = rows[u]
                new = cost + ctx * pin + length * pout
                key = state[:k] + (state[k] + 1,) + state[k+1:]
                if key not in following or following[key][0] > new:
                    following[key] = new, ctx + length
                    last[key] = k
        current = following
    end = tuple(map(len, chains))
    total = current[end][0]
    order = []
    while end != start:
        k = last[end]
        order.append(chains[k][end[k]-1])
        end = end[:k] + (end[k] - 1,) + end[k+1:]
    return total, order[::-1]


def make_case(seed, n, count):
    rng = random.Random(seed)
    initial = rng.randint(800, 25000)
    rows = [(rng.randint(1, 95), rng.randint(1, 49000), rng.randint(1, 9800),
             rng.randint(1, 4900)) for _ in range(n)]
    ids = rng.sample(range(n), n)
    edges = []
    if count:
        chains = [ids[i::count] for i in range(count)]
        edges = [(u, v) for c in chains for u, v in zip(c, c[1:])]
        budget, order = cheapest(rows, chains, initial)
    else:
        order = sorted(ids, key=lambda u: Fraction(rows[u][1], rows[u][2]))
        budget, ctx = 0, initial
        for u in order:
            _, length, pin, pout = rows[u]
            budget += ctx * pin + length * pout
            ctx += length
    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in rows)
    for scale in (100, 1):
        for i in range(n):
            lines.append(" ".join("0" if i == j else f"{rng.random()*scale:.3f}" for j in range(n)))
    lines.append(str(len(edges)))
    lines.extend(f"{u+1} {v+1}" for u, v in edges)
    lines.extend([f"1 {n}"] * n)
    return "\n".join(lines) + "\n", " ".join(str(u+1) for u in order) + "\n"


if __name__ == "__main__":
    for index, (n, count) in enumerate(((24, 0), (105, 0), (480, 0), (50, 2),
                                        (250, 2), (90, 3), (120, 3), (48, 4)), 1):
        seed = 23100 + index
        folder = ROOT / "cases" / ("weave" if count else "ratio")
        folder.mkdir(exist_ok=True, parents=True)
        case = folder / f"{seed}.in"
        witness = folder / f"{seed}.witness"
        instance, order = make_case(seed, n, count)
        validate_internal(instance, order)
        for file, data in ((case, instance), (witness, order)):
            if file.exists():
                if file.read_bytes() != data.encode("utf-8"):
                    raise ValueError(f"unexpected content: {file}")
            else:
                with file.open("x", encoding="utf-8", newline="\n") as stream:
                    stream.write(data)
        official_validate(case, witness)
        print(f"{seed} n={n} chains={count} B={instance.split()[2]} valid", flush=True)
