$ErrorActionPreference = 'Stop'
if ($args.Count -ne 2) { throw '用法：.\pack.ps1 输入.cpp 新输出.cpp' }
$sourcePath, $destination = $args
if (Test-Path -LiteralPath $destination) { throw "输出已存在：$destination" }
. "$PSScriptRoot\..\tokens.ps1"
. "$PSScriptRoot\check.ps1"
if (-not ('PhrasePack.Grammar' -as [type])) {
    $grammar = Get-Content -LiteralPath "$PSScriptRoot\Grammar.cs" -Encoding UTF8 -Raw
    $render = Get-Content -LiteralPath "$PSScriptRoot\Render.cs" -Encoding UTF8 -Raw
    Add-Type -TypeDefinition ($grammar + "`n" + $render) -Language CSharp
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
$header = ($tokens.GetRange(0, $includes) -join "`n") + "`n"
foreach ($std in $standards) {
    $list = Invoke-Preprocessor $header $std -ListMacros
    foreach ($m in [regex]::Matches($list, '(?m)^#define ([a-zA-Z]{1,2})\b')) {
        [void]$reserved.Add($m.Groups[1].Value)
    }
}
$packer = [PhrasePack.Grammar]::new($lexer, $tokens, $reserved)
$packed = $packer.Pack($includes)
$bytes = [Text.Encoding]::UTF8.GetByteCount($packed)
if ($bytes -gt 65535) { throw "压缩后 $bytes 字节，超过提交上限。" }
Assert-Expansion $tokens $packed $includes $packer.Count
foreach ($std in $standards) { Assert-Translation $source $packed $std }
$packed | Out-File -LiteralPath $destination -Encoding UTF8 -NoNewline -NoClobber
Write-Host "$destination：$bytes 字节，$($packer.Count) 个短语，展开回读及 $($standards -join '、') 预处理词元一致。"
