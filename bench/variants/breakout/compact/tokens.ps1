$ErrorActionPreference = 'Stop'

# 仅将标识符、数值、字面量和运算符交给压缩器，预处理指令整行保留。
$lexer = [regex]::new(@'
(?xm)
    (?<directive> ^ [\t ]* \# [^\n]* )
  | (?<skip> \n | [^\S\n]+ | // [^\n]* | /\* (?s:.*?) \*/ )
  | (?:u8|[uUL])? (?:
        R" (?<delimiter>[^\s()\\]{0,16}) \( (?s:.*?) \) \k<delimiter> "
      | " (?: [^\n"\\] | \\ [^\n] )* "
      | ' (?: [^\n'\\] | \\ [^\n] )* '
    ) (?:[a-zA-Z_]\w*)?
  | (?:[0-9]|\.[0-9]) (?: [eEpP][+-] | [a-zA-Z_0-9.] | '[a-zA-Z_0-9] )*
  | [a-zA-Z_][a-zA-Z_0-9]*
  | %:%: | <<= | >>= | <=> | \.\.\. | ->\* | \.\* | :: | -> | \+\+ | --
  | << | >> | && | \|\| | [=!*+/%&|^<>-]= | <:(?!:(?:[^:>]|\z)) | :> | <% | %> | %:
  | [][(){};:?.,~!^*&|+%=<>-] | /(?![/*])
  | (?<bad> . )
'@, [Text.RegularExpressions.RegexOptions]::Compiled)

function Get-CppTokens([string]$Text) {
    if ($Text -match '\\[ \t]*\n') { throw '此打包器不接受反斜杠续行。' }
    $tokens = [Collections.Generic.List[string]]::new()
    foreach ($m in $lexer.Matches($Text)) {
        if ($m.Groups['skip'].Success) { continue }
        if ($m.Groups['bad'].Success) { throw "偏移 $($m.Index) 的字符不受支持：$($m.Value)" }
        $tokens.Add($m.Value.TrimStart())
    }
    return ,$tokens
}

function Assert-SameTokens($Expected, $Actual, [string]$Stage) {
    $count = [math]::Min($Expected.Count, $Actual.Count)
    for ($i = 0; $i -lt $count; ++$i) {
        if (!$Expected[$i].Equals($Actual[$i])) {
            throw "$Stage 第 $($i+1) 个词元不一致：$($Expected[$i]) → $($Actual[$i])"
        }
    }
    if ($Expected.Count -ne $Actual.Count) {
        throw "$Stage 词元数不一致：$($Expected.Count) → $($Actual.Count)"
    }
}

function Join-CppTokens($Tokens, $Names) {
    $text = [Text.StringBuilder]::new()
    $prev = ''
    $column = 0
    $parentheses = 0
    foreach ($word in $Tokens) {
        if ($word.StartsWith('#')) {
            if ($column) { [void]$text.Append("`n") }
            [void]$text.Append($word).Append("`n")
            $prev = ''
            $column = 0
            continue
        }
        $item = if ($Names.ContainsKey($word)) { $Names[$word] } else { $word }
        # 分开相邻语句，以免单行 if / for 掩盖后面的语句；保留循环头。
        $end = ($prev -eq ';' -and !$parentheses) -or ($prev -eq '}' -and $item -match '^[a-zA-Z_]')
        if ($end -or $column -ge 480) {
            [void]$text.Append("`n")
            $column = 0
        # 连写若改变第一个词元就保留间隔，另防止组成 ... 和未闭合 /*。
        } elseif ($prev -and (($prev -eq '.' -and $item -eq '.') -or
                ($prev -eq '/' -and $item.StartsWith('*')) -or
                ($prev -eq '<' -and $item.StartsWith(':')) -or
                $lexer.Match($prev + $item).Length -ne $prev.Length)) {
            [void]$text.Append(' ')
            ++$column
        }
        [void]$text.Append($item)
        if ($item -eq '(') { ++$parentheses }
        if ($item -eq ')') { --$parentheses }
        $column += $item.Length
        $prev = $item
    }
    return $text.Append("`n").ToString()
}
