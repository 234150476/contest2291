$ErrorActionPreference = 'Stop'

function Measure-Group($Items, $Key, $Name) {
    $a = Get-PointTotals $Items BaselinePoints
    $b = Get-PointTotals $Items CandidatePoints
    $delta = $b.Raw - $a.Raw
    $count = $Items.Count
    $wins = @($Items | Where-Object { [decimal]$_.DeltaPoints -gt 1e-9 }).Count
    $losses = @($Items | Where-Object { [decimal]$_.DeltaPoints -lt -1e-9 }).Count
    $stats = [ordered]@{
        $Key = $Name; Cases = $count
        BaselineTotal = $a.Raw; CandidateTotal = $b.Raw; DeltaTotal = $delta
        BaselineDisplayTotal = $a.Display; CandidateDisplayTotal = $b.Display
        DeltaDisplayTotal = $b.Display - $a.Display
        BaselineMeanPoints = [decimal]::Round($a.Raw / $count, 8)
        CandidateMeanPoints = [decimal]::Round($b.Raw / $count, 8)
        DeltaMeanPoints = [decimal]::Round($delta / $count, 8)
        RelativeChangePct = if ($a.Raw) { [decimal]::Round(100 * $delta / $a.Raw, 4) }
        Wins = $wins; Ties = $count - $wins - $losses; Losses = $losses
    }
    foreach ($role in 'Baseline', 'Candidate') {
        $time = $Items | Measure-Object -Property "${role}ElapsedMs" -Average -Maximum
        $valid = @($Items | Where-Object "${role}Status" -eq 'valid').Count
        $stats["${role}Valid"] = $valid
        $stats["${role}ValidPct"] = [math]::Round(100 * $valid / $count, 2)
        $stats["${role}Timeouts"] = @($Items | Where-Object "${role}Status" -eq 'timeout').Count
        $stats["${role}MeanMs"] = [math]::Round($time.Average, 3)
        $stats["${role}MaxMs"] = $time.Maximum
    }
    [pscustomobject]$stats
}

function Show-Group($Items, $Key) {
    $Items | Format-Table $Key, Cases, CandidateValid,
        @{ Label = '分差'; Expression = { '{0:+0.000;-0.000;0.000}' -f $_.DeltaDisplayTotal }; Alignment = 'Right' },
        Wins, Ties, Losses, CandidateMaxMs
}
