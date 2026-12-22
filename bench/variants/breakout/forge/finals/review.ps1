param(
    [Parameter(Mandatory)][string]$Name,
    [string[]]$Primary=@('harbor','select'),[string[]]$Special=@('open','stress','boundary'),
    [string[]]$ContrastPanels=@()
)
$ErrorActionPreference = 'Stop'
$dir=(Get-Item -LiteralPath "$PSScriptRoot\..\lab\$Name").FullName
. "$PSScriptRoot\..\..\..\..\scoring\points.ps1"
. "$PSScriptRoot\..\..\eval\report.ps1"
$results = foreach ($nameOfSet in (($Primary + $Special + $ContrastPanels) | Select-Object -Unique)) {
    $rows = @(Import-Csv -LiteralPath "$dir\$nameOfSet\cases.csv" -Encoding UTF8)
    $total = Measure-Group $rows Set $nameOfSet
    $groups = @($rows | Group-Object Family | ForEach-Object { Measure-Group $_.Group Family $_.Name } |
                Sort-Object DeltaDisplayTotal -Descending)
    $top = $groups[0]
    $rest = $total.DeltaDisplayTotal - $top.DeltaDisplayTotal
    $wins = @($groups | Where-Object { $_.DeltaDisplayTotal -gt 0 }).Count
    $slices = @($rows | Group-Object { [int]([math]::Floor(([int]$_.Seed)/100)) } |
                Sort-Object Name | ForEach-Object { Measure-Group $_.Group Round $_.Name })
    $up = @($slices | Where-Object { $_.DeltaDisplayTotal -gt 0 }).Count
    $primarySet = $nameOfSet -in $Primary
    $contrastSet = $nameOfSet -in $ContrastPanels
    $stable = $true
    $legal = $total.CandidateValid -eq $rows.Count -and $total.CandidateMaxMs -le 5000
    $baselineOk = $total.BaselineValid -eq $rows.Count -and $total.BaselineMaxMs -le 5000
    if ($primarySet) {
        if ($rows.Count -ne 100 -or $slices.Count -ne 4 -or @($slices | Where-Object Cases -ne 25).Count) {
            throw "$nameOfSet 不是 4 轮各 25 题"
        }
        $stable = $total.DeltaDisplayTotal -gt 0 -and $rest -gt 0 -and $wins -ge 3 -and $up -ge 3
    }
    if ($contrastSet) {
        if ($groups.Count -ne 6 -or @($groups | Where-Object Cases -ne 4).Count) {
            throw "$nameOfSet 不是 6 个家族各 4 题"
        }
        # 专项沿用按原始分检查家族贡献的规则，避免微小改进被三位小数抹平。
        $top = $groups | Sort-Object DeltaTotal -Descending | Select-Object -First 1
        $rest = $total.DeltaTotal - $top.DeltaTotal
        $wins = @($groups | Where-Object { $_.DeltaTotal -gt 0 }).Count
        $stable = $rest -gt 0 -and $wins -ge 3
    }
    [pscustomobject]@{
        Panel=$nameOfSet; N=$total.Cases; Baseline=$total.BaselineDisplayTotal; Candidate=$total.CandidateDisplayTotal
        Delta='{0:+0.000;-0.000;0.000}' -f $total.DeltaDisplayTotal; Win=$total.Wins; Tie=$total.Ties; Loss=$total.Losses
        Top=$top.Family; Rest='{0:+0.000;-0.000;0.000}' -f $rest; Families="$wins/$($groups.Count)"
        Rounds=if ($primarySet) {"$up/4"} else {'-'}
        BaseValid=$total.BaselineValid
        Valid=$total.CandidateValid; MaxMs=[math]::Round($total.CandidateMaxMs,1)
        Accept=$baselineOk -and $legal -and $stable
    }
}
$cols = @('Panel','N','Baseline','Candidate','Delta','Win','Tie','Loss','Top','Rest','Families','Rounds','BaseValid','Valid','MaxMs','Accept')
$results | Format-Table -Property $cols -AutoSize | Out-String -Width 175
$failed = @($results | Where-Object { !$_.Accept })
if ($failed.Count) { throw "未通过的题集：$($failed.Panel -join '、')" }
