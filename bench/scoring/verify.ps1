[CmdletBinding()]
param(
    [Parameter(Mandatory)][string[]]$Reports,
    [Parameter(Mandatory)][string]$Candidate
)
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot\points.ps1"
$culture = [Globalization.CultureInfo]::InvariantCulture
$program = (Get-Item -LiteralPath $Candidate).FullName
$seen = @{}

function Read-Number([string]$Text) {
    [decimal]::Parse($Text, $culture)
}

function Test-ScoredAnswer($Row, [string]$Role, [string]$Folder) {
    $stem = Join-Path $Folder "$($Row.Family)\$($Row.Family)-$($Row.Seed)-$Role"
    if (!(Test-Path -LiteralPath "$stem.out" -PathType Leaf)) { throw "缺少排列：$stem" }
    $raw = Get-Content -LiteralPath "$stem.score.txt" -Raw -Encoding UTF8
    $points = [regex]::Match($raw, '(?m)^points:\s*(\d+\.\d{10})\s*$')
    $legal = [regex]::Match($raw, '(?m)^valid:\s*(yes|no)\s*$')
    if (!$points.Success -or !$legal.Success) { throw "评分原文格式错误：$stem" }
    $score = Read-Number $points.Groups[1].Value
    $valid = $legal.Groups[1].Value -eq 'yes'
    $accepted = $Row."${Role}Status" -eq 'valid'
    if ($valid -ne ($Row."${Role}ScorerValid" -eq 'True') -or
        $score -ne (Read-Number $Row."${Role}ScorerPoints") -or ($accepted -and !$valid)) {
        throw "评分器与记录不符：$stem"
    }
    $effective = if ($accepted) { $score } else { [decimal]0 }
    if ((Read-Number $Row."${Role}Points") -ne $effective -or
        (Read-Number $Row."${Role}DisplayPoints") -ne (Get-DisplayPoints $effective)) {
        throw "有效得分不符：$stem"
    }
}

function Measure-Batch($Items, [string]$Name) {
    $a = Get-PointTotals $Items BaselinePoints
    $b = Get-PointTotals $Items CandidatePoints
    $valid = @($Items | Where-Object CandidateStatus -eq 'valid').Count
    [pscustomobject]@{
        Name = $Name
        Cases = @($Items).Count
        Valid = $valid
        Baseline = $a.Display
        Candidate = $b.Display
        Delta = $b.Display - $a.Display
        MaxMs = ($Items | Measure-Object CandidateElapsedMs -Maximum).Maximum
    }
}

$rows = foreach ($report in $Reports) {
    $dir = (Get-Item -LiteralPath $report).FullName
    $header = Get-Content -LiteralPath "$dir\report.txt" -Encoding UTF8 -TotalCount 7
    if ($header -notcontains "候选：$program") { throw "候选路径不符：$dir" }
    $ref = @($header | Where-Object { $_.StartsWith('基准：') })
    if ($ref.Count -ne 1) { throw "缺少基准：$dir" }
    $table = @(Import-Csv -LiteralPath "$dir\cases.csv" -Encoding UTF8)
    $summary = @(Import-Csv -LiteralPath "$dir\summary.csv" -Encoding UTF8)[-1]
    $stats = Measure-Batch $table $dir
    if ($summary.Family -ne 'TOTAL' -or [int]$summary.Cases -ne $stats.Cases -or
        (Read-Number $summary.BaselineDisplayTotal) -ne $stats.Baseline -or
        (Read-Number $summary.CandidateDisplayTotal) -ne $stats.Candidate -or
        (Read-Number $summary.DeltaDisplayTotal) -ne $stats.Delta) {
        throw "汇总不符：$dir"
    }
    $roundFile = Join-Path $dir 'rounds.csv'
    if (Test-Path -LiteralPath $roundFile) {
        $recorded = @(Import-Csv -LiteralPath $roundFile -Encoding UTF8)
        $groups = @($table | Group-Object { [int]$_.Seed - [int]$_.Seed % 100 })
        if ($groups.Count -ne $recorded.Count) { throw "轮数不符：$dir" }
        foreach ($g in $groups) {
            $pair = @($recorded | Where-Object SeedBase -eq $g.Name)
            $check = Measure-Batch $g.Group $g.Name
            if ($pair.Count -ne 1 -or [int]$pair[0].Cases -ne $check.Cases -or
                (Read-Number $pair[0].BaselineDisplayTotal) -ne $check.Baseline -or
                (Read-Number $pair[0].CandidateDisplayTotal) -ne $check.Candidate -or
                (Read-Number $pair[0].DeltaDisplayTotal) -ne $check.Delta) {
                throw "分轮记录不符：$dir / $($g.Name)"
            }
        }
    }
    foreach ($item in $table) {
        $seed = [int]$item.Seed
        if ($seen.ContainsKey($seed)) { throw "种子重复：$seed" }
        $seen[$seed] = $true
        if ($item.Family -notmatch '^[a-zA-Z]+$' -or $item.Seed -notmatch '^[0-9]+$') {
            throw "无效题号：$($item.Seed)"
        }
        foreach ($role in 'Candidate', 'Baseline') { Test-ScoredAnswer $item $role $dir }
        $delta = (Read-Number $item.CandidateDisplayPoints) - (Read-Number $item.BaselineDisplayPoints)
        if ($delta -ne (Read-Number $item.DeltaDisplayPoints)) { throw "分差不符：$seed" }
        $item
    }
}
if (!$seen.Count) { throw '没有可检查的题目' }
$rounds = foreach ($g in $rows | Group-Object { [int]$_.Seed - [int]$_.Seed % 100 } | Sort-Object Name) {
    Measure-Batch $g.Group $g.Name
}
$families = foreach ($g in $rows | Group-Object Family | Sort-Object Name) {
    Measure-Batch $g.Group $g.Name
}
$rounds
$families
Measure-Batch $rows 'TOTAL'
