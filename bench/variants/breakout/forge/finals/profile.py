"""固定分层的外部复核：近固定窗口与常规混合图错开种子。"""
import argparse
import csv
from decimal import Decimal
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "latent" / "masked"))
from band import PROFILES, make_case, official_validate, validate_internal

sys.stdout.reconfigure(encoding="utf-8")
GROUPS = {"bank": (141100, 142100, 143100, 144100),
          "cliff": (145100, 146100, 147100, 148100),
          "height": (309100, 310100, 311100, 312100),
          "ledge": (329100, 330100, 331100, 332100),
          "ridgeway": (349100, 350100, 351100, 352100),
          "mesa": (369100, 370100, 371100, 372100),
          "arch": (389100, 390100, 391100, 392100),
          "spire": (409100, 410100, 411100, 412100),
          "crag": (429100, 430100, 431100, 432100),
          "summitc": (449100, 450100, 451100, 452100),
          "tor": (469100, 470100, 471100, 472100),
          "spireb": (489100, 490100, 491100, 492100),
          "butte": (509100, 510100, 511100, 512100),
          "mesa9": (529100, 530100, 531100, 532100)}


def prepare(split):
    root = HERE / "panels" / split
    files = set()
    for base in GROUPS[split]:
        for k, family in enumerate(PROFILES, start=1):
            seed = base + k
            instance, witness = make_case(seed, family, 1)
            validate_internal(instance, witness)
            folder = root / family
            folder.mkdir(parents=True, exist_ok=True)
            for ext, text in (("in", instance), ("witness", witness)):
                path = folder / f"{seed}.{ext}"
                files.add(path)
                if path.exists():
                    if path.read_text(encoding="utf-8") != text:
                        raise ValueError(f"已有数据不符：{path}")
                else:
                    with path.open("x", encoding="utf-8", newline="\n") as f:
                        f.write(text)
            official_validate(folder / f"{seed}.in", folder / f"{seed}.witness")
            print(f"{family}/{seed} N=492: valid", flush=True)
    if files != {p for p in root.rglob("*") if p.is_file()}:
        raise ValueError("专项清单与计划不符")


def read(name, panel):
    path = HERE.parent / "lab" / name / panel / "cases.csv"
    with path.open(encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    if any(row[key + "Status"] != "valid" for key in ("Baseline", "Candidate") for row in rows):
        raise ValueError(f"发现无效输出：{panel}")
    return {int(row["Seed"]): Decimal(row["DeltaPoints"]) for row in rows}


def estimate(name, mixed, extra):
    field = read(name, mixed)
    bank = read(name, extra)
    rounds = sorted({seed // 100 * 100 for seed in field})
    if len(rounds) != 4 or len(field) != 100 or len(bank) != 16:
        raise ValueError("预期四轮，每轮 25 道混合题、4 道近固定题")
    numbers = []
    for base, near in zip(rounds, GROUPS[extra], strict=True):
        small = sum(field[base + i] for i in range(1, 18))
        standard = sum(field[base + i] for i in (18, 20, 22, 23)) * 3 / 4
        large = sum(field[base + i] for i in (19, 21, 24, 25)) / 2
        special = [bank[near + i] for i in range(1, 5)]
        plain = small + standard + large
        numbers.append((small, standard, large, sum(special) * 3 / 4, plain + sum(special) * 3 / 4,
                        plain + sum(special) - max(special)))
    print("中小图 | 常规大图 | 混合大图 | 近固定 | 25题加权 | 各轮剔除近固定最大增量后")
    for rows in numbers + [tuple(sum(col) / len(col) for col in zip(*numbers))]:
        print(" ".join(f"{x:+.4f}" for x in rows))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("split", choices=GROUPS)
    parser.add_argument("--name", help="已测候选名；省略时生成数据")
    parser.add_argument("--mixed", default="blind")
    args = parser.parse_args()
    if args.name:
        estimate(args.name, args.mixed, args.split)
    else:
        prepare(args.split)
