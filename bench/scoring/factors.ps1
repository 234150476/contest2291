[CmdletBinding()]
param([Parameter(Mandatory)][string]$Report)

$ErrorActionPreference = 'Stop'
$culture = [Globalization.CultureInfo]::InvariantCulture
$dir = (Get-Item -LiteralPath $Report).FullName
$rows = @(Import-Csv -LiteralPath "$dir\cases.csv" -Encoding UTF8)
if (!$rows.Count) { throw '报告没有逐题记录。' }

# 三项相乘时，固定一项的增量，平均另两项在六种替换顺序中的取值。
function Get-Effect($Change, $X0, $X1, $Y0, $Y1) {
    $Change * (2 * $X0 * $Y0 + $X0 * $Y1 + $X1 * $Y0 + 2 * $X1 * $Y1) / 6
}

function Get-Factors($Row, $Role, $Quality, $Upper) {
    $gain = [double]::Parse($Row."${Role}Gain", $culture)
    $risk = [double]::Parse($Row."${Role}Risk", $culture)
    $cost = [long]$Row."${Role}Cost"
    $q = if ($Upper -eq 0) { 100.0 } else { 100.0 * ($Quality + $gain) / $Upper }
    $c = [math]::Exp(-$cost / [double]$Row.Budget)
    $e = [math]::Exp(-0.002 * $risk)
    $points = [double]::Parse($Row."${Role}Points", $culture)
    if ([math]::Abs($q * $c * $e - $points) -gt 1e-8) {
        throw "评分明细与官方分数不符：$($Row.Seed) / $Role"
    }
    [pscustomobject]@{ Q = $q; C = $c; E = $e }
}

function Measure-Effects($Items, $Name) {
    $result = [ordered]@{ Family = $Name; Cases = $Items.Count }
    foreach ($key in 'Gain', 'Cost', 'Risk', 'Validity', 'Delta') {
        $result[$key] = [math]::Round(($Items | Measure-Object $key -Sum).Sum, 6)
    }
    [pscustomobject]$result
}

$header = Get-Content -LiteralPath "$dir\report.txt" -TotalCount 2 -Encoding UTF8
if ($header[1] -notmatch '^题集：(.+)$') { throw '报告缺少题集路径。' }
$cases = (Get-Item -LiteralPath $Matches[1]).FullName
$effects = foreach ($row in $rows) {
    $delta = [double]::Parse($row.CandidatePoints, $culture) - [double]::Parse($row.BaselinePoints, $culture)
    $part = [ordered]@{ Family = $row.Family; Gain = 0.0; Cost = 0.0; Risk = 0.0; Validity = 0.0; Delta = $delta }
    if ($row.BaselineStatus -ne 'valid' -or $row.CandidateStatus -ne 'valid') {
        $part.Validity = $delta
    } else {
        if ($row.Family -notmatch '^[a-zA-Z]+$' -or $row.Seed -notmatch '^\d+$') { throw '题号格式有误。' }
        $file = Join-Path $cases "$($row.Family)\$($row.Seed).in"
        $n = [int]$row.N
        $lines = Get-Content -LiteralPath $file -TotalCount ($n + 1) -Encoding UTF8
        $fields = $lines[0].Trim() -split '\s+'
        if ([int]$fields[0] -ne $n -or [long]$fields[2] -ne [long]$row.Budget) { throw "输入与报告不符：$file" }
        $quality = 0.0
        for ($i = 1; $i -le $n; $i++) {
            $quality += [double]::Parse(($lines[$i].Trim() -split '\s+', 2)[0], $culture)
        }
        $upper = $quality + 100.0 * ($n - 1)
        $a = Get-Factors $row Baseline $quality $upper
        $b = Get-Factors $row Candidate $quality $upper
        $part.Gain = Get-Effect ($b.Q - $a.Q) $a.C $b.C $a.E $b.E
        $part.Cost = Get-Effect ($b.C - $a.C) $a.Q $b.Q $a.E $b.E
        $part.Risk = Get-Effect ($b.E - $a.E) $a.Q $b.Q $a.C $b.C
        if ([math]::Abs($part.Gain + $part.Cost + $part.Risk - $delta) -gt 1e-8) {
            throw "分项合计与原始分差不符：$($row.Seed)"
        }
    }
    [pscustomobject]$part
}
foreach ($family in $effects | Group-Object Family | Sort-Object Name) {
    Measure-Effects $family.Group $family.Name
}
Measure-Effects @($effects) 'TOTAL'
