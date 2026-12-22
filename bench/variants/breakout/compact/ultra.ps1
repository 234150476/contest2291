$ErrorActionPreference = 'Stop'

# 局部变量 V 和 F 在不同求解器中偶尔出现，为这类缩写预留第二个选择。
function Get-UltraRules([string]$Base, $Occupied) {
    $preferred = @{
        FOR_I='FI'; FOR_J='FJ'; FOR_K='FK'; FOR_U='FU'; FOR_V='FV'
        CLL='CL'; CNT='CT'; NOW='TM'
        AS_INT='AI'; AS_DBL='AD'; AS_U64='AU'; TMP='TP'; DEP='DP'
    }
    $extended = @'
NEXT_V for(int v:next[u])
PREV_V for(int v:prev[u])
EACH_U for(int u:topo)
EACH_UV for(auto [u,v]:edges)
EACH_SLOT for(int u:slots[j])
POS1 for(int pos=1;pos<=n;++pos)
REV_I for(int i=n-1;i>=0;--i)
FX for(int x=L;x<=R;++x)
FY for(int y=L;y<=R;++y)
UL a[u].left
UR a[u].right
UO a[u].out
UP a[u].pin
VX a[v].left
VY a[v].right
GU gain[u][v]
RU risk[u][v]
BC refBest.cost
BP refBest.p
CP candidate.p
CC candidate.cost
BE begin()
EN end()
ZS size()
EM empty()
BA back()
CLR clear()
POB pop_back()
PS std::partial_sort
NE std::nth_element
SI std::swap_ranges
PH std::push_heap
OH std::pop_heap
EQ std::equal
LN len
PK pick
PO pos
RW row
MD mid
KY key
AN anchors
BF before
AF after
PA path
CH choices
PF prefix
NT next
PV prev
LT lost
MT merit
RG region
HP heap
TT total
TL trial
HI high
LO low
BT bits
RO root
EG edge
PR profit
PTL potential
UN unit
SP span
UT until
FXD fixed
BG bridge
PL pool
SF self
RK rank
MK Mask
RDY guided
RA radius
EX extend
RN round
EPX expired
SWP sweep
ORIG original
SM stream
TK traceKind
PN parent
SFX swapFixed
RAW rawWindow
LG length
WL walk
TA tail
RGK regret
SU sum
SA slack
SH shift
BS base
WK weak
HPS highPos
TC touched
UD updated
LK linked
FC firstCut
SG stages
KR keeper
VA val
RS roots
LR linkRisk
SMO sparseMode
DX deg
OC out
IP pin
'@
    $lines = foreach ($line in ($Base -split '\r?\n')) {
        $code, $body = $line -split ' ', 2
        if ($preferred[$code] -and !$Occupied.Contains($preferred[$code])) { $code = $preferred[$code] }
        if ($code -ceq 'F' -and $Occupied.Contains($code)) { $code = 'FO' }
        if ($code -ceq 'V' -and $Occupied.Contains($code)) { $code = 'VC' }
        "$code $body"
    }
    return $extended + "`n" + ($lines -join "`n")
}
