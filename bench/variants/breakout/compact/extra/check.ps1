$ErrorActionPreference = 'Stop'

function Invoke-Preprocessor([string]$Code, [string]$Standard, [switch]$ListMacros) {
    $info = [Diagnostics.ProcessStartInfo]::new('g++')
    $info.Arguments = "-std=$Standard -E -P -Werror -x c++ -"
    if ($ListMacros) { $info.Arguments += ' -dM' }
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardInput = $info.RedirectStandardOutput = $true
    $info.StandardInputEncoding = $info.StandardOutputEncoding = [Text.UTF8Encoding]::new($false)
    $process = [Diagnostics.Process]::Start($info)
    try {
        $output = $process.StandardOutput.ReadToEndAsync()
        $process.StandardInput.Write($Code)
        $process.StandardInput.Close()
        $process.WaitForExit()
        if ($process.ExitCode) { throw "g++ $Standard 预处理失败。" }
        return $output.GetAwaiter().GetResult().Replace("`r`n", "`n")
    } finally {
        $process.Dispose()
    }
}

function Assert-Expansion($SourceTokens, [string]$Packed, [int]$Includes, [int]$RuleCount) {
    $words = Get-CppTokens $Packed
    $definitions = [Collections.Generic.Dictionary[string,object]]::new([StringComparer]::Ordinal)
    $expanded = [Collections.Generic.List[string]]::new()
    for ($i = 0; $i -lt $words.Count; ++$i) {
        $word = $words[$i]
        if ($i -ge $Includes -and $i -lt $Includes + $RuleCount) {
            if ($word -cnotmatch '^#define ([a-zA-Z]{1,2}) (.+)$') { throw "宏定义格式错误：$word" }
            $name = $Matches[1]
            $parts = Get-CppTokens $Matches[2]
            $literal = [Collections.Generic.List[string]]::new()
            foreach ($part in $parts) {
                if ($definitions.ContainsKey($part)) { $literal.AddRange($definitions[$part]) }
                else { $literal.Add($part) }
            }
            $definitions.Add($name, $literal)
        } elseif ($definitions.ContainsKey($word)) {
            $expanded.AddRange($definitions[$word])
        } else { $expanded.Add($word) }
    }
    Assert-SameTokens $SourceTokens $expanded '按定义展开回读'
}

function Assert-Translation([string]$Source, [string]$Packed, [string]$Standard) {
    $original = Invoke-Preprocessor $Source $Standard
    $compact = Invoke-Preprocessor $Packed $Standard
    [PhrasePack.Grammar]::Verify($lexer, $original, $compact, $Standard)
}
