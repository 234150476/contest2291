"""生成指定的开发或留出批次，并用官方评分器验证每个 witness。"""
import argparse

from model import Model, save


def factorial(base):
    for i, name in enumerate(("surge", "mist", "pivot", "veil")):
        yield Model(name, base + i, base, costs="split" if i >= 2 else "log",
                    reward="veil" if i % 2 else "deep")


def screen():
    for layout in (212101, 212103, 212105):
        for i, name in enumerate(("veil", "shock")):
            yield Model(name, layout + i, layout, costs="split", reward="veil",
                        slack=5, risk=.105, spikes=(.10, .055)[i])


def windows():
    for layout in (213101, 213103, 213105):
        for i, name in enumerate(("loose", "close")):
            yield Model(name, layout + i, layout, costs="split", reward="veil",
                        degree=18, density=2.2, slack=6, risk=.082, narrow=(.048, .12)[i])


def slope():
    for k, layout in enumerate((214101, 214103, 214105, 214107)):
        costs = ("log", "split")[k % 2]
        for i, reward in enumerate(("soft", "veil")):
            yield Model(reward + costs, layout + i, layout, costs=costs, reward=reward, n=480,
                        degree=14, narrow=.048, radius=.34, density=1.4, slack=8, risk=.068)


def holdout(first=215100):
    """四轮各四图，布局和全部矩阵都独立抽样；仅创建输入和校验 witness。"""
    for base in range(first, first + 400, 100):
        for i, costs in enumerate(("log", "split"), 1):
            seed = base + i
            yield Model("mild" + costs, seed, seed, costs=costs, reward="soft", n=480,
                        degree=14, narrow=.048, radius=.34, density=1.4, slack=8, risk=.068)
            seed = base + i + 2
            yield Model("steep" + costs, seed, seed, costs=costs, reward="veil", n=500,
                        degree=17, narrow=.11, radius=.27, density=1.7, slack=5, risk=.105)


SPLITS = {
    "pilot": list(factorial(211101)),
    "screen": list(screen()),
    "windows": list(windows()),
    "slope": list(slope()),
    "holdout": list(holdout()),
    "sealed": list(holdout(335100)),
    "vault": list(holdout(355100)),
    "lockbox": list(holdout(375100)),
    "treasury": list(holdout(395100)),
    "escrow": list(holdout(415100)),
    "vault4": list(holdout(435100)),
    "strongbox": list(holdout(455100)),
    "chest": list(holdout(475100)),
    "coffer": list(holdout(495100)),
    "casket": list(holdout(515100)),
    "box9": list(holdout(535100)),
}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=SPLITS)
    args = parser.parse_args()
    for item in SPLITS[args.split]:
        save(args.split, item)
