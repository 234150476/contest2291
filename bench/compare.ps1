[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Cases,
    [Parameter(Mandatory, ParameterSetName = 'Live')][string]$Baseline,
    [Parameter(Mandatory, ParameterSetName = 'Replay')][string]$BaselineAnswers,
    [Parameter(Mandatory = $true)][string]$Candidate,
    [Parameter(Mandatory = $true)][string]$OutDir,
    [Parameter(ParameterSetName = 'Live')][string]$CandidateReport,
    [ValidateRange(1, 3600000)][int]$TimeoutMs = 5000,
    [ValidatePattern('^[A-Za-z]+$')][string]$FamilyFilter
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'scoring\points.ps1')

function Get-ResolvedPath([string]$Path) {
    return $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Path)
}

function Get-RemainingMs([datetime]$DeadlineUtc) {
    # 等待只接受整数毫秒。向上取整避免提前中断，退出后再按实际时间判定。
    [math]::Max(0, [int][math]::Ceiling(($DeadlineUtc - [datetime]::UtcNow).TotalMilliseconds))
}

function Invoke-CapturedProcess(
    [string]$Exe,
    [string[]]$Arguments,
    [byte[]]$InputBytes,
    [int]$LimitMs,
    [string]$AnswerPath
) {
    $info = [System.Diagnostics.ProcessStartInfo]::new()
    $info.FileName = $Exe
    $info.UseShellExecute = $false
    $info.RedirectStandardInput = $null -ne $InputBytes
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.CreateNoWindow = $true
    $info.StandardOutputEncoding = [System.Text.UTF8Encoding]::new($false)
    $info.StandardErrorEncoding = [System.Text.UTF8Encoding]::new($false)
    foreach ($argument in $Arguments) { [void]$info.ArgumentList.Add($argument) }

    $process = [System.Diagnostics.Process]::new()
    $process.StartInfo = $info
    # 原样交给评分器，不能在解码时去掉 BOM 或替换输出字节。
    $answer = if ($AnswerPath) { [IO.File]::Open($AnswerPath, [IO.FileMode]::CreateNew) }
    try {
        $timer = [System.Diagnostics.Stopwatch]::StartNew()
        try { [void]$process.Start() }
        catch {
            return [pscustomobject]@{
                Started = $false; TimedOut = $false; ExitCode = $null
                ElapsedMs = $null; RunnerElapsedMs = [math]::Round($timer.Elapsed.TotalMilliseconds, 3)
                Stdout = ''; Stderr = ''; StartError = $_.Exception.Message
            }
        }
        $startedAt = $process.StartTime.ToUniversalTime()
        $deadline = $startedAt.AddMilliseconds($LimitMs)
        if ($answer) { $stdoutTask = $process.StandardOutput.BaseStream.CopyToAsync($answer) }
        else { $stdoutTask = $process.StandardOutput.ReadToEndAsync() }
        $stderrTask = $process.StandardError.ReadToEndAsync()
        # 大实例可能写满管道；写入与等待退出共用同一份时限。
        if ($null -ne $InputBytes) {
            $stdin = $process.StandardInput.BaseStream
            $write = $stdin.WriteAsync($InputBytes, 0, $InputBytes.Length)
            if ($write.AsyncWaitHandle.WaitOne((Get-RemainingMs $deadline))) {
                # 程序可以提前关闭输入，仍按退出码与实际答案判分。
                try { $null = $write.GetAwaiter().GetResult() } catch [IO.IOException] {}
                $stdin.Close()
            }
        }
        $waitTimedOut = -not $process.WaitForExit((Get-RemainingMs $deadline))
        if ($waitTimedOut) {
            if (!$process.HasExited) { $process.Kill($true) }
            $process.WaitForExit()
        }
        # 父进程恢复调度时子进程可能已退出，此时 WaitForExit(0) 也会成功。
        # 用系统记录的退出时刻复判，收集输出等开销只计在 RunnerElapsedMs 中。
        $exitedAt = $process.ExitTime.ToUniversalTime()
        $output = $stdoutTask.GetAwaiter().GetResult()
        $stderr = $stderrTask.GetAwaiter().GetResult()
        $timer.Stop()
        return [pscustomobject]@{
            Started = $true; ExitCode = $process.ExitCode; WaitTimedOut = $waitTimedOut
            TimedOut = $waitTimedOut -or $exitedAt -gt $deadline
            ElapsedMs = ($exitedAt - $startedAt).TotalMilliseconds
            RunnerElapsedMs = [math]::Round($timer.Elapsed.TotalMilliseconds, 3)
            Stdout = $output; Stderr = $stderr; StartError = ''
        }
    }
    finally {
        if ($answer) { $answer.Dispose() }
        $process.Dispose()
    }
}

function Save-Utf8([string]$Path, [string]$Text) {
    [System.IO.File]::WriteAllText($Path, $Text, [System.Text.UTF8Encoding]::new($false))
}

function Invoke-OfficialScore([string]$Scorer, [string]$Instance, [string]$Answer) {
    $result = Invoke-CapturedProcess $Scorer @($Instance, $Answer) $null 30000
    if (-not $result.Started) { throw "评分器无法启动：$($result.StartError)" }
    if ($result.TimedOut) { throw "评分器运行超过 30000 ms：$Instance" }
    $validMatch = [regex]::Match($result.Stdout, '(?m)^valid: (yes|no)\s*$')
    if (-not $validMatch.Success) {
        throw "评分器输出缺少 valid 字段：$Instance`n$($result.Stdout)`n$($result.Stderr)"
    }
    $pointMatch = [regex]::Match($result.Stdout, '(?m)^points: (\d+\.\d{10})\s*$')
    if (-not $pointMatch.Success) {
        throw "评分器输出缺少 points 字段：$Instance`n$($result.Stdout)`n$($result.Stderr)"
    }
    $isValid = $validMatch.Groups[1].Value -eq 'yes'
    if (($isValid -and $result.ExitCode -ne 0) -or (-not $isValid -and $result.ExitCode -ne 1)) {
        throw "评分器退出码与 valid 结果不符（$($result.ExitCode)）：$Instance"
    }
    $reason = ''
    if ($result.Stdout -match '(?m)^reason: (.*)$') { $reason = $Matches[1].Trim() }
    $cost = $budget = $gain = $risk = $null
    if ($isValid) {
        if ($result.Stdout -notmatch '(?m)^cost: (\d+) / (\d+)\s+gain: (\d+\.\d+)\s+risk: (\d+\.\d+)\s*$') {
            throw "评分器输出缺少成本、增益或风险：$Instance"
        }
        $cost = [long]$Matches[1]; $budget = [long]$Matches[2]
        $gain = [decimal]::Parse($Matches[3], [Globalization.CultureInfo]::InvariantCulture)
        $risk = [decimal]::Parse($Matches[4], [Globalization.CultureInfo]::InvariantCulture)
    }
    return [pscustomobject]@{
        Valid = $isValid
        Points = [decimal]::Parse($pointMatch.Groups[1].Value, [Globalization.CultureInfo]::InvariantCulture)
        Cost = $cost; Budget = $budget; Gain = $gain; Risk = $risk
        Reason = $reason
        Output = $result.Stdout
    }
}

$casesPath = Get-ResolvedPath $Cases
$replay = $PSCmdlet.ParameterSetName -eq 'Replay'
$baselinePath = if ($replay) { Get-ResolvedPath $BaselineAnswers } else { Get-ResolvedPath $Baseline }
$candidatePath = Get-ResolvedPath $Candidate
$outPath = Get-ResolvedPath $OutDir
$scorerPath = Get-ResolvedPath (Join-Path $PSScriptRoot '..\local_scorer\local_scorer.exe')
foreach ($required in @($casesPath, $baselinePath, $candidatePath, $scorerPath)) {
    if (-not (Test-Path -LiteralPath $required)) { throw "路径不存在：$required" }
}
if (-not (Test-Path -LiteralPath $casesPath -PathType Container)) { throw "Cases 必须是目录：$casesPath" }
if (-not (Test-Path -LiteralPath $baselinePath -PathType Leaf)) { throw "基准文件不存在：$baselinePath" }
if (-not (Test-Path -LiteralPath $candidatePath -PathType Leaf)) { throw "候选程序不是文件：$candidatePath" }
if (-not (Test-Path -LiteralPath $scorerPath -PathType Leaf)) { throw "官方评分器不是文件：$scorerPath" }
if (Test-Path -LiteralPath $outPath) { throw "OutDir 已存在，拒绝覆盖：$outPath" }

$casesList = [System.Collections.Generic.List[object]]::new()
foreach ($inputFile in (Get-ChildItem -LiteralPath $casesPath -Filter '*.in' -File -Recurse | Sort-Object FullName)) {
    $relative = [System.IO.Path]::GetRelativePath($casesPath, $inputFile.FullName).Replace('\', '/')
    $parts = $relative.Split('/')
    if ($parts.Count -ne 2 -or $parts[0] -notmatch '^[A-Za-z]+$' -or $parts[1] -notmatch '^([0-9]+)\.in$') {
        throw "实例路径须符合 <family>/<十进制seed>.in：$relative"
    }
    $family = $parts[0]
    if ($FamilyFilter -and $family -ne $FamilyFilter) { continue }
    $seed = [regex]::Match($parts[1], '^([0-9]+)\.in$').Groups[1].Value
    $witness = Join-Path $inputFile.DirectoryName "$seed.witness"
    if (-not (Test-Path -LiteralPath $witness -PathType Leaf)) { throw "缺少 witness：$witness" }
    $casesList.Add([pscustomobject]@{ Family = $family; Seed = $seed; Instance = $inputFile.FullName; Witness = $witness })
}
if ($casesList.Count -eq 0) { throw "未找到实例；目录结构应为 <family>/<十进制seed>.in" }

if ($replay) {
    if ($TimeoutMs -ne 5000) { throw '存档答案只适用于 5000 ms 时限。其他时限请用 -Baseline 实跑。' }
    $archive = @{}
    foreach ($entry in (Import-Csv -LiteralPath $baselinePath -Encoding UTF8)) {
        $key = "$($entry.Family)/$($entry.Seed)"
        if ($archive.ContainsKey($key)) { throw "存档重复：$key" }
        $archive[$key] = $entry
    }
}

if ($CandidateReport) {
    $reportPath = Get-ResolvedPath $CandidateReport
    $sourceHeader = Get-Content -LiteralPath "$reportPath\report.txt" -Encoding UTF8 -TotalCount 8
    if ($sourceHeader -notcontains "题集：$casesPath" -or $sourceHeader -notcontains "候选：$candidatePath" -or
        !($sourceHeader -like "每题 $TimeoutMs ms，*")) {
        throw '候选存档的题集、程序或时限不符。'
    }
    $saved = @{}
    foreach ($entry in Import-Csv -LiteralPath "$reportPath\cases.csv" -Encoding UTF8) {
        $key = "$($entry.Family)/$($entry.Seed)"
        if ($saved.ContainsKey($key)) { throw "候选存档重复：$key" }
        $saved[$key] = $entry
    }
}

# 每个已知 witness 必须先通过官方评分器，避免基准测试在坏样本上继续。
foreach ($case in $casesList) {
    $witnessScore = Invoke-OfficialScore $scorerPath $case.Instance $case.Witness
    if (-not $witnessScore.Valid) {
        throw "witness 不合法：$($case.Family)/$($case.Seed) — $($witnessScore.Reason)"
    }
    $case | Add-Member -NotePropertyName Score -NotePropertyValue $witnessScore
    $key = "$($case.Family)/$($case.Seed)"
    if ($CandidateReport) {
        $entry = $saved[$key]
        if (!$entry -or $entry.CandidateStatus -ne 'valid' -or $entry.CandidateScorerValid -ne 'True' -or
            $entry.Budget -ne [string]$witnessScore.Budget -or $entry.WitnessPoints -cne [string]$witnessScore.Points) {
            throw "缺少匹配的合法候选答案：$key"
        }
        if ([double]$entry.CandidateElapsedMs -gt $TimeoutMs) {
            throw "候选存档计时超过 ${TimeoutMs} ms，请去掉 -CandidateReport 重新实跑：$key"
        }
    }
    if ($replay) {
        if (-not $archive.ContainsKey($key)) { throw "缺少基准答案：$key" }
        if ([double]$archive[$key].ElapsedMs -gt $TimeoutMs) {
            throw "基准存档计时超过 ${TimeoutMs} ms，请改用 -Baseline 重新实跑：$key"
        }
    }
}

New-Item -Path $outPath -ItemType Directory | Out-Null
$rows = [System.Collections.Generic.List[object]]::new()
foreach ($case in $casesList) {
    $inputBytes = [IO.File]::ReadAllBytes($case.Instance)
    $n = ((Get-Content -LiteralPath $case.Witness -Encoding UTF8 -Raw).Trim() -split '\s+').Count
    $caseDir = Join-Path $outPath $case.Family
    [void][System.IO.Directory]::CreateDirectory($caseDir)
    $row = [ordered]@{
        Family = $case.Family; Seed = $case.Seed; N = $n; Budget = $case.Score.Budget
        WitnessPoints = $case.Score.Points; WitnessCost = $case.Score.Cost
    }
    foreach ($model in @(@{ Name = 'Baseline'; Exe = $baselinePath }, @{ Name = 'Candidate'; Exe = $candidatePath })) {
        $modelName = [string]$model.Name
        $prefix = "$($case.Family)-$($case.Seed)-$modelName"
        $answerPath = Join-Path $caseDir "$prefix.out"
        $fromArchive = ($replay -and $modelName -eq 'Baseline') -or ($CandidateReport -and $modelName -eq 'Candidate')
        if ($fromArchive) {
            $key = "$($case.Family)/$($case.Seed)"
            if ($modelName -eq 'Baseline') {
                $entry = $archive[$key]
                Save-Utf8 $answerPath $entry.Order
            }
            else {
                $record = $saved[$key]
                $entry = @{ ElapsedMs = $record.CandidateElapsedMs; RunnerElapsedMs = $record.CandidateRunnerElapsedMs; Points = $record.CandidatePoints }
                $original = Join-Path $reportPath "$($case.Family)\$prefix.out"
                [IO.File]::Copy($original, $answerPath, $false)
            }
            $run = [pscustomobject]@{
                Started = $true; TimedOut = $false; ExitCode = 0; Stderr = ''
                ElapsedMs = [double]$entry.ElapsedMs; RunnerElapsedMs = $entry.RunnerElapsedMs
            }
        }
        else {
            $run = Invoke-CapturedProcess $model.Exe @() $inputBytes $TimeoutMs $answerPath
        }
        Save-Utf8 (Join-Path $caseDir "$prefix.stderr.txt") $run.Stderr
        $score = Invoke-OfficialScore $scorerPath $case.Instance $answerPath
        Save-Utf8 (Join-Path $caseDir "$prefix.score.txt") $score.Output
        if ($fromArchive -and (-not $score.Valid -or [string]$score.Points -cne $entry.Points)) {
            throw "存档答案与官方重评分不符：$answerPath，期望 $($entry.Points)，实得 $($score.Points) $($score.Reason)"
        }

        if (-not $run.Started) { $status = 'launch_error'; $reason = $run.StartError }
        elseif ($run.TimedOut) {
            $status = 'timeout'
            $reason = if ($run.WaitTimedOut) { "等待退出超过 ${TimeoutMs} ms" }
                      else { "进程用时 $($run.ElapsedMs) ms 超过 ${TimeoutMs} ms" }
        }
        elseif ($run.ExitCode -ne 0) { $status = 'program_error'; $reason = "退出码 $($run.ExitCode)" }
        elseif (-not $score.Valid) { $status = 'invalid'; $reason = $score.Reason }
        else { $status = 'valid'; $reason = '' }
        $effectivePoints = if ($status -eq 'valid') { $score.Points } else { [decimal]0 }
        $row["${modelName}Status"] = $status
        $row["${modelName}Valid"] = ($status -eq 'valid')
        $row["${modelName}Points"] = $effectivePoints
        $row["${modelName}DisplayPoints"] = Get-DisplayPoints $effectivePoints
        $row["${modelName}Cost"] = $score.Cost
        $row["${modelName}Gain"] = $score.Gain
        $row["${modelName}Risk"] = $score.Risk
        $row["${modelName}ScorerPoints"] = $score.Points
        $row["${modelName}ElapsedMs"] = $run.ElapsedMs
        $row["${modelName}RunnerElapsedMs"] = $run.RunnerElapsedMs
        $row["${modelName}Reason"] = $reason
        $row["${modelName}ScorerReason"] = $score.Reason
        $row["${modelName}ScorerValid"] = $score.Valid
    }
    $delta = $row.CandidatePoints - $row.BaselinePoints
    $relative = if ($row.BaselinePoints -ne 0) { [decimal]::Round(100 * $delta / $row.BaselinePoints, 8) } else { $null }
    $row.DeltaPoints = $delta
    $row.DeltaDisplayPoints = $row.CandidateDisplayPoints - $row.BaselineDisplayPoints
    $row.RelativeChangePct = $relative
    $rows.Add([pscustomobject]$row)
    Write-Host ('[{0}/{1}] {2}/{3}: {4:F3} → {5:F3} ({6:+0.000;-0.000;0.000})  {7} / {8}  {9:F0} ms' -f
        $rows.Count, $casesList.Count, $case.Family, $case.Seed, $row.BaselineDisplayPoints,
        $row.CandidateDisplayPoints, $row.DeltaDisplayPoints, $row.BaselineStatus, $row.CandidateStatus, $row.CandidateElapsedMs)
}

$summary = [System.Collections.Generic.List[object]]::new()
$groups = @($rows | Group-Object Family) + @([pscustomobject]@{ Name = 'TOTAL'; Group = @($rows) })
foreach ($group in $groups) {
    $items = @($group.Group)
    $baseSum = Get-PointTotals $items BaselinePoints
    $candidateSum = Get-PointTotals $items CandidatePoints
    $baseAvg = [double]$baseSum.Raw / $items.Count
    $candidateAvg = [double]$candidateSum.Raw / $items.Count
    $deltaAvg = $candidateAvg - $baseAvg
    $baseRate = 100.0 * (@($items | Where-Object BaselineValid).Count) / $items.Count
    $candidateRate = 100.0 * (@($items | Where-Object CandidateValid).Count) / $items.Count
    $wins = @($items | Where-Object { $_.CandidatePoints -gt $_.BaselinePoints + 0.000000001 }).Count
    $losses = @($items | Where-Object { $_.CandidatePoints -lt $_.BaselinePoints - 0.000000001 }).Count
    $ties = $items.Count - $wins - $losses
    $baseMs = ($items | Measure-Object -Property BaselineElapsedMs -Average).Average
    $candidateMs = ($items | Measure-Object -Property CandidateElapsedMs -Average).Average
    $relativeAvg = if ($baseAvg -ne 0) { 100.0 * $deltaAvg / $baseAvg } else { $null }
    $summary.Add([pscustomobject]@{
        Family = $group.Name; Cases = $items.Count
        BaselineTotal = $baseSum.Raw; CandidateTotal = $candidateSum.Raw
        DeltaTotal = $candidateSum.Raw - $baseSum.Raw
        BaselineDisplayTotal = $baseSum.Display; CandidateDisplayTotal = $candidateSum.Display
        DeltaDisplayTotal = $candidateSum.Display - $baseSum.Display
        BaselineValidPct = [math]::Round($baseRate, 2); CandidateValidPct = [math]::Round($candidateRate, 2)
        BaselineMeanPoints = [math]::Round($baseAvg, 8); CandidateMeanPoints = [math]::Round($candidateAvg, 8)
        DeltaMeanPoints = [math]::Round($deltaAvg, 8); RelativeChangePct = if ($null -eq $relativeAvg) { $null } else { [math]::Round($relativeAvg, 4) }
        Wins = $wins; Ties = $ties; Losses = $losses
        BaselineMeanMs = [math]::Round($baseMs, 3); CandidateMeanMs = [math]::Round($candidateMs, 3)
        BaselineMaxMs = ($items | Measure-Object BaselineElapsedMs -Maximum).Maximum
        CandidateMaxMs = ($items | Measure-Object CandidateElapsedMs -Maximum).Maximum
    })
}

$rows | Export-Csv -LiteralPath (Join-Path $outPath 'cases.csv') -Encoding UTF8
$summary | Export-Csv -LiteralPath (Join-Path $outPath 'summary.csv') -Encoding UTF8
$lines = [System.Collections.Generic.List[string]]::new()
$total = $summary[-1]
$lines.Add(('本地 {0} 题 | 显示总分 {1:F3} → {2:F3}（{3:+0.000;-0.000;0.000}），原始总分 {4:F10} → {5:F10}' -f
    $total.Cases, $total.BaselineDisplayTotal, $total.CandidateDisplayTotal, $total.DeltaDisplayTotal,
    $total.BaselineTotal, $total.CandidateTotal))
$lines.Add("题集：$casesPath")
$lines.Add("基准：$baselinePath")
if ($replay) { $lines.Add('基准答案已用官方评分器复核，基准耗时取自存档。') }
$lines.Add("候选：$candidatePath")
if ($CandidateReport) { $lines.Add("候选答案已用官方评分器复核，候选耗时取自：$reportPath") }
$lines.Add("每题 ${TimeoutMs} ms，超时、程序错误和无效输出计 0 分。显示总分逐题保留三位后累加；均分与相对变化用原始分。")
$lines.Add("实跑 ElapsedMs 取子进程创建至退出的墙钟时间；RunnerElapsedMs 包含启动和收齐输出，不参与计分。")
$lines.Add(('最慢用时：{0:F0} → {1:F0} ms。' -f $total.BaselineMaxMs, $total.CandidateMaxMs))
$worst = @($rows | Where-Object { $_.DeltaPoints -lt -1e-9 } | Sort-Object DeltaPoints | Select-Object -First 3)
if ($worst) {
    $details = foreach ($item in $worst) { '{0}/{1} {2:F5}' -f $item.Family, $item.Seed, $item.DeltaPoints }
    $lines.Add('退步最多：' + ($details -join '，'))
}
foreach ($row in $rows) {
    foreach ($name in 'Baseline', 'Candidate') {
        if (-not $row."${name}Valid") {
            $lines.Add("$($row.Family)/$($row.Seed) $name $($row."${name}Status"): $($row."${name}Reason")")
        }
    }
}
foreach ($item in $summary) {
    $change = if ($null -eq $item.RelativeChangePct) { '基准均分为 0' } else { '{0:+0.0000;-0.0000;0.0000}%' -f $item.RelativeChangePct }
    $lines.Add(('{0}: {1} 题，有效率 {2:F2}% → {3:F2}%，均分 {4:F6} → {5:F6}（{6:+0.000000;-0.000000;0.000000}，{7}），胜平负 {8}/{9}/{10}，平均耗时 {11:F3} → {12:F3} ms' -f $item.Family, $item.Cases, $item.BaselineValidPct, $item.CandidateValidPct, $item.BaselineMeanPoints, $item.CandidateMeanPoints, $item.DeltaMeanPoints, $change, $item.Wins, $item.Ties, $item.Losses, $item.BaselineMeanMs, $item.CandidateMeanMs))
}
$report = $lines -join [Environment]::NewLine
Save-Utf8 (Join-Path $outPath 'report.txt') ($report + [Environment]::NewLine)
Write-Output $report
Write-Output "详细逐题数据：$(Join-Path $outPath 'cases.csv')"
