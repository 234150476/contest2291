$ErrorActionPreference = 'Stop'

# 线上总分按每题先保留三位小数再累加；逐题原始分保留十位小数。
function Get-DisplayPoints([decimal]$Points) {
    return [decimal]::Round($Points, 3, [MidpointRounding]::AwayFromZero)
}

function Get-PointTotals($Items, [string]$Column) {
    [decimal]$raw = 0
    [decimal]$display = 0
    foreach ($item in $Items) {
        $points = [decimal]::Parse([string]$item.$Column, [Globalization.CultureInfo]::InvariantCulture)
        $raw += $points
        $display += Get-DisplayPoints $points
    }
    return [pscustomobject]@{ Raw = $raw; Display = $display }
}
