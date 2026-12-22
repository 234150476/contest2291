"""有向稀疏协作、收益风险冲突和异质紧预算。"""

import random


SIZES = {
    "sparse": (100, 240, 470),
    "tradeoff": (130, 300, 500),
    "budget": (100, 250, 450),
}


def make_agents(family, n, rng):
    if family == "budget":
        # 不同量级的输出长度和输入单价，使相邻交换也可能耗尽预算。
        return [(rng.randint(10, 65), rng.choice((20, 400, 5000)) * rng.randint(1, 10),
                 rng.choice((10, 200, 1000)) * rng.randint(1, 10), rng.randint(10, 1000))
                for _ in range(n)]
    q_range = (0, 8) if family == "sparse" else (24, 60)
    return [(rng.randint(*q_range), rng.randint(600, 1400), rng.randint(70, 130),
             rng.randint(50, 180)) for _ in range(n)]


def matrices(family, n, rng):
    # 稀疏强边独立于 witness，约束可能截断环中的高分链。
    ring = rng.sample(range(n), n)
    successor = dict(zip(ring, ring[1:] + ring[:1]))

    def pair(u, v):
        if u == v:
            return 0, 0
        if family == "sparse":
            if v == successor[u]:
                return rng.randint(90, 100), rng.uniform(.01, .25)
            if rng.random() < 2 / n:
                return rng.randint(70, 100), rng.uniform(.25, 1)
            return 0, rng.uniform(.1, .9)
        if family == "tradeoff":
            # 安全接力的收益居中，收益最高的连接也最危险。
            p = rng.random()
            if p < .12:
                return rng.randint(88, 100), rng.uniform(.84, 1)
            if p < .18:
                return rng.randint(45, 68), rng.uniform(.01, .12)
            return rng.randint(20, 83), rng.uniform(.43, .76)
        return rng.randint(0, 100), rng.random()

    gains, risks = [], []
    for u in range(n):
        gain, risk = zip(*(pair(u, v) for v in range(n)))
        gains.append(" ".join(map(str, gain)))
        risks.append(" ".join(f"{x:.3f}" for x in risk))
    return gains + risks


def make_case(family, seed, index):
    rng = random.Random(seed)
    n = SIZES[family][index]
    initial = rng.randint(1000, 60_000)
    agents = make_agents(family, n, rng)
    order = rng.sample(range(n), n)
    if family == "budget":
        # 从带扰动的低成本顺序确定预算，而非以任意随机顺序放宽预算。
        order.sort(key=lambda u: agents[u][1] / agents[u][2] * 2 ** rng.uniform(-.55, .55))
    context, cost = initial, 0
    windows = [(1, n)] * n
    for pos, u in enumerate(order, 1):
        _, length, pin, pout = agents[u]
        cost += context * pin + length * pout
        context += length
        if index and rng.random() < .5:
            radius = n // (index + 1)
            windows[u] = (max(1, pos - rng.randint(0, radius)), min(n, pos + rng.randint(0, radius)))
    slack = (0, 5, 20)[index] if family == "budget" else 2000
    budget = cost + cost * slack // 10_000
    if not 1 <= budget <= 10**15:
        raise ValueError(f"预算越界：{budget}")
    edges = set()
    while len(edges) < index * n // 2:
        i, j = sorted(rng.sample(range(n), 2))
        edges.add((order[i] + 1, order[j] + 1))

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    lines.extend(matrices(family, n, rng))
    lines.append(str(len(edges)))
    lines.extend(f"{u} {v}" for u, v in sorted(edges))
    lines.extend(f"{left} {right}" for left, right in windows)
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n"
