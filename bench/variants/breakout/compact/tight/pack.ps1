$ErrorActionPreference = 'Stop'
if ($args.Count -ne 2) { throw '用法：.\pack.ps1 输入.cpp 新输出.cpp' }
$sourcePath, $destination = $args
if (Test-Path -LiteralPath $destination) { throw "输出已存在：$destination" }
$extra = "$PSScriptRoot\..\extra"
. "$PSScriptRoot\..\tokens.ps1"
. "$extra\check.ps1"
if (-not ('PhrasePack.Grammar' -as [type])) {
    $grammar = Get-Content -LiteralPath "$extra\Grammar.cs" -Encoding UTF8 -Raw
    $render = Get-Content -LiteralPath "$extra\Render.cs" -Encoding UTF8 -Raw
    Add-Type -TypeDefinition ($grammar + "`n" + $render) -Language CSharp
}
if (-not ('TightPack.Headers' -as [type])) {
    Add-Type -TypeDefinition (Get-Content -LiteralPath "$PSScriptRoot\Headers.cs" -Encoding UTF8 -Raw)
    Add-Type -TypeDefinition (Get-Content -LiteralPath "$PSScriptRoot\Layout.cs" -Encoding UTF8 -Raw)
}

$source = (Get-Content -LiteralPath $sourcePath -Encoding UTF8 -Raw).Replace("`r`n", "`n")
$tokens = Get-CppTokens $source
$includes = 0
for ($i = 0; $i -lt $tokens.Count; ++$i) {
    $item = $tokens[$i]
    if (-not $item.StartsWith('#')) { continue }
    if ($i -eq $includes -and $item -cmatch '^#\s*include\s*<[\w./+-]+>\s*$') { ++$includes }
    elseif ($item -cnotmatch '^#\s*pragma\s+GCC\s+(?:optimize|target)\b') {
        throw "仅支持开头的系统头文件及 GCC 优化指令：$item"
    }
}

$standards = 'c++17','c++20','gnu++20'
$reserved = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
$header = if ($includes) { ($tokens.GetRange(0, $includes) -join "`n") + "`n" } else { '' }
foreach ($std in $standards) {
    $list = Invoke-Preprocessor $header $std -ListMacros
    foreach ($m in [regex]::Matches($list, '(?m)^#define ([a-zA-Z]{1,2})\b')) {
        [void]$reserved.Add($m.Groups[1].Value)
    }
}

$loops = [TightPack.Headers]::new($lexer, $tokens, $reserved)
$packer = [PhrasePack.Grammar]::new($lexer, $loops.Words, $reserved)
$plain = [TightPack.Layout]::Fold($packer.Pack($includes), $loops.Definitions, 128)
Assert-Expansion $loops.Words $plain $includes $packer.Count
$packed = $plain.Insert($header.Length, $loops.Definitions)
$bytes = [Text.Encoding]::UTF8.GetByteCount($packed)
if ($bytes -gt 65535) { throw "压缩后 $bytes 字节，超过提交上限。" }
foreach ($std in $standards) { Assert-Translation $source $packed $std }
$packed | Out-File -LiteralPath $destination -Encoding UTF8 -NoNewline -NoClobber
Write-Host "$destination：$bytes 字节，回读与 $($standards -join '、') 预处理词元一致。"
