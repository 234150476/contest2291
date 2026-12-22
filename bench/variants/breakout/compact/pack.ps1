$ErrorActionPreference = 'Stop'
$ultra = $args.Count -eq 3 -and $args[2] -eq '-Ultra'
$dense = $ultra -or ($args.Count -eq 3 -and $args[2] -eq '-Dense')
if (!$dense -and $args.Count -ne 2) { throw '用法：.\pack.ps1 输入.cpp 新输出.cpp [-Dense|-Ultra]' }
$sourcePath, $destination = $args[0], $args[1]
if (Test-Path -LiteralPath $destination) { throw "输出已存在：$destination" }
. "$PSScriptRoot\tokens.ps1"

# 宏在头文件之后定义。预处理阶段恢复原名，不更改作用域、成员访问或重载决议。
function Get-Abbreviations($Tokens, [int]$Minimum) {
    $allowed = @'
candidate budget position stride RefCandidate refBest rankedStarts runningPin runningOut current
currentCost state oldQuality chosen refMoveBlock side currentGain objective bestValue refRecord
expanded currentRisk edgeCount nextState dest evaluate result draw remaining randomState mixSeed
sorted scale newQuality deltaCost refStarts BeamState currentBest boundary chain cheapest greedyStarts
options forbidden nextCost delta initial width limit used nextLayer best indegree cheapestCost
currentValue leftLength predecessorMask qsum blocks price deltaGain quality refresh openGraph prefOut
legalMeasured domain deadline maskSize bestKey cheapestOnly passValue bestOrder deltaRisk outputSum
stopSA invBudget joinPrice unreachable prefPin riskWeight bestGain rightSlack indices penalty attempt
value order cost context score gain risk last mask left right color strong links active layer
'@ -split '\s+'
    $count = [Collections.Generic.Dictionary[string,int]]::new()
    foreach ($word in $Tokens) {
        if ($count.ContainsKey($word)) { ++$count[$word] }
        else { $count[$word] = 1 }
    }
    $codes = foreach ($prefix in 'z','q','v') {
        foreach ($suffix in '0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'.ToCharArray()) {
            $code = "$prefix$suffix"
            if (!$count.ContainsKey($code)) { $code }
        }
    }
    $names = [Collections.Generic.Dictionary[string,string]]::new()
    foreach ($name in $allowed) {
        # 包括每条宏定义自身的字节数，只替换确实能缩短文件的名字。
        if (!$count.ContainsKey($name) -or ($name.Length-2)*$count[$name] -lt 12+$name.Length+$Minimum) { continue }
        if ($names.Count -eq $codes.Count) { break }
        $names.Add($name, $codes[$names.Count])
    }
    return $names
}

function Get-Preprocessed([string]$Source, [string]$Standard) {
    $info = [Diagnostics.ProcessStartInfo]::new('g++')
    $info.Arguments = "-std=$Standard -E -P -Werror -x c++ -"
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardInput = $info.RedirectStandardOutput = $true
    $info.StandardInputEncoding = $info.StandardOutputEncoding = [Text.UTF8Encoding]::new($false)
    $process = [Diagnostics.Process]::Start($info)
    try {
        $output = $process.StandardOutput.ReadToEndAsync()
        $process.StandardInput.Write($Source)
        $process.StandardInput.Close()
        $process.WaitForExit()
        if ($process.ExitCode) { throw "g++ $Standard 预处理失败。" }
        return ,$output.GetAwaiter().GetResult().Replace("`r`n","`n").Split("`n")
    } finally { $process.Dispose() }
}

function Compare-Preprocessed([string]$Before, [string]$After, [string]$Standard) {
    $left = Get-Preprocessed $Before $Standard
    $right = Get-Preprocessed $After $Standard
    # 标准库头文件通常有几万行；逐行跳过相同的前缀，仅对剩下的代码分词。
    $i = 0
    while ($i -lt $left.Length -and $i -lt $right.Length -and $left[$i].Equals($right[$i])) { ++$i }
    $a = Get-CppTokens ([string]::Join("`n", $left, $i, $left.Length-$i))
    $b = Get-CppTokens ([string]::Join("`n", $right, $i, $right.Length-$i))
    Assert-SameTokens $a $b $Standard
}

$source = (Get-Content -LiteralPath $sourcePath -Raw -Encoding UTF8).Replace("`r`n","`n")
$tokens = Get-CppTokens $source
$includes = 0
for ($i = 0; $i -lt $tokens.Count; ++$i) {
    $token = $tokens[$i]
    if (!$token.StartsWith('#')) { continue }
    if ($i -eq $includes -and $token -cmatch '^#\s*include\s*<[\w./+-]+>\s*$') { ++$includes }
    elseif ($token -cnotmatch '^#\s*pragma\s+GCC\s+(?:optimize|target)\b') {
        throw "仅支持开头的系统头文件和 GCC 优化指令：$token"
    }
}
$minimum = if ($ultra) { 10 } else { 1 }
$names = Get-Abbreviations $tokens $minimum
if ($dense) {
    . "$PSScriptRoot\phrases.ps1"
    if ($ultra) { . "$PSScriptRoot\ultra.ps1" }
    Set-ShortNames $tokens $names
}
$decode = [Collections.Generic.Dictionary[string,string]]::new()
$definitions = [Collections.Generic.List[string]]::new()
foreach ($item in $names.GetEnumerator()) {
    $definitions.Add("#define $($item.Value) $($item.Key)")
    $decode.Add($item.Value, $item.Key)
}
$expansions = [Collections.Generic.Dictionary[string,object]]::new()
$standards = 'c++17','c++20'
if ($dense) {
    $encoded = Compress-Phrases $tokens $names $definitions $expansions $ultra $minimum
    $standards += 'gnu++20'
} else { $encoded = $tokens.GetRange(0, $tokens.Count) }
$encoded.InsertRange($includes, $definitions)
$packed = Join-CppTokens $encoded $names
$bytes = [Text.Encoding]::UTF8.GetByteCount($packed)
if ($bytes -gt 65535) { throw "压缩后 $bytes 字节，超过提交上限。" }
$raw = Get-CppTokens $packed
Assert-SameTokens $definitions ($raw.GetRange($includes,$definitions.Count)) '宏定义'
$raw.RemoveRange($includes,$definitions.Count)
$check = [Collections.Generic.List[string]]::new()
foreach ($word in $raw) {
    if ($expansions.ContainsKey($word)) { $check.AddRange($expansions[$word]) }
    elseif ($decode.ContainsKey($word)) { $check.Add($decode[$word]) }
    else { $check.Add($word) }
}
Assert-SameTokens $tokens $check '缩写回读'
foreach ($standard in $standards) { Compare-Preprocessed $source $packed $standard }
$packed | Out-File -LiteralPath $destination -Encoding UTF8 -NoNewline -NoClobber
Write-Host "$destination：$bytes 字节，$($definitions.Count) 个缩写，回读与 $($standards -join '、') 预处理词元一致。"
