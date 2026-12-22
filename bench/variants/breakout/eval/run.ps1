#Requires -Version 7.0
<#
.EXAMPLE
在 contest2291 下，先准备 quick 题集，再与已经编译的基准程序同题实跑：
python -B .\bench\suites\prepare.py --set quick
.\bench\variants\breakout\eval\run.ps1 -Cases .\bench\suites\data\quick -Baseline $baselineExe -Candidate .\main.exe -Workers 2
.DESCRIPTION
题集采用 <家族>/<种子>.in 和同名 .witness；种子按整百分轮。默认在此脚本旁的 runs 下新建报告目录。
同卷用硬链接共享题目和 witness；请保持输入不变。机器忙时用 -Workers 1 留出更多 CPU 时间给单次搜索。
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Cases,
    [Parameter(Mandatory)][string]$Baseline,
    [Parameter(Mandatory)][string]$Candidate,
    [ValidateRange(1, 6)][int]$Workers = 4,
    [ValidateRange(1, 3600000)][int]$TimeoutMs = 5000,
    [string]$OutDir = "$PSScriptRoot\runs\$(Get-Date -Format 'yyyyMMdd-HHmmss-fff')"
)

$ErrorActionPreference = 'Stop'
$bench = (Get-Item -LiteralPath "$PSScriptRoot\..\..\..").FullName
. "$bench\scoring\points.ps1"
. "$PSScriptRoot\report.ps1"
$suite = (Get-Item -LiteralPath $Cases).FullName
$base = (Get-Item -LiteralPath $Baseline).FullName
$exe = (Get-Item -LiteralPath $Candidate).FullName
$out = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutDir)
foreach ($program in $base, $exe) {
    if ($program -notlike '*.exe' -or !(Test-Path -LiteralPath $program -PathType Leaf)) {
        throw "需要已编译的 .exe 文件：$program"
    }
}
if (Test-Path -LiteralPath $out) { throw "报告目录已存在：$out" }
if ($out.StartsWith($suite.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) {
    throw '报告目录不能放在题集内，避免下次把分路输入当成新题。'
}

# 大题优先。每个空闲工作线程领取下一对，不将耗时相近的家族固定在同一路。
$inputs = @(Get-ChildItem -LiteralPath $suite -Recurse -File -Filter '*.in' |
    Sort-Object @{ Expression = 'Length'; Descending = $true }, FullName)
if (!$inputs.Count) { throw "找不到 <家族>/<种子>.in：$suite" }
$seeds = [Collections.Generic.HashSet[int]]::new()
$keys = [Collections.Generic.HashSet[string]]::new()
foreach ($file in $inputs) {
    $id = [IO.Path]::GetRelativePath($suite, $file.FullName).Replace('\', '/')
    if ($id -notmatch '^[A-Za-z]+/[0-9]+\.in$') { throw "题目路径不符合 compare.ps1 格式：$id" }
    $witness = [IO.Path]::ChangeExtension($file.FullName, '.witness')
    if (!(Test-Path -LiteralPath $witness -PathType Leaf)) { throw "缺少 witness：$id" }
    [void]$seeds.Add([int]$file.BaseName)
    if (!$keys.Add("$($file.Directory.Name)/$([int]$file.BaseName)")) { throw "家族内种子重复：$id" }
}

$workers = [math]::Min($Workers, $inputs.Count)
$cpu = Get-CimInstance Win32_Processor -Property NumberOfCores, LoadPercentage
$cores = ($cpu | Measure-Object NumberOfCores -Sum).Sum
$load = ($cpu | Measure-Object LoadPercentage -Average).Average
$logical = [Environment]::ProcessorCount
$machine = "$cores 个物理核，$logical 个逻辑核，开跑前 CPU 负载 $load%"
if ($workers -gt $cores -or ($load + 100 * $workers / $logical) -gt 90) {
    Write-Warning "$machine。墙钟限时会受争用影响，若出现超时或微小分差，请降低 -Workers 复测。"
}
$crossVolume = [IO.Path]::GetPathRoot($suite) -ne [IO.Path]::GetPathRoot($out)
if ($crossVolume) { Write-Warning '输入和报告跨卷，将逐题复制输入和 witness；同卷运行可改用硬链接。' }
$timer = [Diagnostics.Stopwatch]::StartNew()
$null = New-Item -ItemType Directory -Path $out
Write-Host "$($inputs.Count) 题，$workers 路，$machine。报告目录：$out"

# 旧 scale 题集在不同家族复用种子；verify.ps1 对同一批报告要求种子全局唯一。
$verifyPairs = $seeds.Count -ne $inputs.Count
$stop = [Threading.CancellationTokenSource]::new()
$done = 0
try {
    $rows = @($inputs | ForEach-Object -Parallel {
        $ErrorActionPreference = 'Stop'
        $cancel = $using:stop
        if ($cancel.IsCancellationRequested) { return }
        try {
            $file = $_
            $family = $file.Directory.Name
            $seed = $file.BaseName
            $task = Join-Path $using:out "pairs\$family\$seed"
            $folder = "$task\inputs\$family"
            [void][IO.Directory]::CreateDirectory($folder)
            foreach ($ext in 'in', 'witness') {
                $src = [IO.Path]::ChangeExtension($file.FullName, $ext)
                $dest = "$folder\$seed.$ext"
                if ($using:crossVolume) { [IO.File]::Copy($src, $dest, $false) }
                else { $null = New-Item -ItemType HardLink -Path $dest -Target $src }
            }
            $options = @{
                Cases = "$task\inputs"; OutDir = "$task\score"; TimeoutMs = $using:TimeoutMs
                Baseline = $using:base; Candidate = $using:exe
            }
            $null = & "$using:bench\compare.ps1" @options -InformationAction Ignore
            if ($using:verifyPairs) {
                $null = & "$using:bench\scoring\verify.ps1" -Reports "$task\score" -Candidate $using:exe
            }
            $dir = Join-Path $using:out $family
            [void][IO.Directory]::CreateDirectory($dir)
            foreach ($role in 'Baseline', 'Candidate') {
                foreach ($suffix in 'out', 'score.txt', 'stderr.txt') {
                    $name = "$family-$seed-$role.$suffix"
                    $null = New-Item -ItemType HardLink -Path "$dir\$name" -Target "$task\score\$family\$name"
                }
            }
            Import-Csv -LiteralPath "$task\score\cases.csv" -Encoding UTF8
        } catch {
            $cancel.Cancel()
            throw
        }
    } -ThrottleLimit $workers | ForEach-Object {
        $done++
        Write-Host ('[{0}/{1}] {2}/{3}  {4:F3} → {5:F3}  {6}/{7}  {8:F0} ms' -f
            $done, $inputs.Count, $_.Family, $_.Seed, [decimal]$_.BaselineDisplayPoints,
            [decimal]$_.CandidateDisplayPoints, $_.BaselineStatus, $_.CandidateStatus, [double]$_.CandidateElapsedMs)
        $_
    })
} finally {
    $stop.Dispose()
}
foreach ($row in $rows) {
    if (!$keys.Remove("$($row.Family)/$([int]$row.Seed)")) { throw "汇总中出现重复或计划外的题目：$($row.Seed)" }
}
if ($keys.Count) { throw "批测缺少 $($keys.Count) 题：$($keys -join ', ')" }
$rows = @($rows | Sort-Object Family, { [int]$_.Seed })
$rows | Export-Csv -LiteralPath "$out\cases.csv" -Encoding UTF8 -NoClobber
$summary = @(
    foreach ($g in $rows | Group-Object Family) { Measure-Group $g.Group Family $g.Name }
    Measure-Group $rows Family TOTAL
)
$rounds = foreach ($g in $rows | Group-Object { [int]$_.Seed - [int]$_.Seed % 100 } | Sort-Object { [int]$_.Name }) {
    Measure-Group $g.Group SeedBase $g.Name
}
$summary | Export-Csv -LiteralPath "$out\summary.csv" -Encoding UTF8 -NoClobber
$rounds | Export-Csv -LiteralPath "$out\rounds.csv" -Encoding UTF8 -NoClobber
$total = $summary[-1]
$report = @(
    "题集：$suite"
    "基准：$base"
    "候选：$exe"
    "每题 $TimeoutMs ms，$workers 路并行，同题先基准后候选，超时、异常退出和无效答案计 0 分。"
    'ElapsedMs 为子进程创建到退出的墙钟时间；RunnerElapsedMs 包含启动和收齐输出，不参与计分。'
    "$machine，批测耗时 $([math]::Round($timer.Elapsed.TotalSeconds, 1)) s。"
    '显示总分 {0:F3} → {1:F3}，分差 {2:+0.000;-0.000;0.000}' -f $total.BaselineDisplayTotal, $total.CandidateDisplayTotal, $total.DeltaDisplayTotal
    "原始总分 $($total.BaselineTotal) → $($total.CandidateTotal)，分差 $($total.DeltaTotal)"
    "合法 $($total.BaselineValid) → $($total.CandidateValid) / $($total.Cases)，胜平负 $($total.Wins)/$($total.Ties)/$($total.Losses)"
    "超时 $($total.BaselineTimeouts) → $($total.CandidateTimeouts)，最慢 $($total.BaselineMaxMs) → $($total.CandidateMaxMs) ms"
    if ($verifyPairs) { '跨家族共用种子，分别核验 pairs/<家族>/<种子>/score 下的官方原文。' }
    foreach ($row in $rows) {
        foreach ($role in 'Baseline', 'Candidate') {
            $status = $row."${role}Status"
            if ($status -ne 'valid') {
                "$($row.Family)/$($row.Seed) $role $status — $($row."${role}Reason")"
            }
        }
    }
)
$report | Out-File -LiteralPath "$out\report.txt" -Encoding UTF8 -NoClobber
if (!$verifyPairs) { $null = & "$bench\scoring\verify.ps1" -Reports $out -Candidate $exe }
$report
Show-Group $rounds SeedBase
Show-Group $summary Family
Write-Host "评分原文复核通过：$out"
