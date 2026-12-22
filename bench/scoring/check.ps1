$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'points.ps1')
$bench = Split-Path -Parent $PSScriptRoot
$official = Join-Path $bench '..\local_scorer'
$fixtures = Join-Path $PSScriptRoot 'fixtures'
$oracle = Join-Path $bench 'variants\window_check'

function Test-Answer($Instance, $Answer, $Points, $Reason = '') {
    # 评分器拒绝答案时返回 1，其他异常不能当作判错通过。
    $PSNativeCommandUseErrorActionPreference = $false
    $lines = & (Join-Path $official 'local_scorer.exe') $Instance $Answer
    $exit = $LASTEXITCODE
    $fields = $lines | ConvertFrom-StringData -Delimiter ':'
    $expected = if ($Reason) { 'no' } else { 'yes' }
    if ($exit -ne [int][bool]$Reason -or $fields.valid -ne $expected -or
        $fields.points -cne $Points -or ($Reason -and $fields.reason -ne $Reason)) {
        throw "评分结果不符：$Instance / $Answer，退出码 $exit，$lines"
    }
}

Test-Answer "$official\sample1.in" "$official\sample1.out" '14.0714859355'
Test-Answer "$official\sample2.in" "$official\sample2.out" '0.1836316438'
Test-Answer "$fixtures\single.in" "$fixtures\single.out" '36.7879441171'
$known = @(Import-Csv -LiteralPath "$oracle\optimal.csv" -Encoding UTF8)
if ($known.Count -ne 4) { throw '缺少穷举对照题' }
foreach ($row in $known) {
    $base = Join-Path $oracle "cases\$($row.Family)\$($row.Seed)"
    Test-Answer "$base.in" "$base.witness" $row.Points
}
Write-Host '官方样例、单节点零分母、4 道穷举最优解（含成本等于预算）均通过。'

$invalid = @{
    duplicate = 'duplicate agent'
    interval = 'position interval violated'
    precedence = 'precedence constraint violated'
    budget = 'token-cost budget exceeded'
    extra = 'extra output token'
}
foreach ($name in $invalid.Keys) {
    $sample = if ($name -eq 'budget') { 'sample2' } else { 'sample1' }
    Test-Answer "$official\$sample.in" "$fixtures\$name.out" '0.0000000000' $invalid[$name]
}
Write-Host '重复、越窗、违反依赖、超预算、多余输出均按预期判为 0 分。'

$culture = [Globalization.CultureInfo]::InvariantCulture
$expectedTotals = @{
    '402718929' = @('753.3701152359', '753.369')
    '402823820' = @('859.7552093968', '859.753')
    '402846163' = @('871.9687183457', '871.971')
    '402919405' = @('885.2346219942', '885.235')
    '403047697' = @('888.2555858788', '888.257')
    '403088170' = @('887.7410957062', '887.743')
    '403091010' = @('888.3870550255', '888.387')
    '403108024' = @('902.4857085721', '902.486')
    '403117021' = @('908.5727616712', '908.574')
    '403120844' = @('911.1256564687', '911.128')
    '403125970' = @('911.5059484023', '911.506')
    '403163628' = @('911.9593955504', '911.958')
}
$history = @{}
foreach ($pair in @('402718929,402823820', '402823820,402846163', '402846163,402919405', '402919405,403047697', '403047697,403088170', '403088170,403091010', '403091010,403108024', '403108024,403117021', '403117021,403120844', '403120844,403125970', '403125970,403163628')) {
    $before, $after = $pair.Split(',')
    $rows = @(Import-Csv -LiteralPath "$bench\runs\online-$after\cases.csv" -Encoding UTF8)
    if (($rows.Test -join ',') -ne ((1..25) -join ',')) { throw "提交 $after 应包含第 1–25 题，各一次" }
    foreach ($id in $before, $after) {
        $total = Get-PointTotals $rows "Score$id"
        $expectedRaw, $expectedDisplay = $expectedTotals[$id]
        if ($total.Raw -ne [decimal]::Parse($expectedRaw, $culture) -or
            $total.Display -ne [decimal]::Parse($expectedDisplay, $culture)) {
            throw "提交 $id 的汇总结果与存档不符：$total"
        }
        $points = @($rows | ForEach-Object { [decimal]::Parse($_."Score$id", $culture) })
        if ($history.ContainsKey($id)) {
            for ($i=0; $i -lt $points.Count; $i++) {
                if ($history[$id][$i] -ne $points[$i]) { throw "提交 $id 第 $($i+1) 题在两份存档中不一致" }
            }
        }
        $history[$id] = $points
    }
    foreach ($row in $rows) {
        $newScore = [decimal]::Parse($row."Score$after", $culture)
        $oldScore = [decimal]::Parse($row."Score$before", $culture)
        $delta = [decimal]::Parse($row.DeltaPoints, $culture)
        if ($newScore - $oldScore -ne $delta -or $row."Verdict$after" -ne 'OK') {
            throw "提交 $after 第 $($row.Test) 题的分差或判定不符"
        }
    }
    Write-Host "$before → $after：原始总分 $($total.Raw)，显示总分 $($total.Display)。"
}

# 逐题择优只衡量现有输出间的互补性，不参与提交选择。
[decimal]$bestOfEach = 0
for ($i=0; $i -lt 25; $i++) {
    [decimal]$best = 0
    foreach ($scores in $history.Values) { $best = [math]::Max($best, $scores[$i]) }
    $bestOfEach += Get-DisplayPoints $best
}
Write-Host "$($history.Count) 版逐题取最高显示分合计 $bestOfEach，比 $after 多 $($bestOfEach - $total.Display)。"
