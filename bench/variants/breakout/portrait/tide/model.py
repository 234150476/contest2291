"""交叉改变少数高成本节点的分布、强边的可见程度和窗口约束。"""

from dataclasses import dataclass
from pathlib import Path
import random
import sys

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[3]))
from generate import official_validate, validate_internal


@dataclass(frozen=True)
class Model:
    family: str
    seed: int
    layout: int
    costs: str = "log"
    reward: str = "deep"
    degree: int = 17
    local: int = 0
    n: int = 500
    narrow: float = .11
    radius: float = .27
    density: float = 1.7
    slack: int = 8
    risk: float = .04
    quality: int = 24
    spikes: float = .10


def agents_for(model):
    rng = random.Random(model.layout + 10_000_000)
    rows = []
    for _ in range(model.n):
        p, out, pin = rng.random(), rng.random(), rng.random()
        if model.costs == "log":
            length, price = int(10 ** (1 + 3.35 * out)), int(10 ** (1 + 2.85 * pin))
        elif model.costs == "split":
            length = int((11000 if p < model.spikes else 300) * (1 + out))
            price = int((4400 if model.spikes <= p < 2 * model.spikes else 100) * (1 + pin))
        else:
            raise ValueError(model.costs)
        rows.append((rng.randint(3, model.quality), length, price, rng.randint(5, 300)))
    return rows


def make(model):
    rng = random.Random(model.layout)
    n = model.n
    initial = rng.randint(10_000, 55_000)
    order = rng.sample(range(n), n)
    agents = agents_for(model)
    windows = [(1, n)] * n
    cost, context = 0, initial
    for i, u in enumerate(order, 1):
        _, out, pin, pout = agents[u]
        cost += context * pin + out * pout
        context += out
        selector, left, right = rng.random(), rng.random(), rng.random()
        if selector < .85:
            span = 4 if selector < model.narrow else int(n * model.radius)
            windows[u] = max(1, i - 1 - int(left * span)), min(n, i + 1 + int(right * span))
    budget = cost * (100 + model.slack) // 100
    if not 0 < budget <= 10**15:
        raise ValueError(budget)

    deps = set()
    while len(deps) < int(n * model.density):
        i, j = sorted(rng.sample(range(n), 2))
        deps.add((order[i], order[j]))
    rows = []
    graph = random.Random(model.layout + 20_000_000)
    position = {u: i for i, u in enumerate(order)}
    for u in range(n):
        i = position[u]
        near = order[max(0, i - 45):i + 46]
        row = set(graph.sample([v for v in near if u != v], model.local))
        while len(row) < model.degree:
            v = graph.randrange(n)
            if v != u:
                row.add(v)
        rows.append(row)

    values = random.Random(model.layout + 30_000_000)

    def edge(u, v):
        if u == v:
            return 0., 0.
        x, y, z = values.random(), values.random(), values.random()
        if v in rows[u]:
            return 90 + 10 * x, model.risk + .065 * y
        if model.reward in ("veil", "soft") and z < .34:
            return 47 + 22 * x, .88 + .12 * y
        if model.reward == "soft":
            return 41 * x, .16 + .84 * y
        return 15 * x, .61 + .39 * y

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in agents)
    risk = []
    for u in range(n):
        g, e = zip(*(edge(u, v) for v in range(n)))
        lines.append(" ".join(f"{x:.3f}" for x in g))
        risk.append(" ".join(f"{x:.3f}" for x in e))
    lines.extend(risk)
    lines.append(str(len(deps)))
    lines.extend(f"{u + 1} {v + 1}" for u, v in sorted(deps))
    lines.extend(f"{lo} {hi}" for lo, hi in windows)
    witness = " ".join(str(u + 1) for u in order) + "\n"
    return "\n".join(lines) + "\n", witness


def save(split, model):
    data, witness = make(model)
    validate_internal(data, witness)
    folder = ROOT / "data" / split / model.family
    folder.mkdir(exist_ok=True, parents=True)
    test = folder / f"{model.seed}.in"
    for path, text in ((test, data), (test.with_suffix(".witness"), witness)):
        if path.exists():
            if path.read_text(encoding="utf-8") != text:
                raise ValueError(f"已生成的题目不匹配：{path}")
        else:
            with path.open("x", encoding="utf-8", newline="\n") as f:
                f.write(text)
    official_validate(test, test.with_suffix(".witness"))
    print(f"{model.family}/{model.seed}: witness valid", flush=True)
