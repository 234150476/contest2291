[CmdletBinding()]
param(
    [string]$SourcePath = (Join-Path $PSScriptRoot '..\..\main.cpp'),
    [ValidateSet('c++17','gnu++20')][string]$Standard = 'c++17',
    [switch]$Extra,
    [switch]$Tight
)

$ErrorActionPreference = 'Stop'
if ($Extra -and $Tight) { throw '请只选 -Extra 或 -Tight 其中一种压缩方式。' }
$bench = Split-Path -Parent $PSScriptRoot
$root = Split-Path -Parent $bench
$source = (Get-Content -LiteralPath $SourcePath -Raw -Encoding UTF8).Replace("`r`n", "`n")
# 原始串和反斜杠续行中的行首空白可能是数据。
if ($source -match '(?m)\\\r?$|R"') { throw '源码含原始字符串或续行，需检查缩进是否影响数据。' }
$compact = [regex]::Replace($source, '(?m)^(?:    )+', {
    param($indent)
    return [string][char]9 * ($indent.Length / 4)
})
$bytes = [Text.Encoding]::UTF8.GetByteCount($compact)
if ($bytes -gt 65535) {
    # 仅在超限时移除独立的行注释，保留行内注释、预处理指令和字符串。
    if ($source.Contains('/*')) { throw '源码含块注释，需检查行注释是否可以单独移除。' }
    $compact = [regex]::Replace($compact, '(?m)^[ \t]*//[^\r\n]*(?:\r?\n|$)', '')
    $bytes = [Text.Encoding]::UTF8.GetByteCount($compact)
}
if ($bytes -gt 65535) {
    $compact = [regex]::Replace($compact, '(?m)^[ \t]+', '')
    $bytes = [Text.Encoding]::UTF8.GetByteCount($compact)
}
$folder = Join-Path $bench ('build\submit-' + (Get-Date -Format 'yyyyMMdd-HHmmss-fff'))
New-Item -ItemType Directory -Path $folder | Out-Null
$file = Join-Path $folder 'submit.cpp'
$exe = Join-Path $folder 'submit.exe'
if ($Tight) {
    & "$bench\variants\breakout\compact\tight\pack.ps1" $SourcePath $file
} elseif ($Extra) {
    & "$bench\variants\breakout\compact\extra\pack.ps1" $SourcePath $file
} elseif ($bytes -gt 65535) {
    & "$bench\variants\breakout\compact\pack.ps1" $SourcePath $file -Ultra
} else {
    $compact | Out-File -LiteralPath $file -NoClobber -Encoding UTF8 -NoNewline
    Write-Host "提交文件：$file（$($compact.Length) 字符，$bytes 字节）"
}
& g++ -O2 "-std=$Standard" -Wall -Wextra $file -o $exe
if ($LASTEXITCODE -ne 0) { throw '提交文件编译失败。' }
& (Join-Path $root 'score.ps1') -Set quick -Candidate $exe
