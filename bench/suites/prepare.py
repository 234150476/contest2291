"""生成固定自评集；已有集合须与按相同种子重建的内容一致。"""

import argparse
import sys
from pathlib import Path

import structured

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parent))
import scale
from generate import SCORER, official_validate, validate_internal
from variants.chain_check import generate_chains


# 数字后缀固定到具体家族与规模，避免扩充某个家族时改变其他题的种子。
FIRST = {
    "collaboration": 1, "risk": 3, "cost": 5, "tight": 7, "dependency": 9, "mixed": 11,
    "chains": 13, "groups": 15, "sparse": 17, "tradeoff": 20, "budget": 23,
}
PREFIXES = {
    "quick": (9100,), "train": (9100,), "holdout": (10100,),
    "stress": (9100, 10100, 12100, 13100),
    "final": (11100, 12100, 13100, 14100),
    "audit": (15100, 16100),
    "confirm": (17100, 18100),
    "blind": (19100, 20100, 21100, 22100),
    "boundary": (23100, 24100, 25100),
    "reserve": (26100, 27100, 28100, 29100, 30100, 31100),
    "summit": tuple(range(32100, 40100, 1000)),
    "summitb": tuple(range(40100, 48100, 1000)),
    "ascent": (62100, 63100, 64100),
    "harbor": (81100, 82100, 83100, 84100),
    "delta": (85100, 86100, 87100, 88100),
    "inlet": (89100, 90100, 91100, 92100),
    "passage": (301100, 302100, 303100, 304100),
    "shoal": (321100, 322100, 323100, 324100),
    "tidal": (341100, 342100, 343100, 344100),
    "silt": (361100, 362100, 363100, 364100),
    "surf": (381100, 382100, 383100, 384100),
    "basin3": (401100, 402100, 403100, 404100),
    "firth": (421100, 422100, 423100, 424100),
    "bight": (441100, 442100, 443100, 444100),
    "cape": (461100, 462100, 463100, 464100),
    "dune": (481100, 482100, 483100, 484100),
    "cove": (501100, 502100, 503100, 504100),
    "strand": (521100, 522100, 523100, 524100),
}
QUICK = {6, 8, 13, 18, 22}
STRESS = {9115, 9117, 9118, 9120, 10104, 12119, 13119}


def boundary_cases():
    # 与三个定向开发批次使用相同的生成器、规模和种子。
    for i, (size, count) in enumerate(((24, 0), (105, 0), (480, 0), (50, 2),
                                       (250, 2), (90, 3), (120, 3), (48, 4)), 1):
        yield "weave" if count else "ratio", 23100 + i, count, size
    for index, family in enumerate(("minimum", "crossed", "close", "loose")):
        for k, size in enumerate((12, 15, 17, 19, 21, 22)):
            yield family, 24101 + index * 6 + k, 4 + k % 3, size
    for k, (size, width) in enumerate(((38, 3), (56, 4), (75, 5), (120, 3), (174, 3), (224, 2))):
        yield "exact", 25101 + k, width, size
        yield "narrow", 25107 + k, width, size


def cases(split):
    if split == "boundary":
        yield from boundary_cases()
        return
    for family, first in FIRST.items():
        if family in scale.PROFILES:
            sizes = scale.PROFILES[family].sizes
        elif family in structured.SIZES:
            sizes = structured.SIZES[family]
        else:
            sizes = (120, 420)
        for index, size in enumerate(sizes):
            suffix = first + index
            if split != "quick" or suffix in QUICK:
                for prefix in PREFIXES[split]:
                    seed = prefix + suffix
                    if split != "stress" or seed in STRESS:
                        yield family, seed, index, size


def generate(family, seed, index, size):
    if family in ("ratio", "weave"):
        from variants.limits.generate import make_case
        return make_case(seed, size, index)
    if family in ("minimum", "crossed", "close", "loose", "exact", "narrow"):
        from variants.completion.generate import make
        slack = {"close": 8, "loose": 1500, "narrow": 2}.get(family, 0)
        return make(seed, size, index, slack, family not in ("minimum", "loose"))
    if family in scale.PROFILES:
        return scale.make_case(family, seed, index)
    if family in structured.SIZES:
        return structured.make_case(family, seed, index)
    return generate_chains.make_case(family, seed, size)


def check_files(directory, expected):
    actual = {p for p in directory.rglob("*") if p.is_file() and p.suffix.lower() in (".in", ".witness")}
    if expected != actual:
        missing = sorted(str(p.relative_to(directory)) for p in expected - actual)
        extra = sorted(str(p.relative_to(directory)) for p in actual - expected)
        raise SystemExit(f"{directory} 清单不符，缺少 {missing}，多出 {extra}")


def prepare(split):
    directory = ROOT / "data" / split
    planned = list(cases(split))
    create = not directory.exists()
    if create:
        if not SCORER.is_file():
            raise SystemExit(f"找不到官方评分器：{SCORER}")
        directory.mkdir(parents=True)
    else:
        expected = {directory / family / f"{seed}.{ext}" for family, seed, _, _ in planned
                    for ext in ("in", "witness")}
        check_files(directory, expected)

    for spec in planned:
        family, seed, _, _ = spec
        path = directory / family / f"{seed}.in"
        answer = path.with_suffix(".witness")
        instance, witness = generate(*spec)
        if create:
            validate_internal(instance, witness)
            path.parent.mkdir(exist_ok=True)
            for target, content in ((path, instance), (answer, witness)):
                with target.open("x", encoding="utf-8", newline="\n") as stream:
                    stream.write(content)
            official_validate(path, answer)
        else:
            for target, content in ((path, instance), (answer, witness)):
                with target.open(encoding="utf-8", newline="") as stream:
                    if stream.read() != content:
                        raise SystemExit(f"文件与固定种子的生成结果不符：{target}")
    action = "已生成并通过官方 witness 校验" if create else "已逐一核对实例和 witness"
    print(f"{split}: {len(planned)} 题，{action}。")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--set", choices=PREFIXES, required=True, dest="split")
    prepare(parser.parse_args().split)
