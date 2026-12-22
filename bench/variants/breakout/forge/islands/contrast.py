"""在同规模大图上改变强边的可见度、密度与代价。"""
import argparse
import random

from prepare import save

FAMILIES = ("clash", "direct", "prize", "hidden", "decoy", "constant")
PREFIXES = {"coastline": 203100, "shoreline": 204100,
            "dunes": 314100,
            "shingle": 334100,
            "gravel": 354100,
            "flint": 374100,
            "cobalt": 394100,
            "amber": 414100,
            "indigo": 434100,
            "ultramarine": 454100,
            "ocean": 474100,
            "seaglass": 494100,
            "quartz": 514100,
            "opal": 534100}


def make(seed, family, level):
    rng = random.Random(seed)
    n, initial = (476, 500, 488, 500)[level], rng.randint(5000, 95000)
    degree, fraction, size, density = (
        (11, .035, .34, .9), (17, .11, .27, 1.7),
        (24, .09, .19, 3), (11, 0, .78, 1.4)
    )[level]
    agents = []
    for _ in range(n):
        length, pin = rng.randint(20, 3200), rng.randint(20, 460)
        if family == "clash":
            length = int(10**rng.uniform(1, 4.4))
            pin = int(10**rng.uniform(1, 3.9))
        if family == "constant":
            length, pin = 800, 170
        agents.append((rng.randint(8, 78), length, pin, rng.randint(5, 350)))
    order = rng.sample(range(n), n)
    windows = [(1, n)] * n
    cost, ctx = 0, initial
    for i, u in enumerate(order, 1):
        _, length, pin, pout = agents[u]
        cost += ctx * pin + length * pout
        ctx += length
        radius = 4 if rng.random() < fraction else int(size * n)
        lo, hi = rng.randint(1, radius), rng.randint(1, radius)
        if radius == 4 or rng.random() < .85:
            windows[u] = max(1, i - lo), min(n, i + hi)
    budget = cost * (110 if family == "clash" else 120) // 100
    deps = set()
    while len(deps) < int(n*density):
        i, j = sorted(rng.sample(range(n), 2))
        deps.add((order[i]+1, order[j]+1))
    chain = dict(zip(order, order[1:]))
    local = {u: set(rng.sample(order, degree)) for u in order}

    def arc(u, v):
        if u == v:
            return 0., 0.
        if v in local[u] or (family == "hidden" and v == chain.get(u)):
            if family in ("prize", "constant"):
                return 100., 0.
            if family == "direct":
                return rng.uniform(75, 100), rng.uniform(0, .28)
            return rng.uniform(90, 100), rng.uniform(0, .08)
        if family in ("prize", "hidden"):
            return rng.uniform(0, 9), rng.uniform(.58, .94)
        if family == "decoy":
            if rng.randrange(2):
                return rng.uniform(71, 100), rng.uniform(.55, 1.)
            return rng.uniform(0, 25), rng.uniform(.01, .56)
        if family == "constant":
            return 10., .45
        return rng.uniform(0, 41), rng.uniform(.16, 1.)

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, agent)) for agent in agents)
    risk = []
    for u in range(n):
        g, r = zip(*(arc(u, v) for v in range(n)))
        lines.append(" ".join(f"{x:.3f}" for x in g))
        risk.append(" ".join(f"{x:.3f}" for x in r))
    lines.extend(risk)
    lines.append(str(len(deps)))
    lines.extend(f"{i} {j}" for i, j in sorted(deps))
    lines.extend(f"{i} {j}" for i, j in windows)
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n", f"N={n}, degree={degree}"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=PREFIXES)
    split = parser.parse_args().split
    for k, family in enumerate(FAMILIES):
        for level in range(4):
            seed = PREFIXES[split] + 4*k + level + 1
            save(split, family, seed, *make(seed, family, level))
