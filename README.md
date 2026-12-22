# Codeforces 2291 A

[最后一次正分提交 403163628](https://codeforces.com/contest/2291/submission/403163628) 使用 **ridge1**，初测 **911.958 分**。与 wake2 相比提高 0.452 分，13 胜、2 平、10 负。[25 题全部通过](bench/runs/online-403163628/profile.csv)，最慢 4453 ms。

[可读源码](main.cpp) · [提交源码](bench/reference/ridge1.cpp) · [官方评分器](local_scorer/files/local_scorer.cpp) · [自评入口](score.ps1)

## 本地自评

在本目录用 PowerShell 7 运行。需要 Python 3.10+；编译源码还需 g++。随附的 `main.exe` 由提交稿编译，修改源码后应省略 `-Candidate`，让脚本重新编译。

```powershell
$ErrorActionPreference = 'Stop'
.\bench\scoring\check.ps1                     # 官方样例、无效答案、穷举对照与线上总分
.\score.ps1 -Set quick -Candidate .\main.exe   # 直接检查归档程序
.\score.ps1 -Set train -Standard gnu++20      # 编译 main.cpp 后自评

# 同题运行当前源码和最后一次线上提交，逐题比较
.\score.ps1 -Set holdout -Standard gnu++20 -Baseline .\bench\reference\ridge1.cpp
```

[题集生成器](bench/suites/prepare.py)按需创建 `bench/suites/data/<集合>/<家族>/` 下的输入和同名 `.witness` 合法排列。首次生成时用官方评分器核验；已有集合按种子逐一核对。批测输出在 `bench/runs/score-<集合>-<时间戳>/`，其中 `cases.csv` 是逐题对照，`summary.csv` 是各家族汇总，`report.txt` 记载程序、时限和总分。编译产物位于 `bench/build/`。这些目录会随运行增长。

| 集合 | 题数 | 种子和用途 |
| --- | ---: | --- |
| quick | 5 | 9106、9108、9113、9118、9122，快速检查 |
| train | 25 | 9101–9125，开发对照 |
| holdout | 25 | 10101–10125，历史留出集 |
| stress | 7 | 9115、9117、9118、9120、10104、12119、13119，超时回归 |
| boundary | 44 | 23101–23108、24101–24124、25101–25112，极紧预算 |
| firth | 100 | 421101–421125 起，每轮加 1000，共 4 轮 |

常规题覆盖协作、风险、成本、紧窗口、依赖、混合、协作链、协作群、稀疏强边、收益风险冲突和异质紧预算。默认以 [relay](bench/reference/relay.cpp) 为基准，quick 和 train 使用[固定答案](bench/suites/relay.csv)，分别为 145.237 和 802.516 分。显式传入 `-Baseline` 时同题实跑两版。搜索按墙钟时间截止，机器负载会影响结果。

每题超过 5000 ms、输出非法或进程异常均计零。总分按每题四舍五入到三位小数后相加；报告另列原始分之和。合成题用于比较改动；[比赛题面](https://codeforces.com/contest/2291/problem/A)规定终测使用另外 100 道题。

## 最后版本的 331 题对照

双方 331 题均合法，ridge1 最慢 4635 ms。两套 100 题主卷共 8 轮，7 轮提高；极紧预算卷下降 0.234 分。下表链接到逐题记录；[原始排列与评分输出](bench/variants/breakout/forge/lab/bwRidge1/answers.zip)另行压缩保存，包含[七道已知分数对照](bench/variants/breakout/forge/lab/bwRidge1/known/results.csv)的原文。

| 题集 | 场景 | 题数 | wake2 | ridge1 | 分差 |
| --- | --- | ---: | ---: | ---: | ---: |
| [firth](bench/variants/breakout/forge/lab/bwRidge1/firth/cases.csv) | 常规 | 100 | 3241.535 | 3243.111 | +1.576 |
| [pelagic](bench/variants/breakout/forge/lab/bwRidge1/pelagic/cases.csv) | 混合 | 100 | 3637.947 | 3640.449 | +2.502 |
| [crag](bench/variants/breakout/forge/lab/bwRidge1/crag/cases.csv) | 近固定窗口 | 16 | 539.148 | 539.769 | +0.621 |
| [skylight](bench/variants/breakout/forge/lab/bwRidge1/skylight/cases.csv) | 成对窗口 | 24 | 871.599 | 873.003 | +1.404 |
| [indigo](bench/variants/breakout/forge/lab/bwRidge1/indigo/cases.csv) | 边权反差 | 24 | 969.050 | 973.736 | +4.686 |
| [vault4](bench/variants/breakout/forge/lab/bwRidge1/vault4/cases.csv) | 成本差异 | 16 | 604.977 | 609.468 | +4.491 |
| [stress](bench/variants/breakout/forge/lab/bwRidge1/stress/cases.csv) | 历史超时 | 7 | 213.362 | 213.639 | +0.277 |
| [boundary](bench/variants/breakout/forge/lab/bwRidge1/boundary/cases.csv) | 极紧预算 | 44 | 1037.899 | 1037.665 | −0.234 |

直接复核存档，无需生成题目：

```powershell
$ErrorActionPreference = 'Stop'
.\bench\variants\breakout\forge\finals\review.ps1 bwRidge1 -Primary firth,pelagic -Special crag,vault4,stress,boundary -ContrastPanels skylight,indigo
```

如需复跑专项，用以下命令按需生成。混合和近固定窗口各 4 轮，从 425101、429101 开始，每轮加 1000；成对窗口和边权反差从 433101、434101 开始；成本差异从 435101 开始，每轮加 100，共 4 轮。

```powershell
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$d = '.\bench\variants\breakout'
python -X utf8 -B "$d\field\prepare.py" pelagic
python -X utf8 -B "$d\forge\finals\profile.py" crag
python -X utf8 -B "$d\forge\islands\prepare.py" skylight
python -X utf8 -B "$d\forge\islands\contrast.py" indigo
python -X utf8 -B "$d\portrait\tide\prepare.py" vault4
```

[批测脚本](bench/compare.ps1)接受 `-Cases` 题集目录、`-Baseline` 和 `-Candidate` 两个可执行文件及新的 `-OutDir` 报告目录。[并行入口](bench/variants/breakout/eval/run.ps1)可另传 `-Workers 2`。

## 线上初测存档

点击分数查看与上一版的逐题对比。最早两版共用一张表。

| 提交 | 源码 | 初测分数 |
| --- | --- | ---: |
| [403163628](https://codeforces.com/contest/2291/submission/403163628) | [ridge1](bench/reference/ridge1.cpp) | [911.958](bench/runs/online-403163628/cases.csv) |
| [403125970](https://codeforces.com/contest/2291/submission/403125970) | [wake2](bench/reference/wake2.cpp) | [911.506](bench/runs/online-403125970/cases.csv) |
| [403120844](https://codeforces.com/contest/2291/submission/403120844) | [gull3](bench/reference/gull3.cpp) | [911.128](bench/runs/online-403120844/cases.csv) |
| [403117021](https://codeforces.com/contest/2291/submission/403117021) | [flare7](bench/reference/flare7.cpp) | [908.574](bench/runs/online-403117021/cases.csv) |
| [403108024](https://codeforces.com/contest/2291/submission/403108024) | [arc5](bench/reference/arc5.cpp) | [902.486](bench/runs/online-403108024/cases.csv) |
| [403091010](https://codeforces.com/contest/2291/submission/403091010) | [apex](bench/reference/apex.cpp) | [888.387](bench/runs/online-403091010/cases.csv) |
| [403088170](https://codeforces.com/contest/2291/submission/403088170) | [zenith](bench/reference/zenith.cpp) | [887.743](bench/runs/online-403088170/cases.csv) |
| [403047697](https://codeforces.com/contest/2291/submission/403047697) | [north](bench/reference/north.cpp) | [888.257](bench/runs/online-403047697/cases.csv) |
| [402919405](https://codeforces.com/contest/2291/submission/402919405) | [relay](bench/reference/relay.cpp) | [885.235](bench/runs/online-402919405/cases.csv) |
| [402846163](https://codeforces.com/contest/2291/submission/402846163) | [prefix1](bench/reference/prefix1.cpp) | [871.971](bench/runs/online-402846163/cases.csv) |
| [402823820](https://codeforces.com/contest/2291/submission/402823820) | [relink1](bench/reference/relink1.cpp) | [859.753](bench/runs/online-402823820/cases.csv) |
| [402718929](https://codeforces.com/contest/2291/submission/402718929) | [402718929](bench/reference/402718929.cpp) | [753.369](bench/runs/online-402823820/cases.csv) |

按 GNU++20 重建单文件提交稿并跑快速检查：

```powershell
$ErrorActionPreference = 'Stop'
.\bench\scoring\pack.ps1 -Standard gnu++20 -Tight
```

打包脚本会核对预处理后的词元。归档的 [ridge1.cpp](bench/reference/ridge1.cpp) 为 62,893 字节。
