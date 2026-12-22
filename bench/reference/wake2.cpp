#include <bitset>
#include <algorithm>
#include <array>
#include <cmath>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <utility>
#include <vector>
#define I int
#define C const
#define A auto
#define B double
#define RT return
#define o out
#define CT cost
#define LE left
#define RI right
#define G pin
#define X draw
#define PS position
#define J score
#define NX continue
#define Y pos
#define si size
#define N candidate
#define W mid
#define BU budget
#define OD order
#define Z row
#define GP gaps
#define RB refBest
#define LN len
#define KE key
#define EN end
#define CO count
#define VA value
#define SL slot
#define BL bool
#define LA last
#define FA false
#define ED edge
#define AD low
#define NE next
#define pb push_back
#define MA mask
#define LO lost
#define SC scale
#define un unsigned
#define BR break
#define CH child
#define DE dest
#define TE temp
#define va val
#define BA back
#define PA path
#define WE weak
#define PI pitch
#define LI limit
#define HI high
#define GN gain
#define fr front
#define be best
#define UN unit
#define BI bits
#define RC RefCandidate
#define HO hole
#define EX extra
#define QS qsum
#define as static_cast
#define TA target
#define AG pick
#define RE rev
#define ST stride
#define RK risk
#define FO focus
#define HE heap
#define PL place
#define st state
#define RO root
#define CU cut
#define ME merit
#define AL struct
#define WD width
#define ac active
#define SO sorted
#define AP step
#define an anchors
#define AR before
#define FR from
#define Au prev
#define WH while
#define EV evaluate
#define AW Mask
#define AS depth
#define TR trial
#define PR price
#define AT pool
#define US used
#define SW sweep
#define ma mark
#define re reverse
#define ro route
#define tr true
#define RA rank
#define RR refRecord
#define Av until
#define AX code
#define AZ attempt
#define FI first
#define pr prefix
#define Ab round
#define ba base
#define Ac chosen
#define ta tail
#define Bl links
#define TU turn
#define PE peak
#define Ad fixed
#define IB invBudget
#define Ae currents
#define OG openGraph
#define DI distance
#define Af take
#define OF offset
#define ex expanded
#define la layer
#define Ai result
#define af after
#define RM refMoveBlock
#define Aj forward
#define SP span
#define Ak region
#define QU quality
#define SE self
#define An cutoff
#define Ao color
#define ne need
#define Ap profit
#define Aq choices
#define NS nextState
#define BP forbidden
#define TO total
#define BO bound
#define pe penalty
#define Aw incoming
#define FL float
#define GU guided
#define BF context
#define BG remaining
#define bl blocks
#define SH short
#define br bridge
#define BQ resize
#define bs BeamState
#define RS refStarts
#define BS deadline
#define ra radius
#define Bz strong
#define BT refresh
#define BV chain
#define JP joinPrice
#define BW remember
#define BZ initial
#define Ba State
#define pa parent
#define so solve
#define OW owner
#define Bb dense
#define Bc regret
#define RP riskPrice
#define rs randomState
#define DC deltaCost
#define OQ oldQuality
#define Bm rotate
#define OT other
#define Bd stream
#define le length
#define GR group
#define Be current
#define Bn indegree
#define RW rawWindow
#define OB objective
#define NL nextLayer
#define Bo signal
#define DG deltaGain
#define dr deltaRisk
#define Bp source
#define SS stopSA
#define Bq linked
#define Br locked
#define pl plateau
#define se second
#define ke keeper
#define Bs stages
#define Bt expired
#define CB currentBest
#define MS maskSize
#define bu __builtin_ctzll
#define CA constexpr
#define HP highPos
#define EP emplace_back
#define SM sparseMode
#define CC __attribute__
#define us useSeam
#define CE bandEnd
#define CF potential
#define CR touched
#define OR original
#define OS outputSum
#define CS pop_back
#define TK traceKind
#define CV beforeOf
#define CW _Find_first
#define lr linkRisk
#define WP wallPrice
#define CX partial_sort
#define CY count_if
#define SF swapFixed
#define NF nearFixed
#define ll leftLength
#define CZ cooldown
#define FC firstCut
#define PV passValue
#define PM predecessorMask
#define Cf __builtin_ctz
#define Cg beamLimit
#define rw riskWeight
#define Ch cheapestOnly
#define NQ newQuality
#define Ci unreachable
#define Cj likelihood
#define LS leftSlack
#define Ck rightSlack
#define ES extendSeam
#define Cl __builtin_ia32_minpd
#define LM legalMeasured
#define cc currentCost
#define cg currentGain
#define Cm currentRisk
#define Cn currentValue
#define al always_inline
#define Cy candidateCost
#define Cz candidateGain
#define DA candidateRisk
#define Q std::vector
#define FU for(I u=0;u<n;++u)
#define S std::
#define fi for(I i=0;i<n;++i)
#define E C A
#define LL long long
#define T I u
#define FV for(I v=0;v<n;++v)
#define CI C I
#define CL Clock::now()
#define BE .begin()
#define CD C B
#define IN I i
#define SI .si()
#define AC I v
#define AM I j
#define AV CT<=BU
#define H [&]
#define PO PS[u]
#define XR x.RI-x.LE
#define AH I k
#define ed EN()
#define AI PS[v]
#define BH GN[u][v]
#define Bu for(A[u,v]:edges)
#define FP for(I Y=1;Y<=n;++Y)
#define AJ I x
#define co C BL
#define ai as<I>
#define ri RK[u][v]
#define EM .empty()
#define MO ((more&4095)-(less&4095))
#define Bf NE[u]
#define AA i+1
#define pi p[i]
#define Ar [u*n+v]
#define mo ((more>>12)-(less>>12))
#define AK I l
#define MB max(1.,QS+RB.g)
#define AN (n+1)
#define DU d[u]
#define M S min
#define VI Q<I>
#define MX S max
#define AU a[u].RI
#define AB a[u].LE
#define FJ for(AM=0;j<n;++j)
#define AF a[u].o
#define fv for(AC:Bf)
#define CG for(IN=0;i<k;++i)
#define Bg for(AC:Au[u])
#define AO a[u].G
#define PB p BE
#define fu for(T:slots[j])
#define AQ IN=0
#define AY C LL
#define Ax S chrono::milliseconds
#define BJ un char
#define PU .pb(u)
#define FK for(AH=0;k<n;++k)
#define Al a[v].LE
#define VD Q<B>
#define fk for(AH=0;k<4;++k)
#define Co for(IN=1;i<n;++i)
#define CJ va[u*PI+v]
#define Ag S uint64_t
#define DB as<B>(CT)/BU-0.002*e
#define DM CR[WE]==Ab&&height[WE]>=J-1.e-6&&J<=PE
#define rb RB.CT
#define Am fr[0]
#define TP TE*logProb[X(8192)]
#define DD for(IN=n-1;i>=0;--i)
#define Bh S move
#define CK H(IN,AM)
#define DF for(AH=0;k<ns.EX;++k)
#define As AD[u]
#define Cp (I)HE SI==WD
#define Cq BH-.002*SC*ri
#define ev EV(OD)
#define CP c.p
#define ca (C Agent&x)
#define BK LL CT
#define Aa I t
#define CM S array
#define Bv S cout
#define sw S swap
#define BX a[v].RI
#define Ay a[v].o
#define Az a[v].G
#define CN start+Ax
#define Bw CH.scar
#define HR h.rem
#define DR X(2)
#define Cr prior[j*n+u]
#define fj for(AM=0;j<d;++j)
#define FX for(AJ=0;x<k;++x)
#define BB (n,-1)
#define he (HE BE,HE.ed)
#define DN for(I phase=0;phase<100&&CL<SS;++phase)
#define AE j+1
#define GA GP[l]
#define Ca I(PA SI)
#define At (n-1)
#define Cs for(T:topo)
#define UV u!=v&&!BP Ar&&AB
#define DO S Bm(OD BE+l,OD BE+m,OD BE+r)
#define DP a[CP[m-1]].RI<r||a[CP[m]].LE>l+1
#define BM CD SC
#define BN CT+dc
#define JO join.data()
#define Ct H(AJ,I y)
#define BC AM=0
#define Ah [i-1]
#define DQ S numeric_limits<LL>::max()
#define BY I id
#define Bx S cin
#define DH S nth_element
#define By CL>=Av
#define Cu RB.f+1e-12
#define PX p[x-1]
#define Cv Bz.EP(u,v)
#define DJ H(C VI&p,AM)
#define cl .clear()
#define VL Q<LL>
#define DS for(I run=0;CL<SS;++run)
#define PJ p[j]
#define ga GP[r]
#define FM for(I W=l+1;W<n;++W)
#define fm for(AW r=ne[x];r;r&=r-1)
#define Bi LL dc
#define Bj RB.AV
#define Bk hi[u]
#define UL (1ull<<x)
#define Cw H(T,AC)
#define Cx q[SL[id]]
#define cb [](C bs&lhs,C bs&rhs)
#define Cb S sqrt
#define CQ S abs
#define Cc S copy
#define DK S push_heap
#define cr C Ring
#define BD CH.p
#define Cd mate[v]
#define li Bl[u]
#define qs QS+N.g
#define DL BX&&AU+1>=Al
#define Ce b.r-b.m
#define DT ED(src(q,RO),EN(q,RO))
AL Agent{B q;
LL o,G,pout;
I LE,RI;
};
AL Move{BK;
B GN,RK;
};
#pragma GCC optimize("O3")
I main(){using Clock=S chrono::steady_clock;
E start=CL;
E stop=CN(2490);
S ios::sync_with_stdio(FA);
Bx.tie(nullptr);
I n;
LL BZ,BU;
if(!(Bx>>n>>BZ>>BU))RT 0;
Q<Agent>a(n);
B QS=0;
for(A&x:a){Bx>>x.q>>x.o>>x.G>>x.pout;
QS+=x.q;
}
Q<Q<B>>GN(n,VD(n));
Q<Q<B>>RK(n,VD(n));
A readMatrix=[](Q<Q<B>>&matrix){S string token;
for(A&Z:matrix)for(B&x:Z){Bx>>token;
I VA=0,divisor=1;
BL fractional=FA;
for(char ch:token){if(ch=='.'){fractional=tr;
NX;
}
VA=10*VA+(ch-'0');
if(fractional)divisor*=10;
}
x=as<B>(VA)/divisor;
}};
readMatrix(GN);
readMatrix(RK);
I m;
Bx>>m;
Q<S pair<I,I>>edges(m);
Q<Q<I>>NE(n),Au(n);
VI Bn(n);
for(A&[u,v]:edges){Bx>>u>>v;
--u;
--v;
Bf.pb(v);
Au[v]PU;
++Bn[v];
}
for(A&x:a)Bx>>x.LE>>x.RI;
E RW=a;
S queue<I>q;
fi if(!Bn[i])q.push(i);
VI topo;
VI deg=Bn;
WH(!q EM){T=q.fr();
q.pop();
topo PU;
fv if(--deg[v]==0)q.push(v);
}
Cs fv Al=MX(Al,AB+1);
for(I z=n-1;z>=0;--z){T=topo[z];
fv AU=M(AU,BX-1);
}
A measure=H(C VI&OD,VI&PS,LL&CT,B&g,B&e){PS.BQ(n);
FK PS[OD[k]]=k;
LL BF=BZ;
CT=0;
g=0;
e=0;
FK{T=OD[k];
CT+=AO*BF+a[u].pout*AF;
BF+=AF;
if(k+1<n)g+=GN[u][OD[k+1]],e+=RK[u][OD[k+1]];
}};
A OB=H(BK,B g,B e){B QU=QS+g;
if(QS+100.0*At==0)RT-DB;
if(QU<=0)RT-1e100-DB;
RT S log(QU)-DB;
};
VI PS(n),be;
CD riskScale=0.002*(QS+85*At);
if(n<=22){B bestValue=-1e100;
AL bs{Ag MA=0;
I LA=-1;
BK=0;
B g=0;
B e=0;
B RA=-1e100;
CM<BJ,22>OD{};
};
Q<Ag>PM(n,0);
FV{for(T:Au[v])PM[v]|=(Ag{1}<<u);
}
C Ag MS=Ag{1}<<n;
VL OS(MS,0);
for(Ag MA=1;MA<MS;++MA){C Ag bit=MA&(~MA+1);
C T=ai(bu(bit));
OS[MA]=OS[MA^bit]+AF;
}
VL BG(MS,BU+1);
BG.BA()=0;
Q<un>eligible AN;
FU for(AH=AB;k<=AU;++k)eligible[k]|=1u<<u;
for(I MA=I(MS)-2;MA>=0;--MA){CI PL=1+__builtin_popcount(un(MA));
AY ctx=BZ+OS[MA];
for(un avail=eligible[PL]&~un(MA);avail;avail&=avail-1){C T=Cf(avail);
if(PM[u]&~Ag(MA))NX;
E&x=a[u];
BK=ctx*x.G+x.o*x.pout+BG[MA|(1<<u)];
BG[MA]=M(BG[MA],CT);
}}
CI Cg=n<=18?9000:6000;
C CM<B,9>rankRisk={0.0000,0.0010,0.0020,0.0035,0.0050,0.0100,0.0200,0.0350,0.0600};
for(B rw:rankRisk){Q<bs>beam(1),ex;
for(I Y=0;Y<n;++Y){ex cl;
ex.reserve(beam SI*4);
for(C bs&st:beam){FU{C Ag bit=Ag{1}<<u;
if(st.MA&bit)NX;
CI PL=Y+1;
if(PL<AB||PL>AU)NX;
if((PM[u]&~st.MA)!=0)NX;
AY nextCost=st.CT+AO*(BZ+OS[st.MA])+a[u].pout*AF;
AY lowerCost=nextCost+BG[st.MA|bit];
if(lowerCost>BU)NX;
bs NS=st;
NS.MA|=bit;
NS.LA=u;
NS.CT=nextCost;
if(st.LA>=0){NS.g+=GN[st.LA][u];
NS.e+=RK[st.LA][u];
}
NS.OD[Y]=u;
CD QU=QS+NS.g;
CD qualityTerm=rw>=0.035?0.0:(QU>0?S log(QU):-1e100);
CD costTerm=rw>=0.060?0.0:-as<B>(lowerCost)/BU;
NS.RA=qualityTerm+costTerm-rw*NS.e;
ex.pb(NS);
}}
if(ex EM)BR;
if(ai(ex SI)>Cg){DH(ex BE,ex BE+Cg,ex.ed,cb{RT lhs.RA>rhs.RA;});
ex.BQ(Cg);
}
S sort(ex BE,ex.ed,cb{RT lhs.RA>rhs.RA;});
beam.swap(ex);
}
for(C bs&st:beam){if(st.MA!=MS-1)NX;
VI OD(n);
FK OD[k]=st.OD[k];
CD VA=OB(st.CT,st.g,st.e);
if(be EM||VA>bestValue){bestValue=VA;
be=OD;
}}}}
if(n>22){AL RC{VI p;
BK=0;
B g=0,e=0,f=-1e100;
};
Q<BJ>BP(n*n,0);
AL Arc{B GN,RK;
};
Q<Arc>arcs(n*n);
FU FV arcs Ar={BH,ri};
Bu BP[v*n+u]=1;
if(m>=4*n){Q<BJ>reach(n*n);
DD{T=topo[i];
fv{reach Ar=1;
for(I w=0;w<n;++w)if(reach[v*n+w]){reach[u*n+w]=1;
BP[u*n+w]=BP[w*n+u]=1;
}}}}
S mt19937 refRng(2291);
A EV=H(C VI&OD){RC c;
CP=OD;
measure(OD,PS,c.CT,c.g,c.e);
c.f=OB(c.CT,c.g,c.e);
RT c;
};
Q<RC>RS;
Q<Q<I>>refSeen;
VD costKey(n);
FU costKey[u]=S log1p(as<B>(AF)/AO);
for(I AZ=0;AZ<48;++AZ){VI deg=Bn,OD;
I LA=-1;
BL ok=tr;
CD beta=0.5*(AZ%12);
FP{I Ac=-1;
B bestKey=1e100;
FU{if(deg[u]||AB>Y||Y>AU)NX;
B KE=(AU-Y)+beta*costKey[u]+0.25*(refRng()*(1.0/4294967296.0));
if(LA>=0&&AZ>0)KE+=(AZ%4)*(arcs[LA*n+u].RK-0.02*arcs[LA*n+u].GN);
if(KE<bestKey)bestKey=KE,Ac=u;
}
if(Ac<0){ok=FA;
BR;
}
OD.pb(Ac);
deg[Ac]=-1;
for(AC:NE[Ac])--deg[v];
LA=Ac;
}
if(!ok||S find(refSeen BE,refSeen.ed,OD)!=refSeen.ed)NX;
refSeen.pb(OD);
RS.pb(ev);
}
if(RS EM){VI deg=Bn,OD;
FP{I Ac=-1;
FU{if(deg[u]||AB>Y||Y>AU)NX;
if(Ac<0||AU<a[Ac].RI)Ac=u;
}
if(Ac<0)BR;
OD.pb(Ac);
deg[Ac]=-1;
for(AC:NE[Ac])--deg[v];
}
if(ai(OD SI)!=n){for(IN=1;i<=n;++i)Bv<<i<<(i==n?'\n':' ');
RT 0;
}
RS.pb(ev);
}
S sort(RS BE,RS.ed,H(C RC&x,C RC&y){if((x.AV)!=(y.AV))RT x.AV;RT x.CT>BU?x.CT<y.CT:x.f>y.f;});
RC RB=RS.fr();
A RR=H(C RC&N){if(rb>BU?N.CT<rb:(N.AV&&N.f>Cu)){RB=N;
}};
A cheapestChains=H(){FU if(Au[u]SI>1||Bf SI>1)RT;
AL Block{I head,ta;
LL o,G;
};
A earlier=[](C Block&x,C Block&y){RT x.o*y.G<y.o*x.G;
};
Q<Block>bl;
for(I RO=0;RO<n;++RO)if(Au[RO]EM){CI FI=ai(bl SI);
for(T=RO;;u=Bf[0]){Block b{u,u,AF,AO};
WH(ai(bl SI)>FI&&earlier(b,bl.BA())){E&AR=bl.BA();
b.head=AR.head;
b.o+=AR.o;
b.G+=AR.G;
bl.CS();
}
bl.pb(b);
if(Bf EM)BR;
}}
S stable_sort(bl BE,bl.ed,earlier);
VI OD;
for(E&b:bl){for(T=b.head;;u=Bf[0]){I Y=ai(OD SI)+1;
if(AB>Y||Y>AU)RT;
OD PU;
if(u==b.ta)BR;
}}
RR(ev);
};
if(rb>BU)cheapestChains();
A optimizeWindows=H(){CA I maxWidth=14;
Q<Q<I>>ac AN;
VI SL(n),due AN;
I WD=0;
FP{I occupied=0;
FU{if(AB>Y||AU<Y)NX;
ac[Y]PU;
if(AB<Y)occupied|=1<<SL[u];
}
WD=MX(WD,ai(ac[Y]SI));
if(WD>maxWidth)RT FA;
for(T:ac[Y]){if(AB==Y){SL[u]=Cf(~as<un>(occupied));
occupied|=1<<SL[u];
}
if(AU==Y)due[Y]|=1<<SL[u];
}}
AL Ba{I MA,LA,pa;
LL BF,CT;
B VA;
};
AL Trace{I LA,pa;
};
VI lookup(WD*(1<<WD),-1);
VI required(n);
Q<Q<Trace>>history AN;
E BS=M(stop,CL+Ax(600));
A so=H(B QU,B weight,BL Ch){Q<Ba>la={{0,-1,-1,BZ,0,0.0}},NL;
FP{if(CL>=BS)RT RC{};
I available=0;
I bySlot[maxWidth];
for(T:ac[Y]){available|=1<<SL[u];
bySlot[SL[u]]=u;
required[u]=0;
Bg if(BX>=Y)required[u]|=1<<SL[v];
}
NL cl;
for(AQ;i<ai(la SI);++i){C Ba&s=la[i];
CI forced=due[Y]&~s.MA;
if(forced&(forced-1))NX;
I options=forced?forced:(available&~s.MA);
WH(options){CI bit=options&-options;
options^=bit;
CI k=Cf(as<un>(bit));
C T=bySlot[k];
if(required[u]&~s.MA)NX;
CI MA=(s.MA|bit)&~due[Y];
AY add=AO*s.BF+a[u].pout*AF;
AY CT=s.CT+add;
B VA=s.VA;
if(!Ch){VA-=weight*as<B>(add)/BU;
if(s.LA>=0)VA+=GN[s.LA][u]/QU-0.002*RK[s.LA][u];
}
I&id=lookup[MA*WD+k];
if(id<0){id=ai(NL SI);
NL.pb({MA,u,i,s.BF+AF,CT,VA});
}
else{Ba&old=NL[id];
if(Ch?CT<old.CT:VA>old.VA)old={MA,u,i,s.BF+AF,CT,VA};
}}}
history[Y]cl;
for(E&s:NL){lookup[s.MA*WD+SL[s.LA]]=-1;
history[Y].pb({s.LA,s.pa});
}
la.swap(NL);
}
if(la EM)RT RC{};
I bestId=0;
for(IN=1;i<ai(la SI);++i){if(Ch?la[i].CT<la[bestId].CT:la[i].VA>la[bestId].VA)bestId=i;
}
VI OD(n);
for(I Y=n;Y>0;--Y){E&AP=history[Y][bestId];
OD[Y-1]=AP.LA;
bestId=AP.pa;
}
A Ai=ev;
RR(Ai);
RT Ai;
};
if(rb>BU)so(1.0,0.0,tr);
B TA=MX(1.0,QS+RB.g);
for(I pass=0;pass<5;++pass){A Ai=so(TA,1.0,FA);
if(Ai.p EM)RT FA;
if(Ai.CT>BU){B AD=1.0,HI=2.0;
for(I AP=0;AP<12;++AP){Ai=so(TA,HI,FA);
if(Ai.p EM)RT FA;
if(Ai.AV)BR;
AD=HI;
HI*=2.0;
}
for(I AP=0;AP<8;++AP){B W=(AD+HI)/2;
Ai=so(TA,W,FA);
if(Ai.p EM)RT FA;
if(Ai.AV)HI=W;
else AD=W;
}
RT FA;
}
CD actual=QS+Ai.g;
if(actual==TA)RT tr;
if(actual<=0.0)RT FA;
TA=actual;
}
RT FA;
};
if(optimizeWindows()){for(T:RB.p)Bv<<u+1<<' ';
Bv<<'\n';
RT 0;
}
A repairPaths=H(){if(m<n-20)RT;
VI mate BB,seen BB,CH BB;
A match=H(A&&SE,T,BY)->BL{fv if(seen[v]!=id){seen[v]=id;
if(Cd<0||SE(SE,Cd,id)){Cd=u;
RT tr;
}}
RT FA;
};
Cs match(match,u,u);
FV if(Cd>=0)CH[Cd]=v;
Q<Q<I>>paths;
VI UN,OW(n),index(n);
I CO=1;
for(I RO:topo)if(mate[RO]<0){VI PA;
for(T=RO;u>=0;u=CH[u]){OW[u]=I(paths SI);
index[u]=Ca;
PA PU;
}
UN.pb(CO);
if(CO>2000000/(1+Ca))RT;
CO*=1+Ca;
paths.pb(Bh(PA));
}
I w=I(paths SI);
VL CT(CO,BU+1),ctx(CO);
VI LA(CO,-1),taken(w);
CT[0]=0;
ctx[0]=BZ;
E Av=M(stop,CL+Ax(430));
for(I s=0;s<CO-1;++s){if((s&2047)==0&&By)RT;
if(CT[s]>BU)NX;
I Y=1;
for(AH=0;k<w;++k){taken[k]=s/UN[k]%(1+I(paths[k]SI));
Y+=taken[k];
}
for(AH=0;k<w;++k){if(taken[k]==I(paths[k]SI))NX;
T=paths[k][taken[k]];
if(Y<AB||Y>AU)NX;
BL ok=tr;
Bg if(taken[OW[v]]<=index[v]){ok=FA;
BR;
}
if(!ok)NX;
Aa=s+UN[k];
LL VA=CT[s]+ctx[s]*AO+AF*a[u].pout;
if(VA<CT[t]){CT[t]=VA;
ctx[t]=ctx[s]+AF;
LA[t]=u;
}}}
if(CT.BA()>BU)RT;
VI OD(n);
I s=CO-1;
DD{OD[i]=LA[s];
s-=UN[OW[OD[i]]];
}
RR(ev);
};
if(rb>BU)repairPaths();
Q<BJ>Bo;
I TK=-1,traceCut=0;
A decode=H(){if(n>500)RT;
I cnt[3][201]={};
B hit[3][201]={},sum=0,sq=0;
A KE=H(T,AC,AH){E&e=arcs Ar;
RT I(k==0?e.GN:(k==1?0:e.GN)+100*(1-e.RK));
};
FU FV if(u!=v){A&x=a[u];
A&y=a[v];
I overlap=M(x.RI+1,y.RI)-MX(x.LE+1,y.LE)+1;
I area=(XR+1)*(y.RI-y.LE+1);
B w=S clamp(B(n*overlap)/area,0.,8.);
sum+=w;
sq+=w*w;
for(AH=0;k<3;++k){Aa=KE(u,v,k);
++cnt[k][t];
hit[k][t]+=w;
}}
B mean=sum/(n*At),var=sq/(n*At)-mean*mean;
B HI=5.;
I kind=-1,CU=0;
for(AH=0;k<3;++k){I d=0;
B s=0;
for(Aa=200;t>0;--t){if(!cnt[k][t])NX;
d+=cnt[k][t];
s+=hit[k][t];
if(d>32*n)BR;
if(d<n/2)NX;
B z=(s-d*mean)/Cb(d*MX(.01,var));
I gap=1;
WH(gap<t&&!cnt[k][t-gap])++gap;
z*=1.+.025*M(20,gap-1);
if(z>HI)HI=z,kind=k,CU=t;
}}
if(kind<0&&var<.01){I d=0;
for(Aa=100;t>0&&d<=2*n;--t){d+=cnt[0][t];
if(d>=n-1&&d<=2*n){kind=0;
CU=t;
BR;
}}}
if(kind<0)RT;
if(HI>5&&HI<3*Cb(n))TK=kind;
traceCut=CU;
I pins=0;
for(A&x:a)pins+=x.LE==x.RI;
if(n>=280&&HI>6&&HI<3*Cb(n)&&pins<=n/50)Bo.assign(n*n,0);
Q<Q<I>>in(n),o(n),live(n);
FU{for(AM=AB-1;j<AU;++j)live[j]PU;
FV if(UV<DL&&KE(u,v,kind)>=CU){o[u].pb(v);
in[v]PU;
if(!Bo EM)Bo Ar=1;
}}
I ra=0;
for(A&x:RW)if(XR<n-1)ra=MX(ra,(XR+1)/2);
ra+=2+ra/25;
VI AD(n),HP(n);
FU{A&x=RW[u];
As=AB-1;
HP[u]=AU-1;
if(XR<n-1){As=MX(As,x.RI-ra-1);
HP[u]=M(HP[u],x.LE+ra-1);
}}
using AW=S bitset<500>;
Q<AW>pr AN;
FJ pr[AE]=pr[j],pr[AE].set(j);
A Av=CL+Ax(105);
A so=H(A&&SE,Q<AW>d,I AS)->BL{I LA=n*n+1;
VI CV BB,afterOf BB;
for(I Ab=0;Ab<100;++Ab){if(By)RT FA;
AW any,multi,Ad;
I TO=0,branch=-1,few=n+1;
FU{AH=DU.CO();
if(!k)RT FA;
TO+=k;
if(k==1){if((Ad&DU).any())RT FA;
Ad|=DU;
}
else if(k<few)branch=u,few=k;
multi|=any&DU;
any|=DU;
}
if(I(any.CO())!=n)RT FA;
if(TO==n){VI p(n);
FU p[DU.CW()]=u;
Bu if(DU.CW()>=d[v].CW())RT FA;
A c=EV(p);
if(c.CT>BU)RT FA;
RR(c);
RT tr;
}
if(LA==TO){if(AS>=36||TO>80*n)RT FA;
for(AM=d[branch].CW();j<n;j=d[branch]._Find_next(j)){if(By)RT FA;
A TR=d;
TR[branch].reset().set(j);
if(SE(SE,Bh(TR),AS+1))RT tr;
}
RT FA;
}
LA=TO;
FU{if((DU&~multi).any()){DU&=~multi;
if(DU.CO()>1)RT FA;
}
if(DU.CO()>1)DU&=~Ad;
}
Cs{AM=DU.CW();
if(j>=n)RT FA;
fv d[v]&=~pr[AE];
}
DD{T=topo[i],j=AU-1;
WH(j>=0&&!DU[j])--j;
if(j<0)RT FA;
Bg d[v]&=pr[j];
}
Cs{AW AR,af;
AR.set(0);
af.set At;
I pred=-1,succ=-1;
A add=[](I&id,T){id=id==-1?u:-2;
};
for(AC:in[u])if(afterOf[v]<0||afterOf[v]==u){A t=d[v]<<1;
if((DU&t).any())add(pred,v),AR|=t;
}
for(AC:o[u])if(CV[v]<0||CV[v]==u){A t=d[v]>>1;
if((DU&t).any())add(succ,v),af|=t;
}
DU&=AR&af;
if(pred>=0&&!DU[0]){d[pred]&=DU>>1;
if(afterOf[pred]<0)afterOf[pred]=u,LA=n*n+1;
}
if(succ>=0&&!DU[n-1]){d[succ]&=DU<<1;
if(CV[succ]<0)CV[succ]=u,LA=n*n+1;
}}}
RT FA;
};
I tails=0;
for(A&Z:o)tails+=Z EM;
for(I mode=0;mode<2&&tails<=1;++mode){Q<AW>d(n);
FU{DU=pr[AU]&~pr[AB-1];
if(!mode){if(As>HP[u]){DU.reset();
BR;
}
DU&=pr[HP[u]+1]&~pr[As];
}}
if(so(so,Bh(d),0))RT;
}};
decode();
A isStrong=Cw{RT Bo EM?BH>45:Bo Ar!=0;
};
Q<S pair<I,I>>Bz;
I ac=0,Bb=0;
for(T=0;u<n&&Bb<=8*n;++u){FV Bb+=isStrong(u,v);
BL has=FA;
FV if(isStrong(u,v)&&UV<DL){Cv;
has=tr;
}
ac+=has;
}
I Ad=0,narrow=0;
for(E&v:a){Ad+=v.LE==v.RI;
narrow+=v.RI-v.LE<=2;
}
co pinned=Ad||narrow>n/25;
co SM=(m||!Bo EM||(pinned&&Bj))&&ac*2>=n&&Bb<=8*n;
CI PI=n+1;
VI AX(PI*PI);
FU FV AX[u*PI+v]=I(BH*1000+.5)*4096+I(ri*1000+.5);
AL Gap{LL o,G;
I Z,TA,LO,Bc;
};
VI desired AN;
B lr=riskScale;
I RP=I(lr*16+.5);
Q<Gap>GP AN;
A BT=H(C VI&p,AK,I r){I Z=(l?p[l-1]:n)*PI;
LL o=GA.o,G=GA.G;
for(IN=l;i<=r;++i){AC=i<n?pi:n;
CI LO=AX[Z+v],aim=i&&i<n?desired[p Ah]:0;
CI Bc=aim?((aim>>12)-(LO>>12))*16-RP*((aim&4095)-(LO&4095)):0;
GP[i]={o,G,Z,v,LO,Bc};
if(i<r){AI=i;
o+=Ay;
G+=Az;
Z=v*PI;
}}};
if(rb>BU){E Av=CL+Ax(45);
VI lo(n),hi(n);
WH(rb>BU&&CL<Av){A&p=RB.p;
BT(p,0,n);
fi{T=pi;
lo[i]=AB-1;
hi[i]=AU-1;
Bg lo[i]=MX(lo[i],AI+1);
fv hi[i]=M(hi[i],AI-1);
}
LL bestChange=0;
AK=-1,r=-1;
fi{E&u=a[pi];
for(AM=AA;j<=hi[i];++j)if(lo[j]<=i){E&v=a[PJ];
Bi=v.o*u.G-u.o*v.G+(v.o-u.o)*(GP[j].G-GP[AA].G)+(u.G-v.G)*(GP[j].o-GP[AA].o);
if(dc<bestChange)bestChange=dc,l=i,r=j;
}}
if(l<0)BR;
sw(p[l],p[r]);
RB=EV(p);
}}
un rs=22736231;
A X=H(un BO){rs^=rs<<13;
rs^=rs>>17;
rs^=rs<<5;
RT I((Ag(rs)*BO)>>32);
};
B logProb[8192];
for(AQ;i<8192;++i)logProb[i]=S log((i+.5)/8192);
CD IB=1./BU;
B WP=0.;
A tryRotate=H(RC&N,AK,I W,I r,Move change,B An)CC((noinline)){E[DC,DG,dr]=change;
CD OQ=qs;
CD NQ=OQ+DG;
CD pe=B(DC)*IB+.002*dr;
I walls=0,released=0;
A pressure=H(T,I old,I DE){if(old<DE){walls+=DE+1>=AU&&old+1<AU;
released+=old-1<=AB&&DE-1>AB;
}
else{walls+=DE-1<=AB&&old-1>AB;
released+=old+1>=AU&&DE+1<AU;
}};
for(IN=l;i<W;++i){T=N.pi;
if(AA+r-W>AU)RT;
if(WP)pressure(u,AA,AA+r-W);
if(W-l<=r-W)fv if(AI>=W&&AI<r)RT;
}
for(AM=W;j<r;++j){AC=N.PJ;
if(AE-(W-l)<Al)RT;
if(WP)pressure(v,AE,AE-(W-l));
if(W-l>r-W)for(T:Au[v])if(PO>=l&&PO<W)RT;
}
CD delta=OQ>0&&NQ>0?S log(NQ/OQ)-pe:OB(N.CT+DC,N.g+DG,N.e+dr)-N.f;
if(N.AV&&delta<An+WP*M(2,walls-released))RT;
S Bm(N.PB+l,N.PB+W,N.PB+r);
BT(N.p,l,r);
N.CT+=DC;
N.g+=DG;
N.e+=dr;
N.f=OQ>0&&NQ>0?N.f+delta:OB(N.CT,N.g,N.e);
RR(N);
};
co Ae=n>=200&&!pinned&&m&&(m>=2*n||n>=250);
VI sale AN,bid AN;
I HO=-1;
CA B forgive=.65/16000.;
A RM=H(RC&N,AK,I W,I r,B TE)CC((al)){AY DC=(ga.o-GP[W].o)*(GP[W].G-GA.G)-(GP[W].o-GA.o)*(ga.G-GP[W].G);
if(N.AV&&N.CT+DC>BU)RT;
E&x=GA;
E&y=GP[W];
E&z=ga;
CI xy=AX[x.Z+y.TA],yz=AX[y.Z+z.TA],zx=AX[z.Z+x.TA];
CI more=xy+yz+zx;
CI less=x.LO+y.LO+z.LO;
CD DG=mo*.001;
CD dr=MO*.001;
CD OQ=qs;
CD PR=B(DC)*IB;
CD pe=PR+0.002*dr;
CD An=TP;
if(N.CT>BU){if(-PR<An*.04)RT;
}
else if(OQ>0&&DG<(pe+An)*OQ)RT;
tryRotate(N,l,W,r,{DC,DG,dr},An);
};
CI fanout=M(16,n-1);
AL Picks{un SH ids[16],CO;
I si()C{RT CO;
}
BL empty()C{RT!CO;
}
I operator[](AJ)C{RT ids[x];
}};
Q<Picks>Bl(n),Aw(n);
A rankLinks=H(B fee){for(A&Z:Aw)Z.CO=0;
Q<CM<FL,16>>bestIn(n);
VI lo(n),hi(n);
VD ME(n);
if(fee&&Ae){FU lo[u]=AB-1,Bk=AU;
Bu{lo[v]=MX(lo[v],PO+1);
Bk=M(Bk,AI);
}}
FU{VI Z;
FV if(UV<DL)Z.pb(v);
for(AC:Z){ME[v]=BH-lr*ri;
if(fee){E&x=GP[PO+1],&y=GP[AI];
LL d=y.o-x.o,b=y.G-x.G;
if(!Ae){ME[v]-=fee*MX(0LL,M(Ay*b-Az*d,AO*d-AF*b));
NX;
}
IN=PO+1,j=AI;
LL cv=Ay*b-Az*d,cu=AO*d-AF*b;
BL av=i<j?lo[v]<=i:hi[v]>=i,au=i<j?Bk>=j:lo[u]<=j;
ME[v]-=(6.*CQ(i-j)/(CQ(i-j)+5.))+fee*MX(0LL,av==au?M(cv,cu):av?cv:cu);
if(!av&&!au)ME[v]-=15.;
}}
CI CO=M(fanout,ai(Z SI));
S CX(Z BE,Z BE+CO,Z.ed,Ct{RT ME[x]>ME[y];});
li.CO=CO;
S copy_n(Z BE,CO,li.ids);
if(CO)desired[u]=AX[u*PI+Z[0]];
if(fee&&Ae)for(AC:Z){A&p=Aw[v];
A&J=bestIn[v];
AH=p.CO;
if(k==16){if(ME[v]<=J[k-1])NX;
--k;
}
else++p.CO;
WH(k&&ME[v]>J[k-1]){p.ids[k]=p.ids[k-1];
J[k]=J[k-1];
--k;
}
p.ids[k]=u;
J[k]=ME[v];
}}};
rankLinks(0);
AL Cell{B J[2];
BJ pa[2];
};
Q<Cell>table;
VI Ao(n),index(n),ne(n);
A interleave=H(C RC&ba,I WD){VI BV[2];
VL sums[2]={{0},{0}};
I side=refRng()&1,BG=0;
for(T:ba.p){if(!BG){BG=1+ai(refRng()%WD);
side^=1;
}--BG;
Ao[u]=side;
index[u]=ai(BV[side]SI)+1;
BV[side]PU;
sums[side].pb(sums[side].BA()+AF);
}
for(T:ba.p){ne[u]=0;
Bg if(Ao[v]!=Ao[u])ne[u]=MX(ne[u],index[v]);
}
CI rows=ai(BV[0]SI)+1;
CI cols=ai(BV[1]SI)+1;
table.BQ(rows*cols);
BM=MX(1.0,QS+ba.g);
co repair=ba.CT>BU;
A ED=Cw{RT repair?0.0:BH/SC-0.002*ri;
};
CD Ci=-1e90;
for(AQ;i<rows;++i){for(BC;j<cols;++j){Cell&DE=table[i*cols+j];
DE.J[0]=DE.J[1]=Ci;
CI Y=i+j;
if(!Y)NX;
AY sum=BZ+sums[0][i]+sums[1][j];
for(AH=0;k<2;++k){I CO=k?j:i;
if(!CO)NX;
T=BV[k][CO-1];
if(ne[u]>Y-CO||Y<AB||Y>AU)NX;
CD PR=B(AO*(sum-AF))/BU;
if(Y==1){DE.J[k]=-PR;
DE.pa[k]=0;
NX;
}
AJ=i-(k==0),y=j-(k==1);
C Cell&src=table[x*cols+y];
for(I LA=0;LA<2;++LA){if(src.J[LA]==Ci)NX;
CI v=BV[LA][(LA?y:x)-1];
CD J=src.J[LA]+ED(v,u)-PR;
if(J>DE.J[k]){DE.J[k]=J;
DE.pa[k]=as<BJ>(LA);
}}}}}
for(I EN=0;EN<2;++EN){if(table.BA().J[EN]==Ci)NX;
IN=rows-1,j=cols-1,k=EN;
VI OD(n);
for(Aa=n-1;t>=0;--t){I LA=table[i*cols+j].pa[k];
OD[t]=k?BV[1][--j]:BV[0][--i];
k=LA;
}
RR(ev);
}};
co OG=m==0&&n>=128&&(Bb>8*n||ac==0)&&rb<BU*.94&&S all_of(a BE,a.ed,H ca{RT x.LE==1&&x.RI==n;});
co swapMode=S CY(a BE,a.ed,H ca{RT XR<n/2;})>n/6;
co an=S CY(a BE,a.ed,[]ca{RT x.LE==x.RI;})>n/50;
A SF=H(RC&c,AK,I r,B TE,I chosenLength=0){if(l==n||l==r)RT;
if(l>r)sw(l,r);
CI cap=M({r-l,n-r,10});
I LN=1;
if(chosenLength)LN=chosenLength;
else if(DR){BM=.002*(QS+c.g);
A strength=H(I at){T=CP[at-1],v=CP[at];
RT BH-SC*ri;
};
for(;LN<cap;++LN){if(MX(strength(l+LN),strength(r+LN))<.91*c.g/At)BR;
if(!X(5))BR;
}}
else if(!X(3))LN=1+X(cap);
CI x=l+LN,y=r+LN;
AY b=GP[x].o-GA.o,d=GP[y].o-ga.o;
AY bp=GP[x].G-GA.G,dp=GP[y].G-ga.G;
AY dc=d*bp-b*dp+(d-b)*(ga.G-GP[x].G)+(bp-dp)*(ga.o-GP[x].o);
if(c.BN>BU)RT;
A ED=CK{RT AX[GP[i].Z+GP[j].TA];
};
I more=ED(l,r)+ED(x,y),less=GA.LO+GP[y].LO+GP[x].LO;
if(x==r)more+=ED(y,l);
else{more+=ED(y,x)+ED(r,l);
less+=ga.LO;
}
CD dg=mo*.001;
CD de=MO*.001;
CD q=QS+c.g,pe=dc*IB+.002*de;
CD LI=TP;
if(q<=0||dg<=-q||dg<q*(pe+LI))RT;
B delta=S log1p(dg/q)-pe;
if(delta<LI)RT;
for(AH=0;k<LN;++k){T=CP[l+k],v=CP[r+k];
if(r+k+1>AU||l+k+1<Al)RT;
for(I w:Bf)if(PS[w]>=x&&PS[w]<y)RT;
for(I w:Au[v])if(PS[w]>=l&&PS[w]<r)RT;
}
S swap_ranges(c.PB+l,c.PB+x,c.PB+r);
BT(CP,l,y);
c.CT+=dc;
c.g+=dg;
c.e+=de;
c.f+=delta;
RR(c);
};
A completeArc=H(RC&c,IN,B TE){T=c.pi;
if(li EM)RT;
CI j=PS[li[X(li SI)]];
if(j==AA)RT;
I LE=-1,split=0,RI=0;
B be=-1e100;
BM=QS+c.g;
CD RP=.002*SC,costPrice=1000*SC*IB;
A tryCut=H(AK,I m,I r){if(l>=m||m>=r)RT;
if(DP)RT;
Bi=(ga.o-GP[m].o)*(GP[m].G-GA.G)-(GP[m].o-GA.o)*(ga.G-GP[m].G);
if(c.BN>BU)RT;
E&x=GA;
E&y=GP[m];
E&z=ga;
CI more=AX[x.Z+y.TA]+AX[y.Z+z.TA]+AX[z.Z+x.TA];
CI less=x.LO+y.LO+z.LO;
B KE=mo-RP*MO-costPrice*dc;
if(KE>be)be=KE,LE=l,split=m,RI=r;
};
if(i<j){if(a[CP[j]].LE<=i+2){for(I z=AE;z<=M(n,j+3);++z){if(a[CP[z-1]].LE>z-(j-i-1))BR;
tryCut(AA,j,z);
}}
if(AU>=j){for(I z=i;z>=MX(0,i-2);--z){if(a[CP[z]].RI<z+j-i)BR;
tryCut(z,AA,j);
}}}
else{for(AH=1;k<=M(i-j,3);++k){tryCut(j,j+k,AA);
if(AA-k>j+3)tryCut(j,AA-k,AA);
}}
AC=CP[j];
if(LE>=0)RM(c,LE,split,RI,TE);
if(swapMode&&PO==i&&AI==j&&AA<n&&Al<=i+2&&i+2<=BX&&a[CP[AA]].LE<=AE&&AE<=a[CP[AA]].RI)SF(c,AA,j,TE);
};
A proposeLink=H(RC&N,IN,B TE,un BI){E&Z=Bl[N.pi];
if(Z EM)RT;
CI j=PS[Z[an?X(Z SI):I((BI&255)*Z SI>>8)]];
if(j==AA)RT;
CI LN=an?(X(3)?1:2+X(6)):MX(1,I(((BI>>8)&255)*18>>8)-10);
co Aj=an?DR:(BI&65536);
if(j>i){if(Aj)RM(N,AA,j,M(n,j+LN),TE);
else RM(N,MX(0,AA-LN),AA,j,TE);
}
else{CI si=M(LN,i-j);
RM(N,j,Aj?j+si:AA-si,AA,TE);
}};
A chase=H(RC&c,IN,B TE,un BI,I FO){BL BA=FO>=0&&(!(BI>>31))&&!Aw[CP[AA]]EM;
I Bp=CP[i+BA];
E&Z=BA?Aw[Bp]:Bl[Bp];
if(Z EM)RT;
I AG=BI&255;
if(BI&(1u<<17))AG=AG*AG>>8;
I TA=Z[AG*Z SI>>8];
if(BI&(1u<<18)){I w=Z[((BI>>19)&255)*Z SI>>8];
A Ap=H(I h){AM=PS[h]+BA;
if(j==AA)RT-10000000;
I added=BA?AX[h*PI+Bp]:AX[Bp*PI+h],LO=GP[j].LO;
RT((added>>12)-(LO>>12))*16-RP*((added&4095)-(LO&4095));
};
if(Ap(w)>Ap(TA))TA=w;
}
T=BA?TA:Bp,v=BA?Bp:TA;
if(BA)i=PO;
AJ=AA,y=AI;
if(x==y)RT;
E&LE=GP[x];
E&RI=GP[y];
AY d=RI.o-LE.o,b=RI.G-LE.G;
CD QU=QS+c.g;
CI xy=AX[LE.Z+RI.TA];
A VA=H(I ED){RT(ED>>12)*16-RP*(ED&4095);
};
A worth=H(I CU,I ED,I to){RT CU&&to<n?VA(ED)-sale[CP[CU-1]]-bid[to]:2000000;
};
CI benefit=worth(x,xy,RI.TA);
CI prior=FO<0?0:worth(FO,GP[FO].LO,GP[FO].TA);
A AZ=H(AK,I W,I r,I z)CC((al)){if(FO<0||QU<=0){RM(c,l,W,r,TE);
RT;
}
E&EN=GP[z];
Bi=(EN.o-RI.o)*b-(EN.G-RI.G)*d;
if(c.BN>BU)RT;
I yz=AX[RI.Z+EN.TA],zx=AX[EN.Z+LE.TA];
I more=xy+yz+zx,less=LE.LO+RI.LO+EN.LO;
B dg=mo*.001;
B de=MO*.001;
B LI=TP;
I v1=worth(y,yz,EN.TA),v2=worth(z,zx,LE.TA);
I WE=M({benefit,v1,v2}),debt=WE-prior;
if(dg<(dc*IB+.002*de+LI)*QU+debt*forgive)RT;
I old=CP[l];
tryRotate(c,l,W,r,{dc,dg,de},LI+debt*forgive/QU);
if(CP[l]!=old){T=l==x?benefit:l==y?v1:v2;
AC=W==x?benefit:W==y?v1:v2;
HO=CP[(WE==u?l:WE==v?r:l+r-W)-1];
}};
if(FO>=0){un seed=BI*2654435761U;
for(Aa=0;t<2;++t){BL pull=(t&1);
if(pull?x==n:y==0)NX;
E&OT=pull?Aw[CP[x]]:Bl[CP[y-1]];
I si=OT SI;
if(!si)NX;
I z=PS[OT[(seed>>24)*si>>8]]+pull;
seed=seed*1664525U+1013904223;
if(z==x||z==y)NX;
if(x<y?z>x&&z<y:z<y||z>x)NX;
AK=M({x,y,z}),r=MX({x,y,z}),m=x+y+z-l-r;
if(M(m-l,r-m)>7||DP)NX;
AZ(l,m,r,z);
if(PO!=i||AI!=y)RT;
}}
AH=2+I(((BI>>8)&255)*3>>8);
if(x<y){if(Al<=x+1){AZ(x,y,y+1,y+1);
if(AI!=y)RT;
if(y+k<=n)AZ(x,y,y+k,y+k);
if(AI!=y)RT;
}
if(AU>=y){AZ(i,x,y,i);
if(PO!=i)RT;
if(x>=k)AZ(x-k,x,y,x-k);
if(PO!=i)RT;
}}
else{AZ(y,y+1,x,y+1);
if(PO!=i)RT;
if(x-y>2)AZ(y,x-1,x,x-1);
if(PO!=i)RT;
if(y+k<x-1){AZ(y,y+k,x,y+k);
if(PO!=i)RT;
if(x-k!=y+k)AZ(y,x-k,x,x-k);
if(PO!=i)RT;
}}
if(swapMode&&x<n&&Al<=x+1&&x+1<=BX&&a[CP[x]].LE<=y+1&&y+1<=a[CP[x]].RI)SF(c,x,y,TE);
};
CI NF=S CY(a BE,a.ed,[]ca{RT XR<=8;});
H(){if(n<100||(!an&&NF*12<n))RT;
E Av=CL+Ax(260);
using V=VI;
using D=VD;
Q<V>to(n),BA(n),slots(n);
V Ad BB;
if(TK<0)RT;
A support=Cw{RT I(TK==0?BH:(TK==1?0:BH)+100*(1-ri))>=traceCut;
};
I CO=0,holes=0;
FU{if(AB==AU)Ad[AB-1]=u;
FV if(u!=v&&support(u,v)&&!BP Ar&&AB<BX&&Al<=AU+1){to[u].pb(v);
BA[v]PU;
if(++CO>16*n)RT;
}}
FU holes+=to[u]EM+BA[u]EM;
if(holes*20>n)RT;
I solved=0;
for(AM=1;j<n;++j){T=RB.p[j-1],v=RB.PJ;
solved+=support(u,v);
}
if(Bj&&solved*100>=99*At)RT;
I rad=0;
for(A&x:RW)if(XR<n-1)rad=MX(rad,(XR+1)/2);
rad+=1+rad/30;
D prob(n*n),UN(n,1),f(n*n),b(n*n),pr(n*n),prior(n*n,1);
FU UN[u]=S pow(B(AU-AB+1),-0.6);
FJ FU if(AB<=AE&&AE<=AU&&(Ad[j]<0||u==Ad[j])){slots[j]PU;
A&x=RW[u];
if(XR<n-1&&(x.RI-rad>AE||x.LE+rad<AE))Cr=.001;
if(XR>=2&&((x.LE>1&&AE==x.LE)||(x.RI<n&&AE==x.RI)))Cr*=.02;
prob[j*n+u]=UN[u]*Cr;
}
for(I iter=0;iter<64&&CL<Av;++iter){B WE=.0001/(1+iter);
for(I RE=0;RE<2;++RE){E&graph=RE?to:BA;
D&z=RE?b:f;
FK{AM=RE?n-1-k:k,t=j*n,h=t+(RE?n:-n);
B sum=0;
fu{B x=WE;
if(k)for(AC:graph[u])x+=z[h+v];
sum+=z[t+u]=x*prob[t+u];
}
fu z[t+u]/=sum;
}}
V due AN,deg=Bn,PA;
for(A&u:a)++due[u.RI];
D mass(n);
FJ{Aa=j*n;
B sum=0;
fu sum+=f[t+u]=f[t+u]*b[t+u]/prob[t+u];
fu mass[u]+=f[t+u]/=sum;
Cc(mass BE,mass.ed,pr BE+t);
if(Ca!=j)NX;
I LI=n,x=-1,s=0;
for(AH=AE;k<=n;++k)if((s+=due[k])==k-j){LI=k;
BR;
}
B HI=-1;
fu if(!deg[u]&&AU<=LI){B J=f[t+u];
if(j&&iter%3){AC=PA.BA();
J*=support(v,u)?20:1;
}
if(J>HI)HI=J,x=u;
}
if(x<0)NX;
PA.pb(x);
--due[a[x].RI];
deg[x]=-1;
for(AC:NE[x])--deg[v];
}
if(Ca==n)RR(EV(PA));
FU UN[u]=S clamp(UN[u]/Cb(mass[u]+1e-8),1e-5,1e5);
FJ fu{B Cj=1;
Bg Cj*=pr[(j-1)*n+v]/mass[v];
fv Cj*=1-pr[j*n+v]/mass[v];
prob[j*n+u]=Cr*UN[u]*Cb(MX(1e-10,Cj))*S pow(1./MX(.001,1-f[j*n+u]/mass[u]),0.65);
}}}();
co useBand=an||(m>=n&&Bb>8*n);
co us=!OG;
co across=an||pinned||NF*12>=n;
CI seamSlice=an?800:SM?760:2680;
E CE=CN(4480);
A BS=CE-Ax(an?440:useBand?440:0);
co light=n>=128&&(Bb>8*n||!ac)&&!an&&m*2<=n&&rb<BU*.98&&S CY(a BE,a.ed,H ca{RT XR<.65*n;})<=n/3;
I zeros=0;
if(SM)fi FJ zeros+=GN[i][j]<=0;
co disconnected=zeros*100>45*n*n;
E SS=CN(OG?210:light?1080:SM?(an?2410:disconnected?1320:475):an?2370:us?(n>=280&&NF*12>=n?520:920):2870);
if(SM){CI pairs=ai(Bz SI);
for(AQ;i<pairs;++i){E[u,v]=Bz[i];
B VA=BH-riskScale*ri;
if(VA>70)Cv;
if(VA>80)Cv;
if(VA>85)Cv;
}
un st=16704889;
A AG=H(I LI){st^=st<<13;
st^=st>>17;
st^=st<<5;
RT I((Ag(st)*LI)>>32);
};
DS{RC cur=RB;
BT(cur.p,0,n);
A Bq=H(I b){RT b&&b<n&&isStrong(cur.p[b-1],cur.p[b]);
};
A head=H(I b){WH(Bq(b))--b;
RT b;
};
A ta=H(I b){WH(Bq(b))++b;
RT b;
};
A switchEnd=H(IN,AM,BL backward,B TE){if(i==j)RT;
if(backward)--i,--j;
if(i<0||i==n||j<0||j==n)RT;
E&a1=a[cur.pi];
E&a2=a[cur.PJ];
if(a1.LE>AE||a1.RI<AE||a2.LE>AA||a2.RI<AA)RT;
I LN=1;
if(AG(5)){CI cap=M(CQ(i-j),backward?M(i,j)+1:n-MX(i,j));
if(backward){WH(LN<cap&&(Bq(AA-LN)||Bq(AE-LN)))++LN;
i-=LN-1;
j-=LN-1;
}
else{WH(LN<cap&&(Bq(i+LN)||Bq(j+LN)))++LN;
}}
SF(cur,i,j,1.3*TE,LN);
};
CD upper=run?(run%3==1?.12:run%3==2?.19:.24):.36;
DN{CD TE=upper*S pow((run?.021:.006)/upper,phase/99.)/n;
for(I it=0;it<(run?58:24)*n;++it){if(AG(4)){E[u,v]=Bz[AG(Bz SI)];
CI x=PO+1,y=AI;
if(x==y)NX;
if(pinned&&cur.AV&&AG(3)){switchEnd(x,y,AG(2),TE);
NX;
}
if(x<y){if(AG(2)){I z=AG(4)?ta(y+1):M(n,y+1+AG(5));
RM(cur,x,y,z,TE);
}
else{I z=AG(4)?head(x-1):MX(0,x-1-AG(5));
RM(cur,z,x,y,TE);
}}
else{I z=AG(2)?ta(y+1):head(x-1);
if(z<=y||z>=x||!AG(4))z=y+1+AG(x-y-1);
RM(cur,y,z,x,TE);
}}
else{IN=AG(n);
AM=AG(3)?S clamp(i+AG(51)-25,0,n-1):AG(n);
if(i>j)sw(i,j);
if(i==j)NX;
if(pinned&&cur.AV&&AG(5)){switchEnd(i,j,AG(2),TE);
NX;
}
AK=head(i),r=ta(AE);
I W=AG(2)?ta(AA):head(j);
if(l<W&&W<r)RM(cur,l,W,r,TE);
}}}}}
A selectCut=H(Ag BI){IN=I((BI&65535)*n>>16);
AH=I(((BI>>16)&65535)*n>>16);
RT((BI>>56)>=85)&(GP[k+1].Bc>GP[AA].Bc)?k:i;
};
Ag Bd=0x61af29d813c710d5ULL;
A word=H(){Bd^=Bd>>12;
Bd^=Bd<<25;
Bd^=Bd>>27;
RT Bd*0x2545F4914F6CDD1DULL;
};
co evolve=useBand&&!an&&n>=100;
Q<RC>AT;
VI mateNext(n);
A markEdges=H(C RC&c){Co mateNext[CP Ah]=c.pi;
mateNext[CP.BA()]=-1;
};
A distinct=H(C RC&c){I ne=MX(3,n/12);
Co if(mateNext[CP Ah]!=c.pi&&!--ne)RT tr;
RT FA;
};
A offer=H(C RC&c){if(c.CT>BU)RT;
markEdges(c);
A it=AT BE;
WH(it!=AT.ed&&it->f>=c.f){if(!distinct(*it))RT;
++it;
}
it=AT.insert(it,c);
AT.erase(S remove_if(it+1,AT.ed,H(E&x){RT!distinct(x);}),AT.ed);
if(AT SI>8)AT.CS();
};
A partner=H(C RC&champion)->I{markEdges(champion);
BY[8],CO=0;
for(AQ;i<I(AT SI);++i)if(distinct(AT[i]))id[CO++]=i;
RT CO?id[M(X(CO),X(CO))]:-1;
};
E guidedStart=CN(160);
DS{co GU=Ae&&Bj?run>0:CL>=guidedStart;
if(GU){for(I z=0;z<3&&CL<SS;++z)interleave(RB,2+z*3);
}
RC N=(!Ae||rb>BU)&&run%(GU?9:4)==3?RS[X(RS SI)]:RB;
BT(N.p,0,n);
if(!an&&GU&&N.AV&&m&&(Ae||run%3==1)){lr=.002*(qs);
RP=I(lr*16+.5);
rankLinks((N.CT>=.99*BU?3.:1.)*(qs)*IB);
if(Ae)FU{A UN=CK{AC=AX[i*PI+j];
RT MX(0,(v>>12)*16-RP*(v&4095));
};
I top=M(2,li SI-1),k=M(2,Aw[u]SI-1);
sale[u]=top<0?0:UN(u,li[top])/2;
bid[u]=k<0?0:UN(Aw[u][k],u)/2;
}
BT(N.p,0,n);
}
co volley=m&&(m>=2*n||n>=250);
CI batch=(an?62:volley?150:96)*n+420;
CD initialTemp=GU&&((Ae&&Bj)||run%9!=3)?(Ae&&run>=2?.06:run%3?.105:.164):(run%2?0.16:0.28);
DN{CD TE=initialTemp*S pow(GU?(Ae?.115:.145):.032,phase/99.)/n*(GU&&Ae?.84:1.);
WP=(Ae&&GU&&m>=2*n)?(.75)*TE:0.;
for(I it=0;it<batch;++it){if((an||NF*12>=n)&&N.AV&&X(4)){IN=X(n),j;
if(GU&&DR&&!Bl[N.pi]EM){E&Z=Bl[N.pi];
j=PS[Z[X(Z SI)]];
if(DR)++i;
else if(--j<0)NX;
if(i==n)NX;
}
else{j=X(4)?i+X(61)-30:X(n);
if(j<0||j>=n)NX;
}
E&u=a[N.pi];
E&v=a[N.PJ];
if(u.LE<=AE&&u.RI>=AE&&v.LE<=AA&&v.RI>=AA)SF(N,i,j,TE);
NX;
}
if(an){if(GU&&DR){IN=X(n);
if(X(3)){A Bc=H(AM){T=N.PJ;
if(AE==n||li EM)RT 0.;
E&x=arcs[u*n+li[0]];
E&y=arcs[u*n+N.p[AE]];
RT x.GN-y.GN-.002*(qs)*(x.RK-y.RK);
};
AH=X(n);
if(Bc(k)>Bc(i))i=k;
}
if(N.AV&&!X(3))completeArc(N,i,TE);
else proposeLink(N,i,TE,0);
}
else{I LN=1;
if(!X(3))LN+=X(8);
I gap=1+X(M(n-LN,!X(3)?n:24));
AK=X(n-LN-gap+1);
RM(N,l,l+(DR?LN:gap),l+LN+gap,TE);
}
NX;
}
if(GU&&(it&8)){A BI=word();
I CU=selectCut(BI);
if(volley){I FO=-1;
if(Ae&&N.AV){if(HO>=0&&(BI&31)&&PS[HO]+1<n)CU=PS[HO];
else HO=-1;
if(CU+1<n)FO=CU+1;
}
chase(N,CU,TE,un(BI>>32),FO);
it+=2;
}
else if(N.AV&&it%3==0)completeArc(N,CU,TE);
else proposeLink(N,CU,TE,un(BI>>32));
NX;
}
E BI=word();
CI ll=MX(1,I((BI&255)*24>>8)-15);
CI CO=M(8,batch-it);
CI SP=n-ll-CO+1;
CI ra=(BI&0xff00)<0x5500?SP:M(SP,25-CO);
CI gap=1+I(((BI>>16)&65535)*ra>>16);
CI l=I(((BI>>32)&65535)*(SP-gap+1)>>16);
I r=l+ll+gap;
if(BI>>63){for(AH=0;k<CO;++k)RM(N,l,l+ll,r+k,TE);
}
else{r+=CO-1;
for(AH=0;k<CO;++k)RM(N,l+k,r-ll,r,TE);
}
it+=CO-1;
}}
if(evolve){offer(N);
offer(RB);
}}
E finish=SS+Ax(200);
CI ST=n+1;
VL o(ST),G(ST);
VI cross(ST*ST),LS(n),Ck(n);
VD join(ST*ST);
A polish=H(){E&p=RB.p;
fi PS[pi]=i;
BM=MX(1e-12,QS+RB.g);
CD UN=SC/BU;
fi{C T=pi;
o[AA]=o[i]+AF;
G[AA]=G[i]+AO;
LS[i]=AA-AB;
Ck[i]=AU-i-1;
FJ join[(AA)*ST+j]=GN[u][PJ]-0.002*SC*RK[u][PJ];
}
S fill(cross BE,cross.ed,n);
for(E&[u,v]:edges){AJ=PO,y=AI;
for(I CU=x+1;CU<=y;++CU){I&FI=cross[CU*ST+x];
FI=M(FI,y);
}}
for(I CU=1;CU<n;++CU){I*Z=cross.data()+CU*ST;
for(AJ=CU-2;x>=0;--x)Z[x]=M(Z[x],Z[x+1]);
}
AL Choice{AK,W,r,EN;
};
Q<Choice>choice(ST+1);
VD dp(ST+1);
for(AK=0;l+1<n;++l){if((l&7)==0&&CL>=finish)RT FA;
dp[l+1]=MX(dp[l+1],dp[l]);
I bRight=n;
CD*rowL=JO+l*ST;
FM{CI LI=cross[W*ST+l];
bRight=M(bRight,Ck[W-1]);
if(!bRight)BR;
AY bOut=o[W]-o[l],bPin=G[W]-G[l];
CD*rowM=JO+W*ST;
CD partial=dp[l]-rowL[l]-rowM[W];
I cLeft=n,cRight=n;
for(I r=W+1;r<=M(LI,W+bRight);++r){cLeft=M(cLeft,LS[r-1]);
cRight=M(cRight,Ck[r-1]);
AY cOut=o[r]-o[W],cPin=G[r]-G[W];
AY bc=cOut*bPin-bOut*cPin;
CD*rowR=JO+r*ST;
CD ba=partial-rowR[r]+rowR[l]-UN*bc;
if(cLeft>=W-l&&rb+bc<=BU){CD VA=ba+rowL[W]+rowM[r];
if(VA>dp[r+1]+1e-9){dp[r+1]=VA;
choice[r+1]={l,W,r,r};
}}
if(W-l>6){if(cLeft<W-l)BR;
NX;
}
CI maxEnd=M({LI,cross[r*ST+W],W+bRight,r+6,r+W-l+cRight});
for(Aa=r+1;t<=maxEnd;++t){if(LS[t-1]<r-l)BR;
if(W-l-(t-r)>cLeft)NX;
AY EX=(o[t]-o[r])*(bPin+cPin)-(G[t]-G[r])*(bOut+cOut);
if(rb+bc+EX>BU)NX;
CD*rowT=JO+t*ST;
CD VA=ba+rowL[r]+rowM[t]+rowT[W]-rowT[t]-UN*EX;
if(VA>dp[t+1]+1e-9){dp[t+1]=VA;
choice[t+1]={l,W,r,t};
}}}}}
for(IN=n;i<=n+1;++i)dp[i]=MX(dp[i],dp Ah);
if(dp[n+1]<=1e-9)RT FA;
VI TR=p;
for(I at=n+1;at>0;){if(dp[at]<=dp[at-1]){--at;
NX;
}
E[l,W,r,t]=choice[at];
A DE=TR BE+l;
DE=Cc(PB+r,PB+t,DE);
DE=Cc(PB+W,PB+r,DE);
Cc(PB+l,PB+W,DE);
at=l;
}
A improved=EV(TR);
if(improved.CT>BU||improved.f<=Cu)RT FA;
RR(improved);
RT tr;
};
WH(Bj&&CL<finish&&polish()){}
co flow=n>=64&&m<=n&&(Bb>8*n||!ac)&&!an&&rb<BU*.98&&S CY(a BE,a.ed,H ca{RT XR<n*.65;})<=n/3;
VD JP;
if(OG||flow){VI SO(n),RA(n);
fi SO[i]=i;
S sort(SO BE,SO.ed,Cw{RT AF*Az<Ay*AO;});
VL sumOut AN,sumPin AN;
fi{T=SO[i];
RA[u]=i;
sumOut[AA]=sumOut[i]+AF;
sumPin[AA]=sumPin[i]+AO;
}
A lift=H(T,AH){RT AO*(sumOut[k]-sumOut[RA[u]])-AF*(sumPin[k]-sumPin[RA[u]]);
};
JP.BQ(n*n);
FU FV{AY le=AF+Ay,PR=AO+Az;
AH=S lower_bound(SO BE,SO.ed,le,H(I w,LL TO){RT a[w].o*PR<TO*a[w].G;})-SO BE;
E EX=MX(0LL,AF*Az-Ay*AO);
JP Ar=(lift(u,k)+lift(v,k)+EX)*IB;
}}
if(flow&&!OG){E&p=RB.p;
BT(p,0,n);
VI lo(n),hi(n);
VL floor(n),shift(n*AN);
FU{lo[u]=AB-1;
Bk=AU;
Bg lo[u]=MX(lo[u],AI+1);
fv Bk=M(Bk,AI);
floor[u]=DQ;
for(Aa=lo[u];t<=Bk;++t){LL c=AO*GP[t].o-AF*GP[t].G;
shift[u*AN+t]=c;
floor[u]=M(floor[u],c);
}}
fi for(BC;j<i;++j){LL c=DQ;
I FI=MX(lo[i],lo[j]),LA=M(hi[i],hi[j]);
for(Aa=FI;t<=LA;++t)c=M(c,shift[i*AN+t]+shift[j*AN+t]);
B v=FI>LA?100./S MB:(c-floor[i]-floor[j])*IB;
JP[i*n+j]=JP[j*n+i]=v;
}}
VD CF AN,Z AN,col AN;
A auction=H(){CI k=n+1;
BM=S MB;
VD PR(k),Ap(k*k);
fi FJ Ap[i*k+j]=GN[i][j]-SC*(.002*RK[i][j]+4*JP[i*n+j]);
CG Ap[i*k+i]=-1e30;
VI DE(k),OW(k),Ao(k),PA;
I bids=0;
for(B eps:{2.,.5,.125}){S fill(OW BE,OW.ed,-1);
CG{AJ=i;
WH(x>=0){if(++bids>100000)RT;
Aa=-1;
B hi=-1e60,lo=-1e60;
for(BC;j<k;++j){B va=Ap[x*k+j]-PR[j];
if(va>hi)lo=hi,hi=va,t=j;
else if(va>lo)lo=va;
}
PR[t]+=hi-lo+eps;
CF[x]=hi;
DE[x]=t;
sw(x,OW[t]);
}}}
col=PR;
CG Z[i]=Ap[i*k+DE[i]]-PR[DE[i]];
if(!OG)RT;
for(;;){S fill(Ao BE,Ao.ed,-1);
I CO=0;
CG if(Ao[i]<0){for(AM=i;Ao[j]<0;j=DE[j])Ao[j]=CO;
++CO;
}
if(CO==1)BR;
AJ=0,y=0;
B be=-1e90;
CG for(BC;j<i;++j)if(Ao[i]!=Ao[j]){B va=Ap[i*k+DE[j]]+Ap[j*k+DE[i]]-Ap[i*k+DE[i]]-Ap[j*k+DE[j]];
if(va>be)be=va,x=i,y=j;
}
sw(DE[x],DE[y]);
}
for(IN=DE[n];i!=n;i=DE[i])PA.pb(i);
RR(EV(PA));
};
if(OG||flow)auction();
co canChain=flow&&n>=128&&m*8<=n;
if(flow){E pairEnd=M(BS-Ax(us?seamSlice:0),CN(canChain?890:OG?3400:light?3330:3830));
CA I K=9,F=11;
AL Ring{AC[K],LN;
B w,KE;
};
Q<Ring>loops[K+1];
CI k=n+1;
VI DE(k),af(k),PA(n),id(k),deg(k);
Q<BJ>US(k);
Q<CM<I,F>>lists(k);
VD w(k*k),KE(k*k),dual(k);
I SO[2*K],OD[2*K];
RC walk=RB,N;
for(I SW=0;CL<pairEnd;++SW){if(SW%20==0)walk=RB;
E&p=walk.p;
BM=MX(1.,QS+walk.g);
CD UN=SC*IB;
CD pe=X(5)?X(8)*(OG?1.2:.26):0.;
CD factor=X(4)?.25+.18*X(5):0.;
CI SP=M(n,16+X(1<<(5+X(4))));
CI L=X(9)?X(n-SP+1):DR?0:n-SP,R=L+SP;
BT(p,0,n);
A arc=Ct{RT!x||y==n?0.:GN[PX][p[y]]-.002*SC*RK[PX][p[y]];
};
A tax=Ct{RT!x||y==n?0.:pe*SC*JP[PX*n+p[y]];
};
for(AJ=L;x<=R;++x){T=x?PX:n,v=x<n?p[x]:n;
B PR=(Z[u]-col[v])*factor;
dual[x]=.5*(arc(x,x)-tax(x,x)-PR);
}
CD DI[]={.0,.02,.06,.15,.32};
CD slope=DI[X(5)];
for(AJ=L;x<=R;++x){B d0=arc(x,x),t0=tax(x,x);
I zc=0;
for(I y=L;y<=R;++y){B z=arc(x,y)-d0;
w[x*k+y]=z;
B RA=z+t0-tax(x,y)+dual[x]-dual[y]-slope*CQ(x-y);
if(x==y||x==y+1||(x&&y<n&&BP[PX*n+p[y]]))RA=-1e60;
KE[x*k+y]=RA;
if(RA>-55.)id[zc++]=y;
}
deg[x]=M(F,zc);
S CX(id BE,id BE+deg[x],id BE+zc,H(I a,I b){RT KE[x*k+a]>KE[x*k+b];});
S copy_n(id BE,deg[x],lists[x]BE);
}
CD warm=SW%20<6?2.+X(4)*2.:0.;
B be=-warm;
I updated=0;
A joinRings=H(cr&a1,cr&b1){I LN=0;
B sum=a1.w+b1.w;
if(sum<be-40.)RT;
for(cr*c:{&a1,&b1})for(AQ;i<c->LN;++i){AJ=c->v[i],j=LN++;
WH(j&&SO[j-1]>x)SO[j]=SO[j-1],--j;
if(j&&SO[j-1]==x)RT;
SO[j]=x;
DE[x]=c->v[AA==c->LN?0:AA];
}
for(IN=1;i<LN;++i)af[SO Ah]=SO[i];
AJ=SO[0],Y=x;
LL BF=GP[x].o,dc=0;
for(AQ;i<LN-1;++i){AK=DE[x];
if(l==SO[LN-1])RT;
OD[i]=l;
x=af[l];
if(!OG&&(a[p[l]].LE>Y+1||a[p[l]].RI<=Y))RT;
dc+=(BF-GA.o)*(GP[x].G-GA.G);
BF+=GP[x].o-GA.o;
Y+=x-l;
}
if(walk.BN>BU||sum-UN*dc<=be+1e-7)RT;
PA=p;
A o=PA BE+SO[0];
for(AQ;i<LN-1;++i)o=Cc(PB+OD[i],PB+af[OD[i]],o);
if(!OG){for(IN=SO[0];i<SO[LN-1];++i)if(a[PA[i]].LE>AA||a[PA[i]].RI<=i)RT;
}
A cur=EV(PA);
B real=(cur.f-walk.f)*SC;
if(real<=be+1e-7||cur.CT>BU)RT;
Bu if(PO>=AI)RT;
be=real;
updated=b1.LN?2:1;
N=Bh(cur);
};
CI AS=5+X(5);
CD slack=7.+X(9)*3.;
I visits=0;
Ring t{};
for(A&GR:loops)GR cl;
A extend=H(A&&SE,I LN,B J,B RA)->void{AJ=t.v[LN-1],y=t.v[0];
if(LN>=2){t.KE=RA+KE[x*k+y];
t.w=J+w[x*k+y];
t.LN=LN;
if(t.KE>-slack&&t.w>-37.){loops[LN].pb(t);
if(LN&1)joinRings(t,Ring{});
}}
if(LN>=AS||LN>=K||++visits>32000)RT;
I cap=M(deg[x],LN<3?F:LN<5?5:3);
for(BC;j<cap;++j){I z=lists[x][j];
if(z<=y||US[z])NX;
B add=RA+KE[x*k+z];
if(add<-slack)BR;
t.v[LN]=z;
US[z]=1;
SE(SE,LN+1,J+w[x*k+z],add);
US[z]=0;
}};
for(AJ=L;x<R;++x){t.v[0]=x;
extend(extend,1,0.,0.);
if(visits>32000||be>5.)BR;
}
I CO=15+X(28);
for(A&GR:loops)if(I(GR SI)>CO){DH(GR BE,GR BE+CO,GR.ed,[](cr&u,cr&v){RT u.KE>v.KE;});
GR.BQ(CO);
}
for(IN=2;i<=AS;++i)for(AM=i;j<=AS;j+=2)for(E&x:loops[i])for(E&y:loops[j]){if(i==j&&x.v[0]>=y.v[0])NX;
if(x.KE+y.KE<be-slack)NX;
joinRings(x,y);
}
if(updated&&N.f>RB.f-35./SC){walk=Bh(N);
RR(walk);
}}}
if(canChain){co road=S all_of(RW BE,RW.ed,H(A&v){RT v.LE==1&&v.RI==n;});
E Av=M(BS-Ax(us?(road?530:seamSlice):0),CN(4460));
CA I F=18;
CI k=n+1;
BM=S MB,UN=SC*IB;
Q<FL>ME(k*k),weight(k);
Q<CM<I,F>>be(4*k);
VI keys(k),Y(k);
for(T=0;u<k;++u)for(AC=0;v<k;++v){B g=u==n||v==n?0.:Cq;
ME[u*k+v]=g-Z[u]-col[v];
}
for(Aa=0;t<4;++t){FX{for(I y=0;y<k;++y){T=(t&1)?y:x,v=(t&1)?x:y;
B fee=(t<2||u==n||v==n)?0.:4.*SC*JP Ar;
weight[y]=u==v?-1e9:ME[u*k+v]-fee;
keys[y]=y;
}
S CX(keys BE,keys BE+F,keys.ed,CK{RT weight[i]>weight[j];});
S copy_n(keys BE,F,be[t*k+x]BE);
}}
AL Path{VI p;
B J;
BK;
I gap;
};
AL Step{BY,l,m,r,gap;
BK;
B J,KE;
BL operator<(C Step&s)C{RT KE>s.KE;
}};
Q<Path>fr,BA;
Q<Step>NE;
VL o(k),G(k);
using AW=un LL;
Q<AW>srcBit(k),dstBit(k),AD(k),HI(k);
for(AQ;i<m;++i){A[u,v]=edges[i];
srcBit[u]|=1ULL<<i;
dstBit[v]|=1ULL<<i;
}
Q<FL>LO(k);
VD ma(k*k);
VI seen(k*k,-1);
RC Be=RB;
I stale=0;
I CZ=0,hops=0;
Q<S pair<I,FL>>Br;
Q<BJ>masked(k*k);
for(I TU=0;CL<Av;++TU){BL RE=TU&1;
I cap=3+X(11),AS=8+X(14),fan=6+X(F-5);
B delay=.86+.03*X(6);
B rent=X(4)?1.:.45+X(12)*.14;
A&p=Be.p;
A EN=H(E&p,IN){RT i==n?n:pi;
};
A src=H(E&p,IN){RT i?p Ah:n;
};
A ED=Ct{RT RE?ME[y*k+x]:ME[x*k+y];
};
BL kick=road&&stale>=19;
if(!road)Be=RB;
else if(kick){if(Be.f<RB.f-100./SC||++hops==9)Be=RB,hops=0;
I Af=1+X(4);
for(AQ;i<Af;++i){BY=0;
B AD=1e30;
for(BC;j<4;++j){I c=X(k),x=src(p,c),y=EN(p,c);
B J=ME[x*k+y]-(x==n||y==n?0.:2.*SC*JP[x*n+y]);
if(J<AD)AD=J,id=x*k+y;
}
if(masked[id])NX;
Br.pb({id,ME[id]});
masked[id]=1;
ME[id]-=52;
}
CZ=8+X(8);
stale=0;
}
B AR=RB.f;
fr.BQ(1);
Am={p,0.,Be.CT,0};
LL frontRoot=Be.CT;
if(RE)S re(Am.PB,Am.p.ed);
E&q=Am.p;
I RO=X(k);
if(!Br EM){T=Br[X(Br SI)].FI;
RO=S find(q BE,q.ed,RE?u/k:u%k)-q BE;
}
else for(AQ;i<4;++i){I z=X(k);
if(ED(src(q,z),EN(q,z))<DT)RO=z;
}
Am.gap=RO;
B PE=0.;
I origin=src(q,RO)*k+EN(q,RO);
ma[origin]=-delay*DT;
seen[origin]=TU;
BL pivot=X(5);
for(I h=0;h<AS&&!fr EM;++h){NE cl;
I OF=k*(RE+2*DR);
for(BY=0;id<I(fr SI);++id){E&s=fr[id];
E&a1=s.p;
AJ=s.gap,FR=src(a1,x),to=EN(a1,x);
fi{AC=a1[i];
Y[v]=i;
o[AA]=o[i]+(RE?Az:Ay);
G[AA]=G[i]+(RE?Ay:Az);
LO[i]=ED(src(a1,i),v);
if(road&&!OG){AD[AA]=AD[i]^srcBit[v];
HI[AA]=HI[i]^dstBit[v];
}}
Y[n]=n;
LO[n]=ED(a1[n-1],n);
for(I b=0;b<fan;++b){AC=be[OF+FR][b],y=Y[v];
if(y==x)NX;
I W=src(a1,y);
B pr=s.J+ED(FR,v)-LO[x]-LO[y];
I cap2=fan+(pivot?fan:(fan+1)/2);
for(I c=0;c<cap2+5;++c){I z;
if(c<fan)z=Y[be[OF+W][c]];
else if(c<cap2){T=be[OF+(RE?-k:k)+to][c-fan];
z=u==n?0:Y[u]+1;
}
else{I d=c-cap2;
z=d<2?x+2*d-1:y+2*d-5;
if(z<0||z>n)NX;
}
I w=EN(a1,z);
if(z==x||z==y)NX;
AK,m,r,SL;
if(x<y&&y<z)l=x,m=y,r=z,SL=x+z-y;
else if(y<z&&z<x)l=y,m=z,r=x,SL=x;
else if(z<x&&x<y)l=z,m=x,r=y,SL=z;
else NX;
if(road&&!OG&&(RE?((HI[m]^HI[l])&(AD[r]^AD[m])):((AD[m]^AD[l])&(HI[r]^HI[m]))))NX;
Bi=(o[r]-o[m])*(G[m]-G[l])-(o[m]-o[l])*(G[r]-G[m]);
I LA=src(a1,z);
B WE=ED(LA,to);
B J=pr+ED(W,w)+WE-LO[z]-UN*dc;
I open=LA*k+to;
if(pivot){B a1=ED(FR,v),a2=ED(W,w);
if(a1<WE){WE=a1;
open=FR*k+v;
SL=x==l?l:x==m?r:l+r-m;
}
if(a2<WE){WE=a2;
open=W*k+w;
SL=y==l?l:y==m?r:l+r-m;
}}
B KE=J-delay*WE-UN*(rent-1.)*(s.BN-frontRoot);
BK=s.BN;
if(AV&&J>PE+1.e-6){A OD=a1;
DO;
if(RE)S re(OD BE,OD.ed);
A TR=ev;
BL ok=TR.AV;
if(!OG){for(T=0;u<n&&ok;++u)ok=AB<=PO+1&&AU>PO;
Bu if(PO>=AI){ok=FA;
BR;
}}
if(ok)PE=J,RR(TR),Be=Bh(TR);
}
if((seen[open]==TU&&KE<=ma[open]+1.e-6)||(I(NE SI)==cap&&KE<=NE.fr().KE))NX;
seen[open]=TU;
ma[open]=KE;
if(I(NE SI)==cap){S pop_heap(NE BE,NE.ed);
NE.CS();
}
NE.pb({id,l,m,r,SL,CT,J,KE});
DK(NE BE,NE.ed);
}}}
BA.BQ(NE SI);
for(AQ;i<I(NE SI);++i){A&c=NE[i];
A&x=BA[i];
x.p=fr[c.id].p;
x.J=c.J;
x.CT=c.CT;
x.gap=c.gap;
S Bm(x.PB+c.l,x.PB+c.m,x.PB+c.r);
}
BA.swap(fr);
if(PE>4.||By)BR;
}
if(AR<RB.f-1.e-12)stale=hops=0;
else if(!CZ)++stale;
if(CZ&&--CZ==0){for(A[id,v]:Br)ME[id]=v,masked[id]=0;
Br cl;
}}}
BL ES=FA;
if(us&&useBand&&!an&&n>200){I rich=0;
for(AQ;i<16*n;++i)rich+=arcs[i].GN>45;
ES=rich>=4*n;
}
if(ES)BS=CE;
if(us&&Bj&&CL<BS){CI PI=n+1;
BM=S MB;
Q<FL>va(PI*PI,(RB.g-.002*SC*RB.e)/At);
FU FV CJ=Cq;
Q<FL>sell(PI,-1.e6),buy(PI,-1.e6);
for(T=0;u<=n;++u)for(AC=0;v<=n;++v)if(u!=v){if(u<n&&v<n&&(AB>=BX||AU+1<Al||BP Ar))NX;
sell[u]=MX(sell[u],CJ);
buy[v]=MX(buy[v],CJ);
}
for(T=0;u<=n;++u)for(AC=0;v<=n;++v)CJ-=.46f*(sell[u]+buy[v]);
A tip=DJ{RT j==n?n:PJ;
};
A src=DJ{RT j?p[j-1]:n;
};
A ED=DJ{RT va[src(p,j)*PI+tip(p,j)];
};
AL Ba{VI p;
CM<SH,502>PL;
BK;
B J;
I SL,scar;
};
AL Branch{B KE,J;
BK;
I FR,l,m,r,SL,EX=0;
BL operator<(C Branch&x)C{RT KE>x.KE;
}};
AL Cut{LL o,G;
T,v;
SH Aj,BA;
FL LO;
};
A exchange=[](VI&p,AK,I r,I d,AH){A a=PB+l,b=PB+r;
if(d==k)S swap_ranges(a,a+d,b);
else{S Bm(a,b,b+k);
S Bm(a+k,a+k+d,b+k);
}};
AL Near{un SH v[4];
I EX;
};
Q<Q<I>>outArc(n),inArc(n);
Bu if(AU>Al&&!BP Ar){outArc[u].pb(v);
inArc[v]PU;
}
Q<Near>succ(n),pred(n);
fi{A pack=H(Near&b,C VI&a,I none){b.EX=I(a SI)-4;
fk b.v[k]=k<I(a SI)?a[k]:none;
};
pack(succ[i],outArc[i],n);
pack(pred[i],inArc[i],n+1);
}
Q<Cut>w AN;
VI CR(PI*PI,-1);
VD height(PI*PI);
Q<Ba>fr(90),la(90);
Q<Branch>HE;
RC ro=RB;
E clean=va;
I reset=0,pl=0;
for(I Ab=0;CL<BS;++Ab){if(!(Ab%240)||ro.f<RB.f-95./SC)ro=RB;
if(Ab%240==0||(reset&&reset<=Ab)){va=clean;
reset=0;
}
if(pl>=5&&Ab>=10){pl=0;
reset=Ab+15;
for(AQ;i<10;++i){I a=1+X At;
for(I h=0;h<22;++h){I b=1+X At;
A fee=H(AJ){T=src(ro.p,x)*PI+tip(ro.p,x);
RT 2*clean[u]-va[u];
};
if(fee(b)<fee(a))a=b;
}
va[src(ro.p,a)*PI+tip(ro.p,a)]-=13.f;
}}++pl;
co SW=disconnected||across||(!SM&&n>=350);
CI startWidth=SW?31+X(33):12+X(28);
CI repeat=SW?120+X(125):62+X(79);
CD delay=1.-.005*X(6);
I RO=1+X At;
for(AQ;i<(SW?6:3);++i){AM=1+X At;
if(ED(ro.p,j)<ED(ro.p,RO))RO=j;
}
I CO=1;
Am.p=ro.p;
Am.CT=ro.CT;
Am.J=0.;
Am.SL=RO;
Am.scar=-1;
fi Am.PL[ro.pi]=i;
Am.PL[n]=n;
Am.PL[n+1]=-1;
B PE=1.e-6;
I OR=src(ro.p,RO)*PI+tip(ro.p,RO);
CR[OR]=Ab;
height[OR]=0.;
for(I AS=0;AS<repeat&&CO&&CL<BS;++AS){CI WD=SW?startWidth:M(90,startWidth+AS*8/10+M(pl,22));
HE cl;
B An=-1.e100;
CI freeSlot=AS%2;
for(BY=0;id<CO;++id){E&s=fr[id];
E&p=s.p;
CI SL=s.SL,HO=s.scar;
B dormant=HO<0?0.:M(0.,B(ED(p,HO)));
I L=MX(SL-(SW?34:26)-X(SW?42:36),0);
I R=M(SL+(SW?34:26)+X(SW?42:36),n);
if(!freeSlot){if(DR)L=MX(0,L-(SW?138:108));
else R=M(n,R+(SW?138:108));
}
E&PS=s.PL;
LL sumO=0,sumP=0;
for(IN=SL-1;i>=L;--i){AC=pi,u=src(p,i);
sumO-=Ay;
sumP-=Az;
w[i]={sumO,sumP,u*PI,v,SH(BX-i-1),SH(AA-Al),CJ};
}
sumO=sumP=0;
for(IN=SL;i<R;++i){AC=pi,u=src(p,i);
w[i]={sumO,sumP,u*PI,v,SH(BX-i-1),SH(AA-Al),CJ};
sumO+=Ay;
sumP+=Az;
}
I rowEnd=src(p,R)*PI,LA=tip(p,R);
w[R]={sumO,sumP,rowEnd,LA,SH(n),SH(n),va[rowEnd+LA]};
A accept=H(AK,I m,I r,I FO,I WE,B KE,B J,Bi)CC((noinline)){if(DM)RT;
CR[WE]=Ab;
height[WE]=J;
if(J>PE){PE=J;
A OD=p;
DO;
pl=0;
ro=ev;
RR(ro);
}
if(Cp){if(KE<=HE[0].KE)RT;
S pop_heap he;
HE.CS();
}
HE.pb({KE,J,s.BN,id,l,m,r,FO});
DK he;
if(Cp)An=HE[0].KE;
};
A slip=H(AK,I r,I d,I EX=0){AH=EX?EX:d;
A&x=w[l];
A&y=w[l+d];
A&z=w[r];
A&a1=w[r+k];
E bo=y.o-x.o,bp=y.G-x.G,fo=a1.o-z.o,fp=a1.G-z.G;
Bi=(fo-bo)*(z.G-x.G)+(bp-fp)*(z.o-x.o);
if(s.BN>BU)RT;
C FL t0=va[x.u+z.v],t1=va[a1.u+y.v],t2=va[z.u+x.v],t3=va[y.u+a1.v];
B sum=B(t0)+t1+t2+t3;
FL FI=M(t0,t1),OT=M(t2,t3);
B AD=M(FI,OT);
B se=M(MX(FI,OT),M(MX(t0,t1),MX(t2,t3)));
B J=s.J+sum-x.LO-y.LO-z.LO-a1.LO-dc*SC*IB;
if(HO!=l&&HO!=l+d&&HO!=r&&HO!=r+k)se=M(dormant,se);
B KE=J-delay*AD+.04*(sum-4*AD)-0.5*M(0.,se+20);
if(KE<=An&&J<=PE)RT;
I FO,WE;
if(t0==AD)FO=l,WE=x.u+z.v;
else if(t1==AD)FO=l+k,WE=a1.u+y.v;
else if(t2==AD)FO=r+k-d,WE=z.u+x.v;
else FO=r+k,WE=y.u+a1.v;
if(DM)RT;
for(IN=l;i<l+d;++i){if(EX&&w[i].Aj<r+k-l-d)RT;
for(AC:NE[pi])if(un(AI-l-d)<un(r+k-l-d))RT;
}
for(IN=r;i<r+k;++i){if(EX&&w[i].BA<r-l)RT;
for(AC:Au[pi])if(un(AI-l)<un(r-l))RT;
}
if(k!=d)for(IN=l+d;i<r;++i)if(w[i].Aj<k-d||w[i].BA<d-k)RT;
if(J>PE){PE=J;
A OD=p;
exchange(OD,l,r,d,k);
pl=0;
ro=ev;
RR(ro);
}
if(Cp){if(KE<=HE[0].KE)RT;
S pop_heap he;
HE.CS();
}
CR[WE]=Ab;
height[WE]=J;
HE.pb({KE,J,s.BN,id,l,-d,r,FO,EX});
DK he;
if(Cp)An=HE[0].KE;
};
if(across||!(Ab%8)){BJ events[502]={};
I lo=n,hi=0;
for(Aa=0;t<6;++t){I d=t/2+1,OF=t%2?d:0,i=SL-OF;
if(i<L||i+d>R)NX;
I FR=L,to=R-d;
for(AM=i;j<i+d;++j){FR=MX(FR,i-w[j].BA);
to=M(to,i+w[j].Aj);
for(T:Au[PJ])if(PO<i)FR=MX(FR,PO+1);
for(T:NE[PJ])if(PO>=i+d)to=M(to,PO-d);
}
if(FR+d>=i&&i+d>=to)NX;
lo=M(lo,FR+OF);
hi=MX(hi,to+OF);
events[FR+OF]|=1<<t;
events[to+OF+1]|=1<<t;
}
I ac=0;
for(AM=lo;j<=hi;++j){ac^=events[j];
I DI=CQ(SL-j);
if(DI<2)NX;
for(I MA=ac;MA;MA&=MA-1){Aa=Cf(un(MA));
I d=t/2+1;
if(d>=DI)BR;
I OF=t%2?d:0,b=j-OF;
BL ok=tr;
if(j<SL){for(I s=0;s<d;++s)if(w[b+s].Aj<DI)ok=FA;
if(ok)slip(b,SL-OF,d);
}
else{for(I s=0;s<d;++s)if(w[b+s].BA<DI)ok=FA;
if(ok)slip(SL-OF,b,d);
}}}}
if(HO>=L&&HO<=R&&dormant<-23&&CQ(HO-SL)<=50&&id<28&&!((id+AS)%2)){CA I Af=6;
AL Group{I PL[Af],si=0;
B VA[Af];
void put(I p,B J){if(si==Af&&J<=VA[Af-1])RT;
IN=M(si++,Af-1);
if(si>Af)si=Af;
for(;i&&VA Ah<J;--i){PL[i]=PL Ah;
VA[i]=VA Ah;
}
PL[i]=p;
VA[i]=J;
}};
A pair=H(IN,I OT){Group o{};
for(AM=MX(L,i-32);j<=M(R,i+32);++j){if(i==j||j==OT)NX;
AK=M(i,j),r=MX(i,j);
if(w[l].Aj<1||w[r-1].BA<1)NX;
B Aw=va[w[i].u+w[j].v],outgoing=va[w[j].u+w[i].v];
B J=Aw+outgoing-w[j].LO;
if(65)J-=.01*65*M(Aw,outgoing);
o.put(j,J);
}
RT o;
};
A x=pair(SL,HO),y=pair(HO,SL);
for(AQ;i<x.si;++i)for(BC;j<y.si;++j){AK=M(SL,x.PL[i]),r=MX(SL,x.PL[i]);
I m=M(HO,y.PL[j]),h=MX(HO,y.PL[j]);
if(m<l)sw(m,l),sw(r,h);
if(l<m&&m<r&&r<h&&w[l].Aj>=h-m&&w[r].BA>=r-l)slip(l,r,m-l,h-r);
}}
A expand=H(I a0,I b0,I BO,BL re=FA)CC((al)){I jump=b0-a0;
if(jump>(SW?14:12))BO=re?MX(BO,a0-(SW?14:12)):M(BO,b0+(SW?14:12));
I at=re?a0-1:b0+1;
if(re?at<BO:at>BO)RT;
E&x=w[a0];
E&y=w[b0];
AY do1=y.o-x.o,dp1=y.G-x.G;
CD xy=va[x.u+y.v],ba=s.J+xy-x.LO-y.LO;
CD UN=SC*IB;
B pe=HO==a0||HO==b0?0.:dormant;
using V=B CC((vector_size(16)));
C V pivot={xy,xy};
CD penalty0=M(0.,pe+20.);
CI AP=re?-1:1;
A clear=H(I q){RT re?w[q].Aj>=jump:w[q-1].BA>=jump;
};
for(;re?at>=BO:at<=BO;at+=AP*2){if(!clear(at))BR;
BL both=at!=BO&&clear(at+AP);
E&z0=w[at];
E&z1=w[both?at+AP:at];
A CT=H(C Cut&z){RT z.o*dp1-z.G*do1;
};
LL dc0=CT(z0),dc1=CT(z1);
V yz={va[y.u+z0.v],va[y.u+z1.v]},zx={va[z0.u+x.v],va[z1.u+x.v]};
V small=Cl(zx,yz),large=__builtin_ia32_maxpd(zx,yz);
V AD=Cl(small,pivot);
V se=Cl(__builtin_ia32_maxpd(small,pivot),large);
V due={HO==at?0.:penalty0,HO==at+AP?0.:penalty0};
V J=ba+yz+zx-V{z0.LO,z1.LO}-V{B(dc0),B(dc1)}*UN;
V KE=J-delay*AD+.04*(xy+yz+zx-3.*AD)-.5*Cl(se+20.,due);
I flags=__builtin_ia32_movmskpd((V)((KE>An)|(J>PE)));
if(__builtin_expect(BL(flags),FA)){for(AH=0;k<=I(both);++k){if(KE[k]<=An&&J[k]<=PE)NX;
Bi=k?dc1:dc0;
if(s.BN>BU)NX;
I Y=at+k*AP;
E&z=w[Y];
AK=re?Y:a0,m=re?a0:b0,r=re?b0:Y;
I WE,FO;
if(re&&zx[k]==AD[k])WE=z.u+x.v,FO=l;
else if(xy==AD[k])WE=x.u+y.v,FO=re?r:l;
else if(re||yz[k]==AD[k])WE=y.u+z.v,FO=re?l+r-m:r;
else WE=z.u+x.v,FO=l+r-m;
accept(l,m,r,FO,WE,KE[k],J[k],dc);
}}
if(!both)BR;
}};
BL BI[502]={};
BL*US=BI+1;
I LI=R,room=n;
for(I m=SL+1;m<R;++m){room=M(room,I(w[m-1].Aj));
if(!room)BR;
E&ns=succ[p[m-1]];
A ma=H(T){US[PO]=tr;
LI=M(LI,I(PO));
};
fk ma(ns.v[k]);
if(ns.EX>0)DF ma(outArc[p[m-1]][k+4]);
if(LI<m)for(LI=m;LI<R&&!US[LI];++LI){}
expand(SL,m,M(LI,m+room));
}
un DI=R-SL;
for(AK=SL-1;l>=L;--l){DI=M(DI,un(w[l].Aj));
E&ns=succ[p[l]];
A scan=H(T){DI=M(DI,un(PO-SL));
};
fk scan(ns.v[k]);
if(ns.EX>0)DF scan(outArc[p[l]][k+4]);
if(!DI)BR;
expand(l,SL,SL+DI);
}
I free=n;
LI=L-1;
for(I m=SL-1;m>L;--m){free=M(free,I(w[m].BA));
if(!free)BR;
E&ns=pred[p[m]];
A ma=H(T){US[PO]=tr;
LI=MX(LI,I(PO));
};
fk ma(ns.v[k]);
if(ns.EX>0)DF ma(inArc[p[m]][k+4]);
if(LI>=m)for(LI=m-1;LI>=L&&!US[LI];--LI){}
expand(m,SL,MX(LI+1,m-free),tr);
}}
CO=HE SI;
for(AQ;i<(I)HE SI;++i){A&b=HE[i];
A&CH=la[i];
BD=fr[b.FR].p;
CH.CT=b.CT;
CH.J=b.J;
CH.SL=b.SL;
CH.PL=fr[b.FR].PL;
if(b.EX){exchange(BD,b.l,b.r,-b.m,b.EX);
for(IN=b.l;i<b.r+b.EX;++i)CH.PL[CH.pi]=i;
}
else if(b.m<0){for(AQ;i<-b.m;++i){sw(BD[b.l+i],BD[b.r+i]);
CH.PL[BD[b.l+i]]=b.l+i;
CH.PL[BD[b.r+i]]=b.r+i;
}}
else{S Bm(CH.PB+b.l,CH.PB+b.m,CH.PB+b.r);
for(IN=b.l;i<b.r;++i)CH.PL[CH.pi]=i;
}
I h=fr[b.FR].scar;
if(h<0||h==b.l||h==b.r||b.EX)h=-1;
else if(b.m>0){if(h==b.m)h=-1;
else if(b.l<h&&h<b.r)h+=h<b.m?Ce:b.l-b.m;
}
else{if(h==b.l-b.m||h==Ce)h=-1;
else if(b.l<h&&h<b.l-b.m)h+=b.r-b.l;
else if(b.r<h&&h<Ce)h+=b.l-b.r;
}
Bw=h;
A BW=H(I q){if(q!=b.SL&&(Bw<0||ED(BD,q)<ED(BD,Bw)))Bw=q;
};
BW(b.l);
if(b.EX){BW(b.l+b.EX);
BW(b.r+b.EX+b.m);
BW(b.r+b.EX);
}
else{BW(b.r);
if(b.m<0){BW(b.l-b.m);
BW(Ce);
}
else BW(b.l+Ce);
}
if(ED(BD,Bw)<-20&&ED(BD,Bw)<ED(BD,b.SL))sw(CH.SL,Bw);
}
la.swap(fr);
if(PE>1.e-5&&AS>=3)BR;
}}}
if(an&&Bj&&CL<CE){A gateCycle=H(RC ba,A Av,I WD,I AS,I fan,B slack,B PR,I shortest){CI ST=n+1;
BM=MX(1.,QS+ba.g),UN=SC/BU;
VD w(ST*ST);
VL O(ST),P(ST),CF(ST);
VI AD(n),HI(n),Ak BB,domain;
A arc=CK{RT w[i*ST+j];
};
FU{FV w[u*ST+v]=Cq;
}
AL Patch{I LE,RI,AR,af,HO,KE;
LL le,rate;
B Ad;
};
I cap=M(7,WD);
Q<Q<Patch>>AT(n);
AL Choice{FL J=-1e30f;
I patch=-1;
};
Q<Choice>matrix(n*n);
Q<Q<I>>rows(n);
VI previous BB,dirty(n),roots;
VI taboo BB,expires BB,moved;
I stalls=0;
for(I AP=0;AP<84&&CL<Av;++AP){E&p=ba.p;
fi{T=pi;
PO=i;
O[AA]=O[i]+AF;
P[AA]=P[i]+AO;
CF[u]=O[i]*AO-P[AA]*AF;
}
for(T:p){As=AB-1;
HI[u]=AU-1;
Bg As=MX(As,AI+1);
fv HI[u]=M(HI[u],AI-1);
}
domain cl;
roots cl;
A member=H(AK,I KE,AM){RT p[l+((KE>>(j*3))&7)];
};
for(AK=0;l<n;){if(By)RT;
if(a[p[l]].LE==a[p[l]].RI){++l;
NX;
}
I r=l;
WH(r<n&&r-l<cap&&a[p[r]].LE!=a[p[r]].RI)++r;
BL changed=!S equal(PB+l,PB+r,previous BE+l);
for(IN=l;i<r;++i){T=pi;
domain PU;
dirty[u]=changed;
Ak[u]=l;
if(changed)AT[u]cl;
}
if(!changed){l=r+1;
NX;
}
I d=r-l,OD[8],seen[8][8][8]={};
B baseline=0;
LL OR=0;
I prevNode=l?p[l-1]:n,nextNode=r<n?p[r]:n;
fj{OD[j]=j;
T=p[l+j];
baseline+=arc(j?p[l+j-1]:prevNode,u);
OR+=(O[l+j]-O[l])*AO;
}
baseline+=arc(p[r-1],nextNode);
do{I KE=0,wrong=0,AR=prevNode;
LL sum=0,dc=-OR;
B VA=-baseline;
fj{KE|=OD[j]<<(3*j);
T=p[l+OD[j]];
if(As>l+j||HI[u]<l+j)++wrong;
VA+=arc(AR,u);
AR=u;
dc+=sum*AO;
sum+=AF;
}
if(wrong>1)NX;
VA+=arc(AR,nextNode)-UN*PR*dc;
LL le=0,rate=0;
fj{T=p[l+OD[j]];
rate+=AO;
if(!wrong||As>l+j||HI[u]<l+j){I b=j?p[l+OD[j-1]]:prevNode,e=AE==d?nextNode:p[l+OD[AE]];
B f=VA-arc(b,u)-arc(u,e);
A&opts=AT[u];
I&known=seen[OD[j]][j?OD[j-1]:d][AE==d?d:OD[AE]];
if(!known){opts.pb({l,r,b,e,l+j,KE,le,rate,f});
known=I(opts SI);
}
else if(f>opts[known-1].Ad)opts[known-1]={l,r,b,e,l+j,KE,le,rate,f};
}
le+=AF;
}}
WH(S next_permutation(OD,OD+d));
l=r+1;
}
for(T:domain){if(By)RT;
A&Z=rows[u];
Z cl;
A Aq=matrix.data()+u*n;
for(AC:domain){A&c=Aq[v];
if(Ak[u]==Ak[v]||Ak[v]>HI[u]||Ak[v]+cap-1<As){c={};
NX;
}
if(dirty[u]||dirty[v]){c={};
LL dx=AF-Ay,dy=AO-Az;
for(I h=0;h<I(AT[v]SI);++h){E&b=AT[v][h];
if(b.HO<As||b.HO>HI[u])NX;
Bi=dy*(O[b.LE]+b.le)-dx*(P[b.LE]+b.rate)-CF[u]+CF[v];
B va=b.Ad+arc(b.AR,u)+arc(u,b.af)-PR*UN*dc;
if(va>c.J)c={FL(va),h};
}}
if(c.patch>=0)Z.pb(v);
}
I Af=M(fan,I(Z SI));
S CX(Z BE,Z BE+Af,Z.ed,CK{RT Aq[i].J>Aq[j].J;});
Z.BQ(Af);
if(Af&&Aq[Z[0]].J>-slack)roots PU;
}
I PA[9],ticks=0;
B be=-12;
RC ke;
Q<BJ>US(n);
A close=H(AH,B ME){if(ME<be-3.)RT;
A TR=p;
CG{T=PA[i],v=PA[(AA)%k];
E&b=AT[v][matrix Ar.patch];
for(AJ=b.LE;x<b.RI;++x)TR[x]=x==b.HO?u:member(b.LE,b.KE,x-b.LE);
}
A c=EV(TR);
if(c.CT>BU||c.f<=ba.f+be/SC+1e-12)RT;
if(c.f<=Cu){for(BC;j<k;++j){T=PA[j],v=PA[(AE)%k];
if(expires[u]>=AP&&taboo[u]==Ak[v])RT;
}}
fi if(PS[i]+1<a[i].LE||PS[i]+1>a[i].RI)RT;
Bu if(PO>=AI)RT;
ke=c;
moved.assign(PA,PA+k);
be=(c.f-ba.f)*SC;
};
BL timed=FA;
A extend=H(A&&SE,I LN,B ME)->void{if(!(++ticks&127)&&By){timed=tr;
RT;
}
T=PA[LN-1];
A Z=matrix.data()+u*n;
if(LN>=shortest&&Z[PA[0]].patch>=0)close(LN,ME+Z[PA[0]].J);
if(LN>=AS||LN>=7)RT;
for(AC:rows[u]){if(US[Ak[v]])NX;
B TO=ME+Z[v].J;
if(TO<-slack||timed)BR;
US[Ak[v]]=1;
PA[LN]=v;
SE(SE,LN+1,TO);
US[Ak[v]]=0;
}};
for(T:roots){if(timed)BR;
PA[0]=u;
US[Ak[u]]=1;
extend(extend,1,0.);
US[Ak[u]]=0;
}
if(ke.p EM)BR;
if(ke.f>Cu){RR(ke);
stalls=0;
}
else if(++stalls>=14||ke.f<RB.f-35./SC)BR;
for(T:moved){taboo[u]=Ak[u];
expires[u]=AP+4;
}
previous=p;
ba=ke;
}};
E ringStop=M(CE,CL+Ax(200));
gateCycle(RB,ringStop,6,6,10,5.,1.,2);
}
if(useBand&&!ES&&Bj){using AW=un LL;
CA I D=37,beam=40;
AL Ba{AW rem;
I ta,FR,Y;
LL o,G;
B VA;
};
Q<Ba>Bs[D];
VI who(n),ma AN,SL(8192),US(8192);
Q<AW>ac AN,Bt AN;
I epoch=0;
VI donor BB;
for(I TU=1;CL<CE;++TU){co RE=DR;
A p=RB.p;
if(RE)S re(PB,p.ed);
BM=S MB,UN=.5*SC*IB;
CI k=M(n,D-1);
I SP=M(n,k+X(k*(1<<X(3))));
I L=X(n-SP+1),R=L+SP;
A ED=CK{if(!i||j==n)RT 0.;
T=p Ah,v=PJ;
if(RE)sw(u,v);
RT Cq;
};
I b[D]={L};
b[k]=R;
I FC=1;
if(evolve&&X(100)<70){BY=partner(RB);
if(id>=0){E&q=AT[id].p;
if(RE){donor[q.fr()]=-1;
Co donor[q[i]]=q Ah;
}
else{donor[q.BA()]=-1;
Co donor[q Ah]=q[i];
}
for(IN=L;i<R;++i)PS[pi]=i;
Q<S pair<B,I>>Aq;
for(AJ=L+1;x<R;++x){AC=donor[PX];
if(v<0)NX;
I y=AI;
if(y<=L||y>=R||p[y]!=v||x==y)NX;
B VA=ED(x,y)-.5*(ED(x,x)+ED(y,y))+.01*X(600);
Aq.EP(-VA,x);
}
I CO=M(13,I(Aq SI));
S CX(Aq BE,Aq BE+CO,Aq.ed);
for(BC;j<CO&&FC+2<k;++j){AJ=Aq[j].se,y=PS[donor[PX]];
for(I z:{x,y})if(ma[z]!=TU)b[FC++]=z,ma[z]=TU;
if(!X(3)){I z=DR?x-1-X(5):y+1+X(5);
if(z>L&&z<R&&ma[z]!=TU)b[FC++]=z,ma[z]=TU;
}}}}
for(Aa=FC;t<k;++t){AJ=-1;
for(I c=0;c<4;++c){I y=1+L+X(SP-1);
if(ma[y]!=TU&&(x<0||ED(y,y)<ED(x,x)))x=y;
}
if(x<0){do x=1+L+X(SP-1);
WH(ma[x]==TU);
}
ma[x]=TU;
b[t]=x;
}
S sort(b+1,b+k);
I lo[D]={},hi[D],WD[D]={};
AW ne[D]={};
LL o[D]={},G[D]={},po[D]={},pp[D]={};
fi PS[pi]=i;
FX{hi[x]=R;
WD[x]=b[x+1]-b[x];
for(IN=b[x];i<b[x+1];++i){T=pi;
who[u]=x;
lo[x]=MX(lo[x],(RE?n-AU:AB-1)-i+b[x]);
hi[x]=M(hi[x],(RE?n-AB:AU-1)-i+b[x]);
o[x]+=AF;
G[x]+=AO;
for(AC:(RE?Bf:Au[u]))if(AI>=L&&who[v]!=x)ne[x]|=1ull<<who[v];
}
if(RE)sw(o[x],G[x]);
po[x+1]=po[x]+o[x];
pp[x+1]=pp[x]+G[x];
}
for(IN=L;i<=R;++i)ac[i]=Bt[i]=0;
FX{fm{I y=bu(r);
lo[x]=MX(lo[x],lo[y]+WD[y]);
}}
for(AJ=k-1;x>=0;--x){fm{I y=bu(r);
hi[y]=M(hi[y],hi[x]-WD[y]);
}
ac[MX(L,lo[x])]|=1ull<<x;
if(hi[x]<R)Bt[hi[x]+1]|=1ull<<x;
}
for(IN=L+1;i<=R;++i){Bt[i]|=Bt Ah;
ac[i]=(ac[i]|ac Ah)&~Bt[i];
}
B s[D][D],br[D][D];
AW allow[D]={};
for(AQ;i<=k;++i){I LE=i==k?L:b[AA];
for(BC;j<=k;++j){s[i][j]=ED(LE,b[j])-.5*ED(LE,LE)-.5*ED(b[j],b[j]);
if(s[i][j]>=-30.)allow[i]|=1ull<<j;
br[i][j]=.1*MX(-60.,s[i][j]);
}}
Bs[0]={{(1ull<<k)-1,k,0,L,0,0,0.}};
for(Aa=0;t<k;++t){A&q=Bs[t+1];
q cl;
++epoch;
for(BC;j<I(Bs[t]SI);++j){E&h=Bs[t][j];
AW opt=HR&ac[h.Y];
if(k-t>8)opt&=allow[h.ta]|(-HR&HR);
for(AW r=opt;r;r&=r-1){AJ=bu(r),at=h.Y+WD[x];
if((ne[x]&HR)||(Bt[at]&HR&~UL))NX;
B v=h.VA+s[h.ta][x]-UN*((h.o-po[x])*G[x]-(h.G-pp[x])*o[x]);
I FI=bu(HR);
if(t+1==k)v+=s[x][k]-br[h.ta][x]-br[x][k];
else if(x==FI)v-=br[h.ta][x];
else{I AR=63-__builtin_clzll(HR&(UL-1));
I af=bu((HR|(1ull<<k))&(-2ull<<x));
v+=br[x][FI]+br[AR][af]-br[h.ta][FI]-br[AR][x]-br[x][af];
}
AW KE=HR*56+x;
BY=(KE^(KE>>18)^(KE>>36))&8191;
if(US[id]!=epoch||Cx.ta!=x||Cx.rem!=(HR^UL)){US[id]=epoch;
SL[id]=I(q SI);
q.EP();
}
else if(Cx.VA>=v)NX;
Cx={HR^UL,x,j,at,h.o+o[x],h.G+G[x],v};
}}
if(I(q SI)>beam){DH(q BE,q BE+beam,q.ed,[](A&x,A&y){RT x.VA>y.VA;});
q.BQ(beam);
}}
A&finals=Bs[k];
BY=-1;
for(AQ;i<I(finals SI);++i)if(finals[i].VA>1e-8&&(id<0||finals[i].VA>finals[id].VA))id=i;
if(id<0)NX;
A TR=p;
A dst=TR BE+R;
for(IN=k;i>0;--i){E&h=Bs[i][id];
AJ=h.ta;
dst=S copy_backward(PB+b[x],PB+b[x+1],dst);
id=h.FR;
}
if(RE)S re(TR BE,TR.ed);
RR(EV(TR));
}}
for(T:RB.p)Bv<<u+1<<' ';
Bv<<'\n';
RT 0;
}
if(n<=32&&!be EM){A LM=H(C VI&OD,LL&CT,B&g,B&e){VI Y;
measure(OD,Y,CT,g,e);
if(CT>BU)RT FA;
FU{if(Y[u]+1<AB||Y[u]+1>AU)RT FA;
}
FU{fv if(Y[u]>=Y[v])RT FA;
}
RT tr;
};
VI CB=be;
LL cc=0;
B cg=0,Cm=0;
if(LM(CB,cc,cg,Cm)){B Cn=OB(cc,cg,Cm);
for(I pass=0;pass<4;++pass){B PV=Cn;
VI passBest=CB;
for(AK=0;l<n;++l){FM{for(I r=W+1;r<=n;++r){VI N=CB;
S Bm(N BE+l,N BE+W,N BE+r);
LL Cy=0;
B Cz=0,DA=0;
if(!LM(N,Cy,Cz,DA))NX;
CD VA=OB(Cy,Cz,DA);
if(VA>PV+1e-12){PV=VA;
passBest=Bh(N);
}}}}
if(PV<=Cn+1e-12)BR;
CB=Bh(passBest);
Cn=PV;
LM(CB,cc,cg,Cm);
be=CB;
}}}
for(T:be)Bv<<u+1<<' ';
Bv<<'\n';
}
