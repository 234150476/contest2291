"""穷举活动窗口内的全排列，用官方评分器核对最优 witness。"""

from itertools import permutations, product
from math import exp
from pathlib import Path
import csv
import random
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[1]))
from generate import SCORER, validate_internal


# 每个活动块以零基起点和长度表示；其余节点的位置固定。
CASES = (
    ("overlap", 6201, 23, [(2, 8)], 50),
    ("reuse", 6203, 30, [(0, 4), (11, 4), (26, 4)], 40),
    ("boundary", 6207, 26, [(9, 7)], 0),
    ("coupled", 6209, 40, [(4, 5), (27, 5)], 12),
)


def solve(family, seed, n, blocks, percentile):
    rng = random.Random(seed)
    order = list(range(n))
    rng.shuffle(order)
    initial = 137
    rows = [(rng.randint(1, 90), rng.randint(1, 200), rng.randint(1, 55), rng.randint(1, 45))
            for _ in order]
    windows = [(0, 0)] * n
    for i, u in enumerate(order):
        windows[u] = (i + 1, i + 1)
    choices, edges = [], []
    for start, size in blocks:
        group = order[start:start + size]
        edges.append((group[0], group[-1]))
        if size >= 6:
            edges.append((group[1], group[-2]))
        for i, u in enumerate(group):
            lo, hi = 0, size - 1
            if family == "overlap":
                lo, hi = max(lo, i - 3), min(hi, i + 3)
            if family == "boundary":
                # 输入单价相同、长度严格递增，排序后成本唯一最低。
                rows[u] = (rows[u][0], 10 + i * 20, 23, 6)
            windows[u] = (start + lo + 1, start + hi + 1)
        choices.append(list(permutations(group)))

    gain = [[rng.randint(0, 80) if u != v else 0 for v in range(n)] for u in range(n)]
    risk = [[rng.randint(0, 1000) if u != v else 0 for v in range(n)] for u in range(n)]
    if family == "boundary":
        # 插入一条更高收益路径，交换内部相邻节点后仍满足依赖，但必定超预算。
        expensive = order.copy()
        k = blocks[0][0] + 2
        expensive[k], expensive[k + 1] = expensive[k + 1], expensive[k]
        for u, v in zip(expensive, expensive[1:]):
            gain[u][v] = 100

    states = []
    for parts in product(*choices):
        p = order.copy()
        for (start, size), perm in zip(blocks, parts):
            p[start:start + size] = perm
        if any(not windows[u][0] <= i <= windows[u][1] for i, u in enumerate(p, 1)):
            continue
        if any(p.index(u) >= p.index(v) for u, v in edges):
            continue
        cost, length = 0, initial
        for u in p:
            _, out, pin, pout = rows[u]
            cost += length * pin + out * pout
            length += out
        g = sum(gain[u][v] for u, v in zip(p, p[1:]))
        r = sum(risk[u][v] for u, v in zip(p, p[1:]))
        states.append((cost, g, r, p))

    budget = sorted(s[0] for s in states)[len(states) * percentile // 100]
    legal = [s for s in states if s[0] <= budget]
    quality = sum(row[0] for row in rows)

    def score(state):
        cost, g, r, _ = state
        return 100 * (quality + g) / (quality + 100 * (n - 1)) * exp(-cost / budget - 0.002 * r / 1000)

    best = max(legal, key=score)
    raw_gain = max(s[1] for s in states)
    legal_gain = max(s[1] for s in legal)
    if family == "boundary" and not (len(legal) == 1 and best[0] == budget and raw_gain > legal_gain):
        raise ValueError("预算边界测试不成立")

    lines = [f"{n} {initial} {budget}"]
    lines.extend(" ".join(map(str, row)) for row in rows)
    lines.extend(" ".join(map(str, row)) for row in gain)
    lines.extend(" ".join(f"{x / 1000:.3f}" for x in row) for row in risk)
    lines.append(str(len(edges)))
    lines.extend(f"{u + 1} {v + 1}" for u, v in edges)
    lines.extend(f"{lo} {hi}" for lo, hi in windows)
    instance = "\n".join(lines) + "\n"
    witness = " ".join(str(u + 1) for u in best[3]) + "\n"
    validate_internal(instance, witness)
    base = ROOT / "cases" / family / str(seed)
    base.parent.mkdir(parents=True, exist_ok=True)
    for ext, content in ((".in", instance), (".witness", witness)):
        with base.with_suffix(ext).open("x", encoding="utf-8", newline="\n") as stream:
            stream.write(content)
    result = subprocess.run([SCORER, base.with_suffix(".in"), base.with_suffix(".witness")],
                            capture_output=True, check=True, encoding="utf-8", timeout=10)
    fields = dict(line.split(": ", 1) for line in result.stdout.splitlines())
    if fields["valid"] != "yes" or abs(float(fields["points"]) - score(best)) > 5.1e-11:
        raise ValueError(f"官方评分与穷举计算不符：{family}/{seed}")
    return (family, seed, n, len(states), len(legal), budget, best[0], raw_gain, legal_gain, fields["points"])


if __name__ == "__main__":
    report = ROOT / "optimal.csv"
    if report.exists() or (ROOT / "cases").exists():
        raise SystemExit("拒绝覆盖已有对照集，请在新的同级目录生成。")
    records = [solve(*case) for case in CASES]
    with report.open("x", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(("Family", "Seed", "N", "BeforeBudget", "Legal", "Budget", "BestCost",
                         "MaxGainBeforeBudget", "MaxLegalGain", "Points"))
        writer.writerows(records)
