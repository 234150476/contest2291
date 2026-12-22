"""在不同规模和约束结构上对照历史版本。每轮 25 题，按种子重建并校验原文。"""

from dataclasses import dataclass
from pathlib import Path
import argparse
import random
import sys

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]))
from generate import official_validate, validate_internal


@dataclass(frozen=True)
class Case:
    family: str
    n: int
    deps: float             # 每个节点对应的有向边条数
    radius: float           # 相对 N 的窗口半径上限；0 表示全宽
    spread: float           # 短输出优先的排序噪声；0 表示随机排列
    extra: float            # 在已知合法排列上增加的预算百分比
    q: int                  # 基础质量的中心值
    pins: int = 0           # 固定位置数量


CASES = (
    Case("cramped", 18, 1.5, .28, 0, 12, 38),
    Case("hierarchy", 65, 6, .65, 0, 11, 50),
    Case("plain", 84, 0, 0, 0, 21, 60),
    Case("special", 103, 1, .2, 1.7, 4, 45),
    Case("tariff", 162, 1.5, .45, 1.0, 2, 56),
    Case("schools", 234, 0, .65, 0, 12, 70),
    Case("tempt", 249, .8, .45, 0, 13, 52),
    Case("plain", 267, 3, .6, 0, 12, 38),
    Case("noisy", 286, 2.5, .22, 0, 10, 36),
    Case("fray", 314, .4, .6, 0, 13, 45, 3),
    Case("cramped", 338, 1, .055, 0, 14, 59),
    Case("hierarchy", 351, 8, .5, 0, 12, 56),
    Case("tariff", 360, 2, .44, 1.5, 4, 41),
    Case("plain", 376, .7, .65, 0, 22, 56),
    Case("schools", 391, 2, .4, 0, 15, 40),
    Case("special", 406, 1, .42, 0, 17, 42),
    Case("tempt", 425, 5, .45, 0, 16, 45),
    Case("noisy", 444, 2, .36, 0, 11, 28),
    Case("fray", 456, 2.5, .42, 0, 12, 49, 7),
    Case("plain", 468, 0, 0, 0, 21, 55),
    Case("hierarchy", 479, 10, .45, 0, 13, 48),
    Case("tariff", 488, .8, .55, 2, 3, 48),
    Case("special", 495, 2, .35, 0, 12, 48),
    Case("plain", 500, 1, .32, 0, 12, 48),
    Case("fray", 500, 1.4, .23, 0, 14, 53, 0),
)
SPLITS = {"pilot": (70100,), "develop": (71100, 72100),
          "select": (73100, 74100, 75100, 76100),
          "blind": (77100, 78100, 79100, 80100),
          "sound": (93100, 94100, 95100, 96100),
          "channel": (305100, 306100, 307100, 308100),
          "narrows": (325100, 326100, 327100, 328100),
          "estuary": (345100, 346100, 347100, 348100),
          "inshore": (365100, 366100, 367100, 368100),
          "lagoon": (385100, 386100, 387100, 388100),
          "atoll": (405100, 406100, 407100, 408100),
          "pelagic": (425100, 426100, 427100, 428100),
          "shelf": (445100, 446100, 447100, 448100),
          "bayou": (465100, 466100, 467100, 468100),
          "gulley": (485100, 486100, 487100, 488100),
          "delta8": (505100, 506100, 507100, 508100),
          "creek": (525100, 526100, 527100, 528100)}


def matrices(rng, spec, pos):
    n, name = spec.n, spec.family
    groups = [rng.randrange(12) for _ in range(n)]

    def arc(i, j):
        if i == j:
            return 0., 0.
        if name == "schools":
            if groups[i] == groups[j] or groups[j] == (groups[i] + 1) % 12:
                return rng.uniform(55, 100), rng.uniform(.01, .46)
            return rng.uniform(0, 55), rng.uniform(.2, 1)
        if name == "special":
            if rng.random() < 5 / n:
                return rng.uniform(74, 100), rng.uniform(.01, .33)
            return rng.uniform(0, 37), rng.random()
        if name == "noisy":
            if (pos[j] == pos[i] + 1 and rng.random() < .76) or rng.random() < 4 / n:
                return rng.uniform(77, 100), rng.uniform(.02, .22)
            return rng.uniform(0, 64), rng.uniform(.13, 1)
        if name == "tempt":
            x = rng.random()
            return x * 100, .65 * x + .35 * rng.random()
        if name == "tariff":
            return rng.uniform(3, 80), rng.uniform(0, .62)
        return rng.uniform(0, 100), rng.random()

    gain, risk = [], []
    for i in range(n):
        g, r = zip(*(arc(i, j) for j in range(n)))
        gain.append(" ".join(f"{x:.3f}" for x in g))
        risk.append(" ".join(f"{x:.3f}" for x in r))
    return gain + risk


def build(spec, seed):
    rng = random.Random(seed)
    n = spec.n
    initial = rng.randint(1000, 150000)
    agents = []
    for _ in range(n):
        length, pin = rng.randint(60, 5000), rng.randint(5, 500)
        if spec.family == "tariff":
            length, pin = int(10**rng.uniform(2, 4.68)), int(10**rng.uniform(1, 4))
        agents.append((rng.randint(spec.q - 25, spec.q + 25), length, pin, rng.randint(1, 500)))
    order = rng.sample(range(n), n)
    if spec.spread:
        order.sort(key=lambda u: agents[u][1] / agents[u][2] * 2**rng.uniform(-spec.spread, spec.spread))
    windows, pos = [(1, n)] * n, [0] * n
    fixed = set(rng.sample(order, spec.pins))
    cost, context = 0, initial
    for k, u in enumerate(order, 1):
        pos[u] = k
        _, length, pin, pout = agents[u]
        cost += pin * context + length * pout
        context += length
        if u in fixed:
            windows[u] = (k, k)
        elif spec.radius and (spec.family == "cramped" or rng.random() < .83):
            r = max(1, int(spec.radius * n))
            if spec.family == "fray" and rng.random() < .14:
                r = rng.choice((1, 3, 7))
            windows[u] = (max(1, k - rng.randint(1, r)), min(n, k + rng.randint(1, r)))
    budget = cost + int(cost * spec.extra / 100)
    if not 1 <= budget <= 10**15:
        raise ValueError((spec, budget))
    edges = set()
    while len(edges) < int(spec.deps * n):
        i, j = sorted(rng.sample(range(n), 2))
        if spec.family == "hierarchy" and i // 20 == j // 20:
            continue
        edges.add((order[i]+1, order[j]+1))
    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    lines.extend(matrices(rng, spec, pos))
    lines.append(str(len(edges)))
    lines.extend(f"{u} {v}" for u, v in sorted(edges))
    lines.extend(f"{l} {r}" for l, r in windows)
    return "\n".join(lines) + "\n", " ".join(str(u + 1) for u in order) + "\n"


def prepare(split):
    expected = set()
    for base in SPLITS[split]:
        for k, spec in enumerate(CASES, 1):
            path = ROOT / split / spec.family / f"{base+k}.in"
            data, order = build(spec, base+k)
            validate_internal(data, order)
            path.parent.mkdir(parents=True, exist_ok=True)
            for item, value in ((path, data), (path.with_suffix(".witness"), order)):
                expected.add(item)
                if item.exists():
                    if item.read_text(encoding="utf-8") != value:
                        raise ValueError(f"已有数据与固定种子不符: {item}")
                else:
                    with item.open("x", encoding="utf-8", newline="\n") as f:
                        f.write(value)
            official_validate(path, path.with_suffix(".witness"))
            print(f"{split}/{spec.family}/{base+k} N={spec.n}: valid", flush=True)
    actual = {x for x in (ROOT / split).rglob("*") if x.is_file()}
    if expected != actual:
        raise ValueError(f"题集文件不一致: {actual ^ expected}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=SPLITS)
    prepare(parser.parse_args().split)
