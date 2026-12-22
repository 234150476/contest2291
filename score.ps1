[CmdletBinding()]
param(
    [ValidateSet('quick', 'train', 'stress', 'holdout', 'final', 'audit', 'confirm', 'blind', 'reserve', 'boundary', 'summit', 'summitb', 'ascent', 'harbor', 'delta', 'inlet', 'passage', 'shoal', 'tidal', 'silt', 'surf', 'basin3', 'firth', 'bight', 'cape', 'dune', 'cove', 'strand')][string]$Set = 'quick',
    [string]$Candidate = (Join-Path $PSScriptRoot 'main.cpp'),
    [string]$Baseline = (Join-Path $PSScriptRoot 'bench\reference\relay.cpp'),
    [string]$CandidateReport,
    [ValidatePattern('^[A-Za-z]+$')][string]$FamilyFilter,
    [ValidateRange(1, 3600000)][int]$TimeoutMs = 5000,
    [ValidateSet('c++17','gnu++20')][string]$Standard = 'c++17'
)

$ErrorActionPreference = 'Stop'
$bench = Join-Path $PSScriptRoot 'bench'
$Set = $Set.ToLowerInvariant()
$label = "score-$Set-$(Get-Date -Format 'yyyyMMdd-HHmmss-fff')"
$build = Join-Path $bench "build\$label"
$out = Join-Path $bench "runs\$label"

function Build-Solver([string]$Source, [string]$Role) {
    $file = Get-Item -LiteralPath $Source
    if ($file.Extension -eq '.exe') { return $file.FullName }
    if ($file.Extension -ne '.cpp') { throw "请提供 .cpp 或 .exe 文件：$Source" }
    $target = Join-Path $build "$Role.exe"
    Write-Host "编译 $Role ← $($file.FullName)，-std=$Standard"
    Copy-Item -LiteralPath $file.FullName -Destination (Join-Path $build "$Role.cpp")
    & g++ -O2 "-std=$Standard" $file.FullName -o $target
    if ($LASTEXITCODE -ne 0) { throw "编译失败：$Source" }
    return $target
}

& python -B (Join-Path $bench 'suites\prepare.py') --set $Set
if ($LASTEXITCODE -ne 0) { throw "题集准备失败：$Set" }
if ($CandidateReport -and $Candidate -notlike '*.exe') { throw '复用候选答案时请指定原报告中的 -Candidate 可执行文件。' }
$replay = -not $CandidateReport -and $Set -in 'quick', 'train' -and $TimeoutMs -eq 5000 -and -not $PSBoundParameters.ContainsKey('Baseline')
if ($Candidate -like '*.cpp' -or (-not $replay -and $Baseline -like '*.cpp')) {
    New-Item -ItemType Directory -Path $build | Out-Null
}
$options = @{
    Cases = Join-Path $bench "suites\data\$Set"
    Candidate = Build-Solver $Candidate 'Candidate'
    OutDir = $out
    TimeoutMs = $TimeoutMs
}
if ($replay) {
    $options.BaselineAnswers = Join-Path $bench 'suites\relay.csv'
    Write-Host '基准：relay，复核固定答案。'
}
else {
    $options.Baseline = Build-Solver $Baseline 'Baseline'
}
if ($CandidateReport) { $options.CandidateReport = $CandidateReport }
if ($FamilyFilter) { $options.FamilyFilter = $FamilyFilter }
Write-Host "报告目录：$out"
$null = & (Join-Path $bench 'compare.ps1') @options
$summary = @(Import-Csv -LiteralPath (Join-Path $out 'summary.csv') -Encoding UTF8)
$total = $summary[-1]
$rows = @(Import-Csv -LiteralPath (Join-Path $out 'cases.csv') -Encoding UTF8)
$good = @($rows | Where-Object CandidateStatus -eq 'valid').Count
$pct = if ($total.RelativeChangePct) { '{0:+0.0000;-0.0000;0.0000}%' -f [double]$total.RelativeChangePct } else { '基准为 0' }
Write-Host ('本地 {0} · {1} 题 | 总分 {2:F3} → {3:F3}（{4:+0.000;-0.000;0.000}） | 原始分变化 {5}' -f
    $Set, $total.Cases, [double]$total.BaselineDisplayTotal, [double]$total.CandidateDisplayTotal,
    [double]$total.DeltaDisplayTotal, $pct)
Write-Host ('候选合法 {0}/{1}，胜/平/负 {2}/{3}/{4}，最慢 {5:F0} ms' -f
    $good, $total.Cases, $total.Wins, $total.Ties, $total.Losses, [double]$total.CandidateMaxMs)
foreach ($row in $rows) {
    foreach ($name in 'Baseline', 'Candidate') {
        if ($row."${name}Status" -ne 'valid') {
            Write-Host "$($row.Family)/$($row.Seed) $name $($row."${name}Status"): $($row."${name}Reason")"
        }
    }
}
Write-Host "家族对比、退步题目和耗时：$(Join-Path $out 'report.txt')"
if ($Set -eq 'boundary') {
    $both = @($rows | Where-Object { $_.BaselineStatus -eq 'valid' -and $_.CandidateStatus -eq 'valid' })
    $rescued = @($rows | Where-Object { $_.BaselineStatus -ne 'valid' -and $_.CandidateStatus -eq 'valid' })
    $lost = @($rows | Where-Object { $_.BaselineStatus -eq 'valid' -and $_.CandidateStatus -ne 'valid' })
    [decimal]$commonDelta = 0
    foreach ($row in $both) {
        $commonDelta += [decimal]::Parse($row.DeltaDisplayPoints, [Globalization.CultureInfo]::InvariantCulture)
    }
    $line = '恢复合法 {0} 题，新增失分 {1} 题，双方合法 {2} 题的显示分差 {3:+0.000;-0.000;0.000}' -f
        $rescued.Count, $lost.Count, $both.Count, $commonDelta
    Write-Host $line
    Add-Content -LiteralPath (Join-Path $out 'report.txt') -Value $line -Encoding UTF8
}
if ($Set -in 'final', 'audit', 'confirm', 'blind', 'reserve', 'summit', 'summitb', 'ascent', 'harbor', 'delta', 'inlet', 'passage', 'shoal', 'tidal', 'silt', 'surf', 'basin3', 'firth', 'bight', 'cape', 'dune', 'cove', 'strand') {
    . (Join-Path $bench 'scoring\points.ps1')
    $rounds = foreach ($group in ($rows | Group-Object { [int]$_.Seed - ([int]$_.Seed % 100) } | Sort-Object Name)) {
        $a = Get-PointTotals $group.Group BaselinePoints
        $b = Get-PointTotals $group.Group CandidatePoints
        [pscustomobject]@{
            SeedBase = $group.Name; Cases = $group.Count
            BaselineTotal = $a.Raw; CandidateTotal = $b.Raw; DeltaTotal = $b.Raw - $a.Raw
            BaselineDisplayTotal = $a.Display; CandidateDisplayTotal = $b.Display
            DeltaDisplayTotal = $b.Display - $a.Display
        }
    }
    $rounds | Export-Csv -LiteralPath (Join-Path $out 'rounds.csv') -Encoding UTF8
    $rounds | Format-Table SeedBase, Cases,
        @{ Label = 'BaselineDisplayTotal'; Expression = { '{0:F3}' -f $_.BaselineDisplayTotal }; Alignment = 'Right' },
        @{ Label = 'CandidateDisplayTotal'; Expression = { '{0:F3}' -f $_.CandidateDisplayTotal }; Alignment = 'Right' },
        @{ Label = 'DeltaDisplayTotal'; Expression = { '{0:+0.000;-0.000;0.000}' -f $_.DeltaDisplayTotal }; Alignment = 'Right' }
}
