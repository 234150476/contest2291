$ErrorActionPreference = 'Stop'

# 优先用原名的助记缩写。与源码、既有缩写重名时保留原先的安全编号。
function Set-ShortNames($Tokens, $Names) {
    $preferred = @{
        candidate='ca'; budget='bg'; position='ps'; stride='sd'; RefCandidate='rC'; refBest='rb'
        rankedStarts='rs'; runningPin='rp'; runningOut='ro'; current='cu'; currentCost='cc'; state='st'
        oldQuality='oq'; chosen='ch'; refMoveBlock='mb'; side='si'; currentGain='cg'; objective='ob'
        bestValue='bv'; refRecord='rc'; expanded='ex'; currentRisk='cr'; edgeCount='ec'; nextState='ns'
        dest='ds'; evaluate='ev'; result='re'; draw='dr'; remaining='rm'; randomState='rg'; mixSeed='ms'
        sorted='so'; scale='sc'; newQuality='nq'; deltaCost='dc'; refStarts='rt'; BeamState='bS'
        currentBest='cb'; boundary='bd'; chain='cn'; cheapest='cp'; greedyStarts='gs'; options='op'
        forbidden='fb'; nextCost='nc'; delta='dl'; initial='il'; width='wd'; limit='lm'; used='us'
        nextLayer='nl'; best='bs'; indegree='id'; cheapestCost='lc'; currentValue='cv'; leftLength='ll'
        predecessorMask='pm'; qsum='qs'; blocks='bk'; price='pr'; deltaGain='dg'; quality='ql'
        refresh='rf'; openGraph='og'; prefOut='po'; legalMeasured='lm'; domain='dm'; deadline='dd'
        maskSize='mz'; bestKey='ky'; cheapestOnly='co'; passValue='pv'; bestOrder='bo'; deltaRisk='de'
        outputSum='os'; stopSA='sa'; invBudget='ib'; joinPrice='jp'; unreachable='ur'; prefPin='pp'
        riskWeight='rw'; bestGain='bg'; rightSlack='rs'; indices='ix'; penalty='pn'; attempt='at'
        value='va'; order='od'; cost='ct'; context='cx'; score='sr'; gain='gn'; risk='rk'; last='ls'
        mask='mk'; left='lt'; right='gt'; color='cl'; strong='sg'; links='lk'; active='ac'; layer='ly'
    }
    $occupied = [Collections.Generic.HashSet[string]]::new($Tokens)
    $occupied.UnionWith($Names.Values)
    foreach ($name in @($Names.Keys)) {
        $short = $preferred[$name]
        if (!$short) { continue }
        if (!$occupied.Add($short)) {
            $short = $short.Substring(0,1) + $short.Substring(1).ToUpperInvariant()
            if (!$occupied.Add($short)) { continue }
        }
        $Names[$name] = $short
    }
}

# 短宏只覆盖完整的常用词组。长模式先匹配；定义不相互引用。
function Get-Phrases($Tokens, $Names, [bool]$Ultra) {
    $rules = @'
FOR_U for(int u=0;u<n;++u)
FOR_V for(int v=0;v<n;++v)
FOR_I for(int i=0;i<n;++i)
FOR_J for(int j=0;j<n;++j)
FOR_K for(int k=0;k<n;++k)
VI std::vector<int>
VD std::vector<double>
VL std::vector<long long>
VB std::vector<unsigned char>
V std::vector
U64 std::uint64_t
MS std::chrono::milliseconds
MN std::min
MX std::max
SW std::swap
SORT std::sort
COPY std::copy
FILL std::fill
ARR std::array
ROT std::rotate
LOG std::log
COUT std::cout
CIN std::cin
S std
AS_INT static_cast<int>
AS_DBL static_cast<double>
AS_U64 static_cast<std::uint64_t>
CAST static_cast
CI const int
CD const double
CLL const long long
CR const auto&
CA const auto
CB const bool
C const
LL long long
DB double
I int
A auto
U unsigned
BL bool
RET return
NEXT continue
BRK break
F for
ST struct
PB push_back
BEG begin
SZ size
EMP empty
NOW Clock::now()
CNT count
GP gaps
SL slot
TMP temp
TG target
PT pitch
DEP depth
FW forward
FR front
EP emplace_back
RD resize
'@
    $occupied = [Collections.Generic.HashSet[string]]::new($Tokens)
    $occupied.UnionWith($Names.Values)
    if ($Ultra) { $rules = Get-UltraRules $rules $occupied }
    $patterns = [Collections.Generic.Dictionary[string,object]]::new()
    foreach ($line in ($rules -split '\r?\n')) {
        $code, $body = $line -split ' ', 2
        if (!$occupied.Add($code)) { continue }
        $words = Get-CppTokens $body
        $head = $words[0]
        if (!$patterns.ContainsKey($head)) { $patterns[$head] = [Collections.Generic.List[object]]::new() }
        $patterns[$head].Add([pscustomobject]@{ Code=$code; Body=$body; Words=$words; Count=0 })
    }
    return $patterns
}

function Compress-Phrases($Tokens, $Names, $Definitions, $Expansions, [bool]$Ultra, [int]$Minimum) {
    $patterns = Get-Phrases $Tokens $Names $Ultra
    $matchesAt = [Collections.Generic.Dictionary[int,object]]::new()
    for ($i = 0; $i -lt $Tokens.Count; ++$i) {
        if (!$patterns.ContainsKey($Tokens[$i])) { continue }
        foreach ($rule in $patterns[$Tokens[$i]]) {
            $words = $rule.Words
            $j = 1
            while ($j -lt $words.Count -and $words[$j].Equals($Tokens[$i+$j])) { ++$j }
            if ($j -lt $words.Count) { continue }
            ++$rule.Count
            $matchesAt.Add($i, $rule)
            $i += $j-1
            break
        }
    }
    $short = [Collections.Generic.List[string]]::new()
    for ($i = 0; $i -lt $Tokens.Count; ++$i) {
        if (!$matchesAt.ContainsKey($i)) {
            $short.Add($Tokens[$i])
            continue
        }
        $rule = $matchesAt[$i]
        $line = "#define $($rule.Code) $($rule.Body)"
        if (($rule.Body.Length - $rule.Code.Length) * $rule.Count -lt $line.Length+1+$Minimum) {
            $short.AddRange($rule.Words)
        } else {
            if (!$Expansions.ContainsKey($rule.Code)) {
                $Definitions.Add($line)
                $Expansions.Add($rule.Code, $rule.Words)
            }
            $short.Add($rule.Code)
        }
        $i += $rule.Words.Count-1
    }
    return ,$short
}
