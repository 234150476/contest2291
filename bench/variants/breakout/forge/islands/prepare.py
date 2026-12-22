"""用成对的窗口实验区分局部强边、远距离干扰和固定点造成的影响。"""
import argparse
from pathlib import Path
import random
import sys

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[3]))
from generate import official_validate, validate_internal

FAMILIES = ("scattered", "local", "weave", "partial", "grades", "scarce")
ROUNDS = {"pilot": 201100, "repeat": 202100,
          "haven": 313100,
          "moor": 333100,
          "quay": 353100,
          "pierway": 373100,
          "channelway": 393100,
          "casement": 413100,
          "skylight": 433100,
          "obelisk": 453100,
          "needle": 473100,
          "viaduct": 493100,
          "crossing": 513100,
          "dock9": 533100}


def make(seed, family, level, locked):
    rng = random.Random(seed)
    n, initial = (456, 500)[level], rng.randint(5000, 130000)
    agents = [(rng.randint(6, 70), rng.randint(120, 5500), rng.randint(1, 360),
               rng.randint(5, 430)) for _ in range(n)]
    order = rng.sample(range(n), n)
    cost, context = 0, initial
    windows = [(0, 0)] * n
    narrow = set(rng.sample(order, n // (15 if not level else 7)))
    pins = rng.sample([u for u in order if u not in narrow], 3)
    for i, u in enumerate(order, 1):
        _, length, pin, pout = agents[u]
        cost += context * pin + length * pout
        context += length
        radius = 4 if u in narrow else rng.choice((n // 6, n // 4, n // 2))
        lo = max(1, i - rng.randint(1, radius))
        hi = min(n, i + rng.randint(1, radius))
        windows[u] = (i, i) if locked and u in pins else (lo, hi)
    budget = cost * (113 if level else 121) // 100
    deps = set()
    while len(deps) < n * (3 if level else 1):
        i, j = sorted(rng.sample(range(n), 2))
        deps.add((order[i], order[j]))
    # 对先后关系作传递闭包，计入反向依赖和不能紧邻的长链。
    after = [0] * n
    blocked = [0] * n
    follows = [[] for _ in order]
    for i, j in deps:
        follows[i].append(j)
    for u in reversed(order):
        for v in follows[u]:
            after[u] |= 1 << v | after[v]
            blocked[u] |= after[v]

    def possible(i, j):
        a, b = windows[i]
        c, d = windows[j]
        return a < d and b + 1 >= c and not ((blocked[i] >> j | after[j] >> i) & 1)

    # 每对只改变固定点；边、预算和先后关系按同一随机流生成。
    strong = [set() for _ in order]
    band = [k // 16 for k in range(n)]
    for _ in range(n // 4):
        i = rng.randrange(n - 30)
        j = i + rng.randint(4, 29)
        band[i], band[j] = band[j], band[i]
    for i, u in enumerate(order):
        degree = (7, 14)[level]
        local = order[max(0, i-41): i+42]
        row = strong[u]
        if family == "grades":
            row.update(v for j, v in enumerate(order) if band[i] == band[j])
        elif family == "scattered":
            row.update(rng.sample(order, degree + 8))
        elif family == "weave":
            for _ in range(degree):
                row.add(rng.choice(order[i//30*30: i//30*30+30]))
        elif family == "scarce":
            row.update(rng.sample(local, 3 + level))
        else:
            row.update(rng.sample(local, degree - 2))
        if family == "partial" and i + 1 < n and rng.random() < .72:
            row.add(order[i+1])
        row.update(rng.sample(order, 2 if family == "scarce" else 4))
        row.discard(u)

    def arc(u, v):
        if u == v:
            return 0., 0.
        if v in strong[u]:
            return rng.uniform(76, 100), rng.uniform(0, .22)
        if family in ("weave", "partial") and rng.random() < .12:
            return rng.uniform(66, 100), rng.uniform(.73, 1)
        return rng.uniform(0, 39), rng.uniform(.19, .96)

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    risk = []
    for u in range(n):
        g, r = zip(*(arc(u, v) for v in range(n)))
        lines.append(" ".join(f"{x:.3f}" for x in g))
        risk.append(" ".join(f"{x:.3f}" for x in r))
    lines.extend(risk)
    lines.append(str(len(deps)))
    lines.extend(f"{i+1} {j+1}" for i, j in sorted(deps))
    lines.extend(f"{a} {b}" for a, b in windows)
    raw = sum(map(len, strong))
    feasible = sum(possible(u, v) for u in order for v in strong[u])
    degrees = f"raw={raw/n:.2f} feasible={feasible/n:.2f} fixed={3*locked}"
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n", degrees


def save(split, family, seed, data, witness, details):
    validate_internal(data, witness)
    folder = ROOT / split / family
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / f"{seed}.in"
    for file, value in ((path, data), (path.with_suffix(".witness"), witness)):
        if file.exists():
            if file.read_text(encoding="utf-8") != value:
                raise ValueError(f"种子复现不一致：{file}")
        else:
            with file.open("x", encoding="utf-8", newline="\n") as f:
                f.write(value)
    official_validate(path, path.with_suffix(".witness"))
    print(f"{family}/{seed}: {details} valid", flush=True)


def prepare(split):
    for k, family in enumerate(FAMILIES):
        for level in range(2):
            seed = ROUNDS[split] + 4*k + 2*level + 1
            for locked in range(2):
                save(split, family, seed + locked, *make(seed, family, level, locked))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=ROUNDS)
    prepare(parser.parse_args().split)
