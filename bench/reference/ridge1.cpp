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
#define FZ(i,b) for(int i=0;i<b;++i)
#define FR(i,a,b) for(int i=a;i<b;++i)
#define TO(i,a,b) for(int i=a;i<=b;++i)
#define DN(i,a,b) for(int i=a;i>=b;--i)
#define IN(i,r) for(int i:r)
#define SK(c) if(c)continue
#define EX(c) if(c)return
#define RF(c) if(c)return false
#define BK(c) if(c)break
#define AL(x) x.begin(),x.end()
#define I int
#define AC const
#define E auto
#define G double
#define N out
#define CT cost
#define LE left
#define RI right
#define T pin
#define RT return
#define X draw
#define SC score
#define PS position
#define si size
#define CA candidate
#define BU budget
#define RB refBest
#define Z key
#define Y row
#define OD order
#define PO pos
#define GP gaps
#define MD mid
#define LN len
#define CO count
#define VA value
#define BL bool
#define SL slot
#define PI pitch
#define PB push_back
#define ED edge
#define LO lost
#define PA path
#define sc scale
#define LA last
#define AG low
#define NE next
#define MA mask
#define UN unsigned
#define va val
#define fr front
#define CH child
#define DE dest
#define BA back
#define HI high
#define TE temp
#define EN end
#define GN gain
#define LI limit
#define WE weak
#define TA target
#define be best
#define FL float
#define RC RefCandidate
#define un unit
#define BI bits
#define RE rev
#define RK risk
#define QS qsum
#define HO hole
#define ca cap
#define ex extra
#define AJ debt
#define HE heap
#define as static_cast
#define FO focus
#define AK pick
#define ST stride
#define st struct
#define RA rank
#define PL place
#define AO state
#define ME merit
#define an anchors
#define ma mark
#define WD width
#define TR true
#define ro root
#define AQ before
#define ac active
#define RO route
#define FA false
#define BO bound
#define re reverse
#define At prev
#define FI first
#define Ae from
#define PR price
#define SO sorted
#define WH while
#define EV evaluate
#define RR refRecord
#define Aa Mask
#define AT depth
#define AV code
#define ta take
#define AW pool
#define US used
#define SW sweep
#define BR bridge
#define Ab tail
#define BB until
#define tr trial
#define CQ links
#define ba base
#define fo forward
#define PE peak
#define Ag chosen
#define Ah step
#define Ai round
#define IB invBudget
#define CU cutoff
#define OG openGraph
#define TU turn
#define OF offset
#define NX continue
#define BQ forbidden
#define Ak attempt
#define pr prefix
#define fi fixed
#define pe penalty
#define Al currents
#define DI distance
#define la layer
#define An result
#define af after
#define Ao loan
#define CR credit
#define RM refMoveBlock
#define SP span
#define Ap region
#define QU quality
#define Au expanded
#define SE self
#define ne need
#define Av profit
#define ra rate
#define Aw choices
#define NS nextState
#define BC total
#define Bp strong
#define DX __attribute__
#define SH short
#define BD incoming
#define BF color
#define di disconnected
#define GU guided
#define BS context
#define BT remaining
#define RS refStarts
#define BV deadline
#define RP riskPrice
#define bi bills
#define bs BeamState
#define bl blocks
#define BX radius
#define BY reset
#define BZ refresh
#define Ba relief
#define Bb chain
#define OT other
#define Bc swarm
#define Bd receive
#define JP joinPrice
#define Be pending
#define CS gather
#define Bf remember
#define Bq initial
#define Br resize
#define Bs pop_back
#define Bt State
#define pa parent
#define so solve
#define Bu dense
#define Bv regret
#define rs randomState
#define Bw cushion
#define DC deltaCost
#define OQ oldQuality
#define CV rotate
#define Bx stream
#define le length
#define GR group
#define By level
#define Bz current
#define CB points
#define CC sizes
#define CW indegree
#define OB objective
#define NL nextLayer
#define CX signal
#define SM sparseMode
#define DG deltaGain
#define CY deltaRisk
#define CZ source
#define Ca across
#define SS stopSA
#define Cb linked
#define Cc locked
#define Cn touched
#define pl plateau
#define se second
#define KE keeper
#define Cd stages
#define Ce expired
#define cb currentBest
#define RW rawWindow
#define MS maskSize
#define bu __builtin_ctzll
#define Co constexpr
#define HP highPos
#define EP emplace_back
#define us useSeam
#define Cp bandEnd
#define Cq potential
#define Cr pop_heap
#define pu push_heap
#define OR original
#define OS outputSum
#define NT nth_element
#define TK traceKind
#define bo beforeOf
#define DB _Find_first
#define lr linkRisk
#define WP wallPrice
#define DD partial_sort
#define DF count_if
#define SF swapFixed
#define NF nearFixed
#define ll leftLength
#define DH cooldown
#define FC firstCut
#define PV passValue
#define PM predecessorMask
#define DY __builtin_ctz
#define DZ beamLimit
#define rw riskWeight
#define Da cheapestOnly
#define NQ newQuality
#define Db unreachable
#define Dc likelihood
#define LS leftSlack
#define Dd rightSlack
#define ES extendSeam
#define De startWidth
#define Df __builtin_ia32_minpd
#define LM legalMeasured
#define cc currentCost
#define cg currentGain
#define Dg currentRisk
#define Dh currentValue
#define Dr candidateCost
#define Ds candidateGain
#define Dt candidateRisk
#define Q std::vector
#define S std::
#define H AC E
#define LL long long
#define CL Clock::now()
#define CI AC I
#define CD AC G
#define fz FZ(u,n)
#define SI .si()
#define BE .begin()
#define AB I u
#define Ax CT<=BU
#define J [&]
#define Aq IN(v,NE[u])
#define AR FZ(i,n)
#define AM PS[u]
#define ga GN[u][v]
#define AI PS[v]
#define ri RK[u][v]
#define XR x.RI-x.LE
#define co AC BL
#define rb RB.CT
#define Cf for(E[u,v]:edges)
#define UP [u*PI+v]
#define Bg FZ(v,n)
#define Ar [u*n+v]
#define Bh IN(v,At[u])
#define ai as<I>
#define EM .empty()
#define MO ((more&4095)-(less&4095))
#define AA i+1
#define pi p[i]
#define mo ((more>>12)-(less>>12))
#define AX I j
#define Ac fr[0]
#define MB max(1.,QS+RB.g)
#define AP I l
#define DU d[u]
#define AS (n+1)
#define AY I i
#define PU .PB(u)
#define M S min
#define W S max
#define VI Q<I>
#define AU a[u].RI
#define AD a[u].LE
#define AE a[u].N
#define AN a[u].T
#define pb p BE
#define AZ AC LL
#define BG S chrono::milliseconds
#define DJ ((I)HE SI==WD)
#define Ay a[v].LE
#define CE DX((always_inline))
#define VD Q<G>
#define Cs IN(u,slots[j])
#define Am S uint64_t
#define Ad I v
#define Du as<G>(CT)/BU-0.002*e
#define Af I x
#define TP TE*logProb[X(8192)]
#define CF S move
#define CG S fill
#define Cg Q<UN char>
#define Ct J(AY,AX)
#define Cu EX(AM!=i)
#define DO G SC
#define Az AG[u]
#define Di ga-.002*sc*ri
#define Bi S abs
#define ev EV(OD)
#define CP c.p
#define Cv (AC Agent&x)
#define BW LL CT
#define Cw S array
#define Ch S cout
#define sw S swap
#define CJ a[v].RI
#define BH CT+dc
#define BJ CA.Ax
#define Ci CH.scar
#define HR h.rem
#define DR X(2)
#define Dj prior[j*n+u]
#define nf (ns.ex>0)FZ(k,ns.ex)
#define AF j+1
#define BM (n,-1)
#define Dv TO(u,0,n)TO(v,0,n)
#define AH n-1
#define DK !BQ Ar&&AD
#define Cx start+BG
#define Dk CJ&&AU+1>=Ay
#define ed EN()
#define DA data()
#define GA GP[l]
#define DL I(PA SI)
#define Dx S CV(OD BE+l,OD BE+m,OD BE+r)
#define Dy a[CP[m-1]].RI<r||a[CP[m]].LE>l+1
#define cl .clear()
#define Aj [i-1]
#define Dl J(Af,I y)
#define Dz Cn[WE]==stamp&&height[WE]>=SC
#define EA I(NE SI)==ca&&Z<=NE.fr().Z
#define Dw (CS?7:SW?14:12)
#define li CQ[u]
#define qs QS+CA.g
#define EB S numeric_limits<LL>::max()
#define Bj LL N
#define Cj S cin
#define Bk CD sc
#define Bl fz Bg
#define Bm a[v].N
#define Bn a[v].T
#define Ck CL>=BB
#define As RB.f
#define Bo RB.Ax
#define PJ p[j]
#define dr X(5)
#define CK SC[k]
#define Cl ask[u]
#define al (AL(HE))
#define DM fr[b.Ae]
#define Cm FZ(j,n)
#define PX p[x-1]
#define Dm TO(PO,1,n)
#define Dn Bp.EP(u,v)
#define DP FR(i,1,n)
#define EC for(I run=0;CL<SS;++run)
#define BN GP[r]
#define Do IN(u,topo)
#define sk SK(deg[u]||AD>PO||PO>AU)
#define FM for(Aa r=ne[x];r;r&=r-1)
#define CM LL dc
#define cr AC RC
#define CN hi[u]
#define UL (1ull<<x)
#define Dp J(AB,Ad)
#define Cy FZ(i,k)
#define Dq q[SL[id]]
#define EE [](AC bs&lhs,AC bs&rhs)
#define DQ S sqrt
#define DS S copy
#define DT AC Ring
#define BP CH.p
#define DV mate[v]
#define Cz bid[u]
#define DW send[u]
#define IS isStrong(u,v)
#define br b.r-b.m
#define VP (v>>12)*16-RP*(v&4095)
#define EF ED(src(q,ro),EN(q,ro))
st Agent{G q;Bj,T,pout;I LE,RI;};st Move{BW;G GN,RK;};
#pragma GCC optimize("O3")
I main(){using Clock=S chrono::steady_clock;H start=CL;H stop=Cx(2490);S ios::sync_with_stdio(FA);Cj.tie(nullptr);I n;LL Bq,BU;
if(!(Cj>>n>>Bq>>BU))RT 0;
Q<Agent>a(n);G QS=0;for(E&x:a){Cj>>x.q>>x.N>>x.T>>x.pout;QS+=x.q;}Q<Q<G>>GN(n,VD(n));Q<Q<G>>RK(n,VD(n));
E readMatrix=[](Q<Q<G>>&matrix){S string token;for(E&Y:matrix)for(G&x:Y){Cj>>token;I VA=0,divisor=1;BL fractional=FA;
for(char ch:token){if(ch=='.'){fractional=TR;
NX;}VA=10*VA+(ch-'0');if(fractional)divisor*=10;}x=as<G>(VA)/divisor;}};readMatrix(GN);readMatrix(RK);I m;Cj>>m;
Q<S pair<I,I>>edges(m);Q<Q<I>>NE(n),At(n);VI CW(n);for(E&[u,v]:edges){Cj>>u>>v;--u;--v;NE[u].PB(v);At[v]PU;++CW[v];}
for(E&x:a)Cj>>x.LE>>x.RI;
H RW=a;S queue<I>q;AR if(!CW[i])q.push(i);VI topo;VI deg=CW;WH(!q EM){AB=q.fr();q.pop();topo PU;Aq if(--deg[v]==0)q.push(v);}
Do Aq Ay=W(Ay,AD+1);
DN(z,AH,0){AB=topo[z];
Aq AU=M(AU,CJ-1);}E measure=J(AC VI&OD,VI&PS,LL&CT,G&g,G&e){PS.Br(n);FZ(k,n)PS[OD[k]]=k;LL BS=Bq;CT=0;g=0;e=0;FZ(k,n){AB=OD[k];
CT+=AN*BS+a[u].pout*AE;BS+=AE;if(k+1<n)g+=GN[u][OD[k+1]],e+=RK[u][OD[k+1]];}};E OB=J(BW,G g,G e){G QU=QS+g;
if(QS+100.0*(AH)==0)RT-Du;
if(QU<=0)RT-1e100-Du;
RT S log(QU)-Du;};VI PS(n),be;CD riskScale=0.002*(QS+85*(AH));if(n<=22){G bestValue=-1e100;st bs{Am MA=0;I LA=-1;BW=0;G g=0;
G e=0;G RA=-1e100;Cw<UN char,22>OD{};};Q<Am>PM(n,0);Bg{IN(u,At[v])PM[v]|=(Am{1}<<u);}AC Am MS=Am{1}<<n;Q<LL>OS(MS,0);
for(Am MA=1;MA<MS;++MA){AC Am bit=MA&(~MA+1);
CI u=ai(bu(bit));OS[MA]=OS[MA^bit]+AE;}Q<LL>BT(MS,BU+1);BT.BA()=0;Q<UN>eligible AS;fz TO(k,AD,AU)eligible[k]|=1u<<u;
DN(MA,I(MS)-2,0){CI PL=1+__builtin_popcount(UN(MA));
AZ ctx=Bq+OS[MA];for(UN avail=eligible[PL]&~UN(MA);avail;avail&=avail-1){CI u=DY(avail);SK(PM[u]&~Am(MA));H&x=a[u];
BW=ctx*x.T+x.N*x.pout+BT[MA|(1<<u)];BT[MA]=M(BT[MA],CT);}}CI DZ=n<=18?9000:6000;
AC Cw<G,9>rankRisk={0.0000,0.0010,0.0020,0.0035,0.0050,0.0100,0.0200,0.0350,0.0600};for(G rw:rankRisk){Q<bs>beam(1),Au;
FZ(PO,n){Au cl;
Au.reserve(beam SI*4);for(AC bs&AO:beam){fz{AC Am bit=Am{1}<<u;SK(AO.MA&bit);CI PL=PO+1;SK(PL<AD||PL>AU);SK((PM[u]&~AO.MA)!=0);
AZ nextCost=AO.CT+AN*(Bq+OS[AO.MA])+a[u].pout*AE;AZ lowerCost=nextCost+BT[AO.MA|bit];SK(lowerCost>BU);bs NS=AO;NS.MA|=bit;
NS.LA=u;NS.CT=nextCost;if(AO.LA>=0){NS.g+=GN[AO.LA][u];NS.e+=RK[AO.LA][u];}NS.OD[PO]=u;CD QU=QS+NS.g;
CD qualityTerm=rw>=0.035?0.0:(QU>0?S log(QU):-1e100);CD costTerm=rw>=0.060?0.0:-as<G>(lowerCost)/BU;
NS.RA=qualityTerm+costTerm-rw*NS.e;Au.PB(NS);}}BK(Au EM);if(ai(Au SI)>DZ){S NT(Au BE,Au BE+DZ,Au.ed,EE{RT lhs.RA>rhs.RA;});
Au.Br(DZ);}S sort(AL(Au),EE{RT lhs.RA>rhs.RA;});beam.swap(Au);}for(AC bs&AO:beam){SK(AO.MA!=MS-1);VI OD(n);
FZ(k,n)OD[k]=AO.OD[k];
CD VA=OB(AO.CT,AO.g,AO.e);if(be EM||VA>bestValue){bestValue=VA;be=OD;}}}}if(n>22){st RC{VI p;BW=0;G g=0,e=0,f=-1e100;};
Cg BQ(n*n,0);st Arc{G GN,RK;};Q<Arc>arcs(n*n);Bl arcs Ar={ga,ri};Cf BQ[v*n+u]=1;if(m>=4*n){Cg reach(n*n);DN(i,AH,0){AB=topo[i];
Aq{reach Ar=1;
FZ(w,n)if(reach[v*n+w]){reach[u*n+w]=1;
BQ[u*n+w]=BQ[w*n+u]=1;}}}}S mt19937 refRng(2291);E EV=J(AC VI&OD){RC c;CP=OD;measure(OD,PS,c.CT,c.g,c.e);c.f=OB(c.CT,c.g,c.e);
RT c;};Q<RC>RS;Q<Q<I>>refSeen;VD costKey(n);fz costKey[u]=S log1p(as<G>(AE)/AN);FZ(Ak,48){VI deg=CW,OD;I LA=-1;BL ok=TR;
CD beta=0.5*(Ak%12);Dm{I Ag=-1;G bestKey=1e100;fz{sk;G Z=(AU-PO)+beta*costKey[u]+0.25*(refRng()*(1.0/4294967296.0));
if(LA>=0&&Ak>0)Z+=(Ak%4)*(arcs[LA*n+u].RK-0.02*arcs[LA*n+u].GN);
if(Z<bestKey)bestKey=Z,Ag=u;}if(Ag<0){ok=FA;break;}OD.PB(Ag);deg[Ag]=-1;IN(v,NE[Ag])--deg[v];LA=Ag;}
SK(!ok||S find(refSeen BE,refSeen.ed,OD)!=refSeen.ed);
refSeen.PB(OD);RS.PB(ev);}if(RS EM){VI deg=CW,OD;Dm{I Ag=-1;fz{sk;if(Ag<0||AU<a[Ag].RI)Ag=u;}BK(Ag<0);OD.PB(Ag);deg[Ag]=-1;
IN(v,NE[Ag])--deg[v];}if(ai(OD SI)!=n){TO(i,1,n)Ch<<i<<(i==n?'\n':' ');RT 0;}RS.PB(ev);}
S sort(AL(RS),J(cr&x,cr&y){if((x.Ax)!=(y.Ax))RT x.Ax;RT x.CT>BU?x.CT<y.CT:x.f>y.f;});RC RB=RS.fr();
E RR=J(cr&CA){if(rb>BU?CA.CT<rb:(BJ&&CA.f>As+1e-12)){RB=CA;}};E cheapestChains=J(){fz EX(At[u]SI>1||NE[u]SI>1);
st Block{I head,Ab;Bj,T;};E earlier=[](AC Block&x,AC Block&y){RT x.N*y.T<y.N*x.T;};Q<Block>bl;
FZ(ro,n)if(At[ro]EM){CI FI=ai(bl SI);
for(AB=ro;;u=NE[u][0]){Block b{u,u,AE,AN};
WH(ai(bl SI)>FI&&earlier(b,bl.BA())){H&AQ=bl.BA();
b.head=AQ.head;b.N+=AQ.N;b.T+=AQ.T;bl.Bs();}bl.PB(b);BK(NE[u]EM);}}S stable_sort(AL(bl),earlier);VI OD;
for(H&b:bl){for(AB=b.head;;u=NE[u][0]){I PO=ai(OD SI)+1;
EX(AD>PO||PO>AU);
OD PU;BK(u==b.Ab);}}RR(ev);};if(rb>BU)cheapestChains();E optimizeWindows=J(){Co I maxWidth=14;Q<Q<I>>ac AS;VI SL(n),due AS;
I WD=0;Dm{I occupied=0;fz{SK(AD>PO||AU<PO);ac[PO]PU;if(AD<PO)occupied|=1<<SL[u];}WD=W(WD,ai(ac[PO]SI));RF(WD>maxWidth);
IN(u,ac[PO]){if(AD==PO){SL[u]=DY(~as<UN>(occupied));
occupied|=1<<SL[u];}if(AU==PO)due[PO]|=1<<SL[u];}}st Bt{I MA,LA,pa;LL BS,CT;G VA;};st Trace{I LA,pa;};VI lookup(WD*(1<<WD),-1);
VI required(n);Q<Q<Trace>>history AS;H BV=M(stop,CL+BG(600));E so=J(G QU,G weight,BL Da){Q<Bt>la={{0,-1,-1,Bq,0,0.0}},NL;
Dm{if(CL>=BV)RT RC{};
I available=0;I bySlot[maxWidth];IN(u,ac[PO]){available|=1<<SL[u];bySlot[SL[u]]=u;required[u]=0;
Bh if(CJ>=PO)required[u]|=1<<SL[v];}NL cl;FZ(i,ai(la SI)){AC Bt&s=la[i];CI forced=due[PO]&~s.MA;SK(forced&(forced-1));
I options=forced?forced:(available&~s.MA);WH(options){CI bit=options&-options;options^=bit;CI k=DY(as<UN>(bit));CI u=bySlot[k];
SK(required[u]&~s.MA);
CI MA=(s.MA|bit)&~due[PO];AZ add=AN*s.BS+a[u].pout*AE;AZ CT=s.CT+add;G VA=s.VA;if(!Da){VA-=weight*as<G>(add)/BU;
if(s.LA>=0)VA+=GN[s.LA][u]/QU-0.002*RK[s.LA][u];}I&id=lookup[MA*WD+k];if(id<0){id=ai(NL SI);NL.PB({MA,u,i,s.BS+AE,CT,VA});}
else{Bt&old=NL[id];
if(Da?CT<old.CT:VA>old.VA)old={MA,u,i,s.BS+AE,CT,VA};}}}history[PO]cl;for(H&s:NL){lookup[s.MA*WD+SL[s.LA]]=-1;
history[PO].PB({s.LA,s.pa});}la.swap(NL);}if(la EM)RT RC{};I bestId=0;
FR(i,1,ai(la SI)){if(Da?la[i].CT<la[bestId].CT:la[i].VA>la[bestId].VA)bestId=i;}VI OD(n);
for(I PO=n;PO>0;--PO){H&Ah=history[PO][bestId];
OD[PO-1]=Ah.LA;bestId=Ah.pa;}E An=ev;RR(An);RT An;};if(rb>BU)so(1.0,0.0,TR);G TA=W(1.0,QS+RB.g);FZ(pass,5){E An=so(TA,1.0,FA);
RF(An.p EM);
if(An.CT>BU){G AG=1.0,HI=2.0;
FZ(Ah,12){An=so(TA,HI,FA);
RF(An.p EM);
BK(An.Ax);
AG=HI;HI*=2.0;}FZ(Ah,8){G MD=(AG+HI)/2;An=so(TA,MD,FA);RF(An.p EM);if(An.Ax)HI=MD;else AG=MD;}RT FA;}CD actual=QS+An.g;
if(actual==TA)RT TR;
RF(actual<=0.0);
TA=actual;}RT FA;};if(optimizeWindows()){IN(u,RB.p)Ch<<u+1<<' ';Ch<<'\n';RT 0;}E repairPaths=J(){EX(m<n-20);
VI mate BM,seen BM,CH BM;E match=J(E&&SE,AB,I id)->BL{Aq if(seen[v]!=id){seen[v]=id;if(DV<0||SE(SE,DV,id)){DV=u;RT TR;}}RT FA;};
Do match(match,u,u);
Bg if(DV>=0)CH[DV]=v;
Q<Q<I>>paths;VI un,owner(n),index(n);I CO=1;IN(ro,topo)if(mate[ro]<0){VI PA;for(AB=ro;u>=0;u=CH[u]){owner[u]=I(paths SI);
index[u]=DL;PA PU;}un.PB(CO);EX(CO>2000000/(1+DL));CO*=1+DL;paths.PB(CF(PA));}I w=I(paths SI);Q<LL>CT(CO,BU+1),ctx(CO);
VI LA(CO,-1),taken(w);CT[0]=0;ctx[0]=Bq;H BB=M(stop,CL+BG(430));FZ(s,CO-1){EX((s&2047)==0&&Ck);SK(CT[s]>BU);I PO=1;
FZ(k,w){taken[k]=s/un[k]%(1+I(paths[k]SI));
PO+=taken[k];}FZ(k,w){SK(taken[k]==I(paths[k]SI));AB=paths[k][taken[k]];SK(PO<AD||PO>AU);BL ok=TR;
Bh if(taken[owner[v]]<=index[v]){ok=FA;
break;}SK(!ok);I t=s+un[k];LL VA=CT[s]+ctx[s]*AN+AE*a[u].pout;if(VA<CT[t]){CT[t]=VA;ctx[t]=ctx[s]+AE;LA[t]=u;}}}EX(CT.BA()>BU);
VI OD(n);I s=CO-1;DN(i,AH,0){OD[i]=LA[s];s-=un[owner[OD[i]]];}RR(ev);};if(rb>BU)repairPaths();Cg CX;I TK=-1,traceCut=0;
E decode=J(){EX(n>500);I cnt[3][201]={};G hit[3][201]={},sum=0,sq=0;E Z=J(AB,Ad,I k){H&e=arcs Ar;
RT I(k==0?e.GN:(k==1?0:e.GN)+100*(1-e.RK));};Bl if(u!=v){E&x=a[u];E&y=a[v];I overlap=M(x.RI+1,y.RI)-W(x.LE+1,y.LE)+1;
I area=(XR+1)*(y.RI-y.LE+1);G w=S clamp(G(n*overlap)/area,0.,8.);sum+=w;sq+=w*w;FZ(k,3){I t=Z(u,v,k);++cnt[k][t];hit[k][t]+=w;}}
G mean=sum/(n*(AH)),var=sq/(n*(AH))-mean*mean;G HI=5.;I kind=-1,cut=0;FZ(k,3){I d=0;G s=0;for(I t=200;t>0;--t){SK(!cnt[k][t]);
d+=cnt[k][t];s+=hit[k][t];BK(d>32*n);SK(d<n/2);G z=(s-d*mean)/DQ(d*W(.01,var));I gap=1;WH(gap<t&&!cnt[k][t-gap])++gap;
z*=1.+.025*M(20,gap-1);if(z>HI)HI=z,kind=k,cut=t;}}if(kind<0&&var<.01){I d=0;for(I t=100;t>0&&d<=2*n;--t){d+=cnt[0][t];
if(d>=AH&&d<=2*n){kind=0;
cut=t;break;}}}EX(kind<0);if(HI>5&&HI<3*DQ(n))TK=kind;traceCut=cut;I pins=0;for(E&x:a)pins+=x.LE==x.RI;
if(n>=280&&HI>6&&HI<3*DQ(n)&&pins<=n/50)CX.assign(n*n,0);
Q<Q<I>>in(n),N(n),live(n);fz{FR(j,AD-1,AU)live[j]PU;Bg if(u!=v&&DK<Dk&&Z(u,v,kind)>=cut){N[u].PB(v);in[v]PU;if(!CX EM)CX Ar=1;}}
I BX=0;for(E&x:RW)if(XR<AH)BX=W(BX,(XR+1)/2);BX+=2+BX/25;VI AG(n),HP(n);fz{E&x=RW[u];Az=AD-1;HP[u]=AU-1;
if(XR<AH){Az=W(Az,x.RI-BX-1);
HP[u]=M(HP[u],x.LE+BX-1);}}using Aa=S bitset<500>;Q<Aa>pr AS;Cm pr[AF]=pr[j],pr[AF].set(j);E BB=CL+BG(105);
E so=J(E&&SE,Q<Aa>d,I AT)->BL{I LA=n*n+1;VI bo BM,afterOf BM;FZ(Ai,100){RF(Ck);Aa any,multi,fi;I BC=0,branch=-1,few=n+1;
fz{I k=DU.CO();
RF(!k);
BC+=k;if(k==1){RF((fi&DU).any());fi|=DU;}else if(k<few)branch=u,few=k;multi|=any&DU;any|=DU;}RF(I(any.CO())!=n);
if(BC==n){VI p(n);
fz p[DU.DB()]=u;
Cf RF(DU.DB()>=d[v].DB());
E c=EV(p);RF(c.CT>BU);RR(c);RT TR;}if(LA==BC){RF(AT>=36||BC>80*n);for(AX=d[branch].DB();j<n;j=d[branch]._Find_next(j)){RF(Ck);
E tr=d;tr[branch].BY().set(j);if(SE(SE,CF(tr),AT+1))RT TR;}RT FA;}LA=BC;fz{if((DU&~multi).any()){DU&=~multi;RF(DU.CO()>1);}
if(DU.CO()>1)DU&=~fi;}Do{AX=DU.DB();RF(j>=n);Aq d[v]&=~pr[AF];}DN(i,AH,0){AB=topo[i],j=AU-1;WH(j>=0&&!DU[j])--j;RF(j<0);
Bh d[v]&=pr[j];}Do{Aa AQ,af;AQ.set(0);af.set(AH);I pred=-1,succ=-1;E add=[](I&id,AB){id=id==-1?u:-2;};
IN(v,in[u])if(afterOf[v]<0||afterOf[v]==u){E t=d[v]<<1;
if((DU&t).any())add(pred,v),AQ|=t;}IN(v,N[u])if(bo[v]<0||bo[v]==u){E t=d[v]>>1;if((DU&t).any())add(succ,v),af|=t;}DU&=AQ&af;
if(pred>=0&&!DU[0]){d[pred]&=DU>>1;
if(afterOf[pred]<0)afterOf[pred]=u,LA=n*n+1;}if(succ>=0&&!DU[AH]){d[succ]&=DU<<1;if(bo[succ]<0)bo[succ]=u,LA=n*n+1;}}}RT FA;};
I tails=0;for(E&Y:N)tails+=Y EM;FZ(mode,2&&tails<=1){Q<Aa>d(n);fz{DU=pr[AU]&~pr[AD-1];if(!mode){if(Az>HP[u]){DU.BY();break;}
DU&=pr[HP[u]+1]&~pr[Az];}}EX(so(so,CF(d),0));}};decode();E isStrong=Dp{RT CX EM?ga>45:CX Ar!=0;};Q<S pair<I,I>>Bp;I ac=0,Bu=0;
FZ(u,n&&Bu<=8*n){Bg Bu+=IS;
BL has=FA;Bg if(IS&&u!=v&&DK<Dk){Dn;has=TR;}ac+=has;}I fi=0,narrow=0;for(H&v:a){fi+=v.LE==v.RI;narrow+=v.RI-v.LE<=2;}
co pinned=fi||narrow>n/25;co SM=(m||!CX EM||(pinned&&Bo))&&ac*2>=n&&Bu<=8*n;CI PI=n+1;VI AV(PI*PI);
Bl AV UP=I(ga*1000+.5)*4096+I(ri*1000+.5);
st Gap{Bj,T;I Y,TA,LO,Bv;};VI desired AS;G lr=riskScale;I RP=I(lr*16+.5);Q<Gap>GP AS;E BZ=J(AC VI&p,AP,I r){I Y=(l?p[l-1]:n)*PI;
Bj=GA.N,T=GA.T;TO(i,l,r){Ad=i<n?pi:n;CI LO=AV[Y+v],aim=i&&i<n?desired[p Aj]:0;
CI Bv=aim?((aim>>12)-(LO>>12))*16-RP*((aim&4095)-(LO&4095)):0;GP[i]={N,T,Y,v,LO,Bv};if(i<r){AI=i;N+=Bm;T+=Bn;Y=v*PI;}}};
if(rb>BU){H BB=CL+BG(45);
VI lo(n),hi(n);WH(rb>BU&&CL<BB){E&p=RB.p;BZ(p,0,n);AR{AB=pi;lo[i]=AD-1;hi[i]=AU-1;Bh lo[i]=W(lo[i],AI+1);Aq hi[i]=M(hi[i],AI-1);
}LL bestChange=0;AP=-1,r=-1;AR{H&u=a[pi];TO(j,AA,hi[i])if(lo[j]<=i){H&v=a[PJ];
CM=v.N*u.T-u.N*v.T+(v.N-u.N)*(GP[j].T-GP[AA].T)+(u.T-v.T)*(GP[j].N-GP[AA].N);if(dc<bestChange)bestChange=dc,l=i,r=j;}}BK(l<0);
sw(p[l],p[r]);RB=EV(p);}}UN rs=22736231;E X=J(UN BO){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;RT I((Am(rs)*BO)>>32);};G logProb[8192];
FZ(i,8192)logProb[i]=S log((i+.5)/8192);
CD IB=1./BU;G WP=0.,Bw=0.;I edgeFloor=0;E Ao=J(I c)CE{if(!c)RT 0;RT W(0,edgeFloor-((c>>12)*16-RP*(c&4095)));};
E tryRotate=J(RC&CA,AP,I MD,I r,Move change,G CU)DX((noinline)){H[DC,DG,CY]=change;CD OQ=qs;CD NQ=OQ+DG;CD pe=G(DC)*IB+.002*CY;
I walls=0,released=0;E pressure=J(AB,I old,I DE){if(old<DE){walls+=DE+1>=AU&&old+1<AU;released+=old-1<=AD&&DE-1>AD;}
else{walls+=DE-1<=AD&&old-1>AD;
released+=old+1>=AU&&DE+1<AU;}};FR(i,l,MD){AB=CA.pi;EX(AA+r-MD>AU);if(WP)pressure(u,AA,AA+r-MD);
if(MD-l<=r-MD)Aq EX(AI>=MD&&AI<r);}FR(j,MD,r){Ad=CA.PJ;EX(AF-(MD-l)<Ay);if(WP)pressure(v,AF,AF-(MD-l));
if(MD-l>r-MD)IN(u,At[v])EX(AM>=l&&AM<MD);}CD delta=OQ>0&&NQ>0?S log(NQ/OQ)-pe:OB(CA.CT+DC,CA.g+DG,CA.e+CY)-CA.f;
EX(BJ&&delta<CU+WP*M(2,walls-released));
S CV(CA.pb+l,CA.pb+MD,CA.pb+r);BZ(CA.p,l,r);CA.CT+=DC;CA.g+=DG;CA.e+=CY;CA.f=OQ>0&&NQ>0?CA.f+delta:OB(CA.CT,CA.g,CA.e);RR(CA);};
co Al=n>=200&&!pinned&&m&&(m>=2*n||n>=250);VI sale AS,bid AS;I HO=-1;Co G forgive=.65/16000.;Q<FL>CR;
E RM=J(RC&CA,AP,I MD,I r,G TE,G Ba=0.)CE{AZ DC=(BN.N-GP[MD].N)*(GP[MD].T-GA.T)-(GP[MD].N-GA.N)*(BN.T-GP[MD].T);
EX(BJ&&CA.CT+DC>BU);
H&x=GA;H&y=GP[MD];H&z=BN;CI xy=AV[x.Y+y.TA],yz=AV[y.Y+z.TA],zx=AV[z.Y+x.TA];CI more=xy+yz+zx;CI less=x.LO+y.LO+z.LO;
CD DG=mo*.001;CD CY=MO*.001;CD OQ=qs;CD PR=G(DC)*IB;CD pe=PR+0.002*CY;G CU=TP;if(Ba&&BJ){if(n<350)CU+=.65*PR*Ba;
CU-=Ba*(CR[x.Y+y.TA]+CR[y.Y+z.TA]+CR[z.Y+x.TA]-CR[x.Y+x.TA]-CR[y.Y+y.TA]-CR[z.Y+z.TA]);}
if(Bw&&BJ)CU+=Bw*(Ao(x.LO)+Ao(y.LO)+Ao(z.LO)-Ao(xy)-Ao(yz)-Ao(zx));
if(CA.CT>BU){EX(-PR<CU*.04);}else EX(OQ>0&&DG<(pe+CU)*OQ);tryRotate(CA,l,MD,r,{DC,DG,CY},CU);};CI fanout=M(16,AH);
st Picks{UN SH ids[16],CO;I si()AC{RT CO;}BL empty()AC{RT!CO;}I operator[](Af)AC{RT ids[x];}};Q<Picks>CQ(n),BD(n);
E rankLinks=J(G fee){for(E&Y:BD)Y.CO=0;Q<Cw<FL,16>>bestIn(n);VI lo(n),hi(n);VD ME(n);if(fee&&Al){fz lo[u]=AD-1,CN=AU;
Cf{lo[v]=W(lo[v],AM+1);
CN=M(CN,AI);}}fz{VI Y;Bg if(u!=v&&DK<Dk)Y.PB(v);IN(v,Y){ME[v]=ga-lr*ri;if(fee){H&x=GP[AM+1],&y=GP[AI];LL d=y.N-x.N,b=y.T-x.T;
if(!Al){ME[v]-=fee*W(0LL,M(Bm*b-Bn*d,AN*d-AE*b));
NX;}AY=AM+1,j=AI;LL cv=Bm*b-Bn*d,cu=AN*d-AE*b;BL av=i<j?lo[v]<=i:hi[v]>=i,au=i<j?CN>=j:lo[u]<=j;
ME[v]-=(6.*Bi(i-j)/(Bi(i-j)+5.))+fee*W(0LL,av==au?M(cv,cu):av?cv:cu);if(!av&&!au)ME[v]-=15.;}}CI CO=M(fanout,ai(Y SI));
S DD(Y BE,Y BE+CO,Y.ed,Dl{RT ME[x]>ME[y];});li.CO=CO;S copy_n(Y BE,CO,li.ids);if(CO)desired[u]=AV[u*PI+Y[0]];
if(fee&&Al)IN(v,Y){E&p=BD[v];
E&SC=bestIn[v];I k=p.CO;if(k==16){SK(ME[v]<=SC[k-1]);--k;}else++p.CO;WH(k&&ME[v]>SC[k-1]){p.ids[k]=p.ids[k-1];CK=SC[k-1];--k;}
p.ids[k]=u;CK=ME[v];}}};rankLinks(0);st Cell{DO[2];UN char pa[2];};Q<Cell>table;VI BF(n),index(n),ne(n);
E interleave=J(cr&ba,I WD){VI Bb[2];Q<LL>sums[2]={{0},{0}};I side=refRng()&1,BT=0;IN(u,ba.p){if(!BT){BT=1+ai(refRng()%WD);
side^=1;}--BT;BF[u]=side;index[u]=ai(Bb[side]SI)+1;Bb[side]PU;sums[side].PB(sums[side].BA()+AE);}IN(u,ba.p){ne[u]=0;
Bh if(BF[v]!=BF[u])ne[u]=W(ne[u],index[v]);}CI rows=ai(Bb[0]SI)+1;CI cols=ai(Bb[1]SI)+1;table.Br(rows*cols);Bk=W(1.0,QS+ba.g);
co repair=ba.CT>BU;E ED=Dp{RT repair?0.0:ga/sc-0.002*ri;};CD Db=-1e90;FZ(i,rows){FZ(j,cols){Cell&DE=table[i*cols+j];
DE.SC[0]=DE.SC[1]=Db;CI PO=i+j;SK(!PO);AZ sum=Bq+sums[0][i]+sums[1][j];FZ(k,2){I CO=k?j:i;SK(!CO);AB=Bb[k][CO-1];
SK(ne[u]>PO-CO||PO<AD||PO>AU);
CD PR=G(AN*(sum-AE))/BU;if(PO==1){DE.CK=-PR;DE.pa[k]=0;NX;}Af=i-(k==0),y=j-(k==1);AC Cell&src=table[x*cols+y];
FZ(LA,2){SK(src.SC[LA]==Db);
CI v=Bb[LA][(LA?y:x)-1];CD SC=src.SC[LA]+ED(v,u)-PR;if(SC>DE.CK){DE.CK=SC;DE.pa[k]=as<UN char>(LA);}}}}}
FZ(EN,2){SK(table.BA().SC[EN]==Db);
AY=rows-1,j=cols-1,k=EN;VI OD(n);DN(t,AH,0){I LA=table[i*cols+j].pa[k];OD[t]=k?Bb[1][--j]:Bb[0][--i];k=LA;}RR(ev);}};
co OG=m==0&&n>=128&&(Bu>8*n||ac==0)&&rb<BU*.94&&S all_of(AL(a),J Cv{RT x.LE==1&&x.RI==n;});
co swapMode=S DF(AL(a),J Cv{RT XR<n/2;})>n/6;co an=S DF(AL(a),[]Cv{RT x.LE==x.RI;})>n/50;
E SF=J(RC&c,AP,I r,G TE,I chosenLength=0){EX(l==n||l==r);if(l>r)sw(l,r);CI ca=M({r-l,n-r,10});I LN=1;
if(chosenLength)LN=chosenLength;
else if(DR){Bk=.002*(QS+c.g);
E strength=J(I at){AB=CP[at-1],v=CP[at];RT ga-sc*ri;};for(;LN<ca;++LN){BK(W(strength(l+LN),strength(r+LN))<.91*c.g/(AH));
BK(!dr);}}else if(!X(3))LN=1+X(ca);CI x=l+LN,y=r+LN;AZ b=GP[x].N-GA.N,d=GP[y].N-BN.N;AZ bp=GP[x].T-GA.T,dp=GP[y].T-BN.T;
AZ dc=d*bp-b*dp+(d-b)*(BN.T-GP[x].T)+(bp-dp)*(BN.N-GP[x].N);EX(c.BH>BU);E ED=Ct{RT AV[GP[i].Y+GP[j].TA];};
I more=ED(l,r)+ED(x,y),less=GA.LO+GP[y].LO+GP[x].LO;if(x==r)more+=ED(y,l);else{more+=ED(y,x)+ED(r,l);less+=BN.LO;}CD dg=mo*.001;
CD de=MO*.001;CD q=QS+c.g,pe=dc*IB+.002*de;CD LI=TP;EX(q<=0||dg<=-q||dg<q*(pe+LI));G delta=S log1p(dg/q)-pe;EX(delta<LI);
FZ(k,LN){AB=CP[l+k],v=CP[r+k];
EX(r+k+1>AU||l+k+1<Ay);
IN(w,NE[u])EX(PS[w]>=x&&PS[w]<y);
IN(w,At[v])EX(PS[w]>=l&&PS[w]<r);}S swap_ranges(c.pb+l,c.pb+x,c.pb+r);BZ(CP,l,y);c.CT+=dc;c.g+=dg;c.e+=de;c.f+=delta;RR(c);};
E completeArc=J(RC&c,AY,G TE){AB=c.pi;EX(li EM);CI j=PS[li[X(li SI)]];EX(j==AA);I LE=-1,split=0,RI=0;G be=-1e100;Bk=QS+c.g;
CD RP=.002*sc,costPrice=1000*sc*IB;E tryCut=J(AP,I m,I r){EX(l>=m||m>=r);EX(Dy);
CM=(BN.N-GP[m].N)*(GP[m].T-GA.T)-(GP[m].N-GA.N)*(BN.T-GP[m].T);EX(c.BH>BU);H&x=GA;H&y=GP[m];H&z=BN;
CI more=AV[x.Y+y.TA]+AV[y.Y+z.TA]+AV[z.Y+x.TA];CI less=x.LO+y.LO+z.LO;G Z=mo-RP*MO-costPrice*dc;if(Z>be)be=Z,LE=l,split=m,RI=r;
};if(i<j){if(a[CP[j]].LE<=i+2){TO(z,AF,M(n,j+3)){BK(a[CP[z-1]].LE>z-(j-i-1));tryCut(AA,j,z);}}
if(AU>=j){DN(z,i,W(0,i-2)){BK(a[CP[z]].RI<z+j-i);
tryCut(z,AA,j);}}}else{TO(k,1,M(i-j,3)){tryCut(j,j+k,AA);if(AA-k>j+3)tryCut(j,AA-k,AA);}}Ad=CP[j];if(LE>=0)RM(c,LE,split,RI,TE);
if(swapMode&&AM==i&&AI==j&&AA<n&&Ay<=i+2&&i+2<=CJ&&a[CP[AA]].LE<=AF&&AF<=a[CP[AA]].RI)SF(c,AA,j,TE);};
E proposeLink=J(RC&CA,AY,G TE,UN BI){H&Y=CQ[CA.pi];EX(Y EM);CI j=PS[Y[an?X(Y SI):I((BI&255)*Y SI>>8)]];EX(j==AA);
CI LN=an?(X(3)?1:2+X(6)):W(1,I(((BI>>8)&255)*18>>8)-10);co fo=an?DR:(BI&65536);if(j>i){if(fo)RM(CA,AA,j,M(n,j+LN),TE);
else RM(CA,W(0,AA-LN),AA,j,TE);}else{CI si=M(LN,i-j);RM(CA,j,fo?j+si:AA-si,AA,TE);}};
E chase=J(RC&c,AY,G TE,UN BI,I FO){BL BA=FO>=0&&(!(BI>>31))&&!BD[CP[AA]]EM;I CZ=CP[i+BA];H&Y=BA?BD[CZ]:CQ[CZ];EX(Y EM);
I AK=BI&255;if(BI&(1u<<17))AK=AK*AK>>8;I TA=Y[AK*Y SI>>8];if(BI&(1u<<18)){I w=Y[((BI>>19)&255)*Y SI>>8];E Av=J(I h){AX=PS[h]+BA;
if(j==AA)RT-10000000;
I added=BA?AV[h*PI+CZ]:AV[CZ*PI+h],LO=GP[j].LO;RT((added>>12)-(LO>>12))*16-RP*((added&4095)-(LO&4095));};if(Av(w)>Av(TA))TA=w;}
AB=BA?TA:CZ,v=BA?CZ:TA;if(BA)i=AM;Af=AA,y=AI;EX(x==y);H&LE=GP[x];H&RI=GP[y];AZ d=RI.N-LE.N,b=RI.T-LE.T;CD QU=QS+c.g;
CI xy=AV[LE.Y+RI.TA];E VA=J(I ED){RT(ED>>12)*16-RP*(ED&4095);};
E worth=J(I cut,I ED,I to){RT cut&&to<n?VA(ED)-sale[CP[cut-1]]-bid[to]:2000000;};CI benefit=worth(x,xy,RI.TA);
CI prior=FO<0?0:worth(FO,GP[FO].LO,GP[FO].TA);E Ak=J(AP,I MD,I r,I z)CE{if(FO<0||QU<=0){RM(c,l,MD,r,TE);RT;}H&EN=GP[z];
CM=(EN.N-RI.N)*b-(EN.T-RI.T)*d;EX(c.BH>BU);I yz=AV[RI.Y+EN.TA],zx=AV[EN.Y+LE.TA];I more=xy+yz+zx,less=LE.LO+RI.LO+EN.LO;
G dg=mo*.001;G de=MO*.001;G LI=TP;if(Bw)LI+=Bw*(Ao(LE.LO)+Ao(RI.LO)+Ao(EN.LO)-Ao(xy)-Ao(yz)-Ao(zx));
I v1=worth(y,yz,EN.TA),v2=worth(z,zx,LE.TA);I WE=M({benefit,v1,v2}),AJ=WE-prior;EX(dg<(dc*IB+.002*de+LI)*QU+AJ*forgive);
I old=CP[l];tryRotate(c,l,MD,r,{dc,dg,de},LI+AJ*forgive/QU);if(CP[l]!=old){AB=l==x?benefit:l==y?v1:v2;
Ad=MD==x?benefit:MD==y?v1:v2;HO=CP[(WE==u?l:WE==v?r:l+r-MD)-1];}};if(FO>=0){UN seed=BI*2654435761U;FZ(t,2){BL pull=(t&1);
SK(pull?x==n:y==0);
H&OT=pull?BD[CP[x]]:CQ[CP[y-1]];I si=OT SI;SK(!si);I z=PS[OT[(seed>>24)*si>>8]]+pull;seed=seed*1664525U+1013904223;
SK(z==x||z==y);
SK(x<y?z>x&&z<y:z<y||z>x);
AP=M({x,y,z}),r=W({x,y,z}),m=x+y+z-l-r;SK(M(m-l,r-m)>7||Dy);Ak(l,m,r,z);EX(AM!=i||AI!=y);}}I k=2+I(((BI>>8)&255)*3>>8);
if(x<y){if(Ay<=x+1){Ak(x,y,y+1,y+1);
EX(AI!=y);
if(y+k<=n)Ak(x,y,y+k,y+k);
EX(AI!=y);}if(AU>=y){Ak(i,x,y,i);Cu;if(x>=k)Ak(x-k,x,y,x-k);Cu;}}else{Ak(y,y+1,x,y+1);Cu;if(x-y>2)Ak(y,x-1,x,x-1);Cu;
if(y+k<x-1){Ak(y,y+k,x,y+k);
Cu;
if(x-k!=y+k)Ak(y,x-k,x,x-k);
Cu;}}if(swapMode&&x<n&&Ay<=x+1&&x+1<=CJ&&a[CP[x]].LE<=y+1&&y+1<=a[CP[x]].RI)SF(c,x,y,TE);};CI NF=S DF(AL(a),[]Cv{RT XR<=8;});
J(){EX(n<100||(!an&&NF*12<n));H BB=CL+BG(260);using V=VI;using D=VD;Q<V>to(n),BA(n),slots(n);V fi BM;EX(TK<0);
E support=Dp{RT I(TK==0?ga:(TK==1?0:ga)+100*(1-ri))>=traceCut;};I CO=0,holes=0;fz{if(AD==AU)fi[AD-1]=u;
Bg if(u!=v&&support(u,v)&&DK<CJ&&Ay<=AU+1){to[u].PB(v);
BA[v]PU;EX(++CO>16*n);}}fz holes+=to[u]EM+BA[u]EM;EX(holes*20>n);I solved=0;FR(j,1,n){AB=RB.p[j-1],v=RB.PJ;solved+=support(u,v);
}EX(Bo&&solved*100>=99*(AH));I rad=0;for(E&x:RW)if(XR<AH)rad=W(rad,(XR+1)/2);rad+=1+rad/30;
D prob(n*n),un(n,1),f(n*n),b(n*n),pr(n*n),prior(n*n,1);fz un[u]=S pow(G(AU-AD+1),-0.6);
Cm fz if(AD<=AF&&AF<=AU&&(fi[j]<0||u==fi[j])){slots[j]PU;
E&x=RW[u];if(XR<AH&&(x.RI-rad>AF||x.LE+rad<AF))Dj=.001;if(XR>=2&&((x.LE>1&&AF==x.LE)||(x.RI<n&&AF==x.RI)))Dj*=.02;
prob[j*n+u]=un[u]*Dj;}FZ(iter,64&&CL<BB){G WE=.0001/(1+iter);FZ(RE,2){H&graph=RE?to:BA;D&z=RE?b:f;
FZ(k,n){AX=RE?AH-k:k,t=j*n,h=t+(RE?n:-n);
G sum=0;Cs{G x=WE;if(k)IN(v,graph[u])x+=z[h+v];sum+=z[t+u]=x*prob[t+u];}Cs z[t+u]/=sum;}}V due AS,deg=CW,PA;
for(E&u:a)++due[u.RI];
D mass(n);Cm{I t=j*n;G sum=0;Cs sum+=f[t+u]=f[t+u]*b[t+u]/prob[t+u];Cs mass[u]+=f[t+u]/=sum;DS(AL(mass),pr BE+t);SK(DL!=j);
I LI=n,x=-1,s=0;TO(k,AF,n)if((s+=due[k])==k-j){LI=k;break;}G HI=-1;Cs if(!deg[u]&&AU<=LI){DO=f[t+u];if(j&&iter%3){Ad=PA.BA();
SC*=support(v,u)?20:1;}if(SC>HI)HI=SC,x=u;}SK(x<0);PA.PB(x);--due[a[x].RI];deg[x]=-1;IN(v,NE[x])--deg[v];}if(DL==n)RR(EV(PA));
fz un[u]=S clamp(un[u]/DQ(mass[u]+1e-8),1e-5,1e5);
Cm Cs{G Dc=1;
Bh Dc*=pr[(j-1)*n+v]/mass[v];
Aq Dc*=1-pr[j*n+v]/mass[v];
prob[j*n+u]=Dj*un[u]*DQ(W(1e-10,Dc))*S pow(1./W(.001,1-f[j*n+u]/mass[u]),0.65);}}}();co useBand=an||(m>=n&&Bu>8*n);co us=TR;
co Ca=an||pinned||NF*12>=n;CI seamSlice=an?800:SM?760:2680;H Cp=Cx(OG?4460:4480);E BV=Cp-BG(an?440:useBand?440:0);
co light=n>=128&&(Bu>8*n||!ac)&&!an&&m*2<=n&&rb<BU*.98&&S DF(AL(a),J Cv{RT XR<.65*n;})<=n/3;I zeros=0;
if(SM)AR Cm zeros+=GN[i][j]<=0;
co di=zeros*100>45*n*n;
H SS=Cx(OG?210:light?1080:SM?(an?2410:n>=350&&(di||I(Bp SI)<=6*n)?(di?1320:1180):di?(n<350?1550:1320):475):an?2370:us?(n>=280&&NF*12>=n?520:920):2870);
co Bc=di&&n<350&&!an&&Bo;if(SM){CI pairs=ai(Bp SI);if(Bc||(n>=350&&(di||(!an&&pairs<=6*n)))){CD ra=.002*(QS+75*n);
Q<FL>send(n),Bd(n);CR.Br(PI*PI);if(di){Bl CR UP=ga-ra*ri+.17*ra;Q<FL>give(n),ta(n);FZ(k,15){CG(AL(give),0.);CG(AL(ta),0.);
for(E[u,v]:Bp){FL ED=CR UP;
give[u]=W(give[u],ED-Bd[v]);ta[v]=W(ta[v],ED-DW);}AR{send[i]=.5f*(send[i]+give[i]);Bd[i]=.5f*(Bd[i]+ta[i]);}}Bl{E&x=CR UP;
x=IS?0.:(.002/ra)*(.25*(DW+Bd[v])-x);}}else{CG(AL(send),-1e9);CG(AL(Bd),-1e9);Bl if(u!=v&&!IS&&DK<Dk){FL y=ga-ra*ri;DW=W(DW,y);
Bd[v]=W(Bd[v],y);}Bl if(!IS)CR UP=W(0.,(.5*(DW+Bd[v])-ga)*.002/ra+.002*ri);}}FZ(i,pairs){H[u,v]=Bp[i];G VA=ga-riskScale*ri;
if(VA>70)Dn;
if(VA>80)Dn;
if(VA>85)Dn;}Q<RC>colony;if(Bc){colony.PB(RB);FR(i,1,3){E&c=RS[(i*RS SI)/3];colony.PB(c.Ax?c:RB);}}UN AO=16704889;
E AK=J(I LI){AO^=AO<<13;AO^=AO>>17;AO^=AO<<5;RT I((Am(AO)*LI)>>32);};EC{CI team=Bc?run%3:0,lap=Bc?run/3:run;
if(Bc)RB=colony[team];
RC cur=RB;BZ(cur.p,0,n);E Cb=J(I b){RT b&&b<n&&isStrong(cur.p[b-1],cur.p[b]);};E head=J(I b){WH(Cb(b))--b;RT b;};
E Ab=J(I b){WH(Cb(b))++b;RT b;};E switchEnd=J(AY,AX,BL backward,G TE){EX(i==j);if(backward)--i,--j;EX(i<0||i==n||j<0||j==n);
H&a1=a[cur.pi];H&a2=a[cur.PJ];EX(a1.LE>AF||a1.RI<AF||a2.LE>AA||a2.RI<AA);I LN=1;
if(AK(5)){CI ca=M(Bi(i-j),backward?M(i,j)+1:n-W(i,j));
if(backward){WH(LN<ca&&(Cb(AA-LN)||Cb(AF-LN)))++LN;
i-=LN-1;j-=LN-1;}else{WH(LN<ca&&(Cb(i+LN)||Cb(j+LN)))++LN;}}SF(cur,i,j,1.3*TE,LN);};
CD upper=lap?(lap%3==1?.12:lap%3==2?.19:.24):.36;FZ(phase,100&&CL<SS){CD TE=upper*S pow((lap?.021:.006)/upper,phase/99.)/n;
CD Ba=CR EM||(Bc&&!team)?0.:(team==2?.47:.8)*(phase<58?1.:(99-phase)/41.);
FZ(it,(Bc?30:run?58:24)*n){if(AK(4)){H[u,v]=Bp[AK(Bp SI)];
CI x=AM+1,y=AI;SK(x==y);if(pinned&&cur.Ax&&AK(3)){switchEnd(x,y,AK(2),TE);NX;}
if(x<y){if(AK(2)){I z=AK(4)?Ab(y+1):M(n,y+1+AK(5));
RM(cur,x,y,z,TE,Ba);}else{I z=AK(4)?head(x-1):W(0,x-1-AK(5));RM(cur,z,x,y,TE,Ba);}}else{I z=AK(2)?Ab(y+1):head(x-1);
if(z<=y||z>=x||!AK(4))z=y+1+AK(x-y-1);
RM(cur,y,z,x,TE,Ba);}}else{AY=AK(n);AX=AK(3)?S clamp(i+AK(51)-25,0,AH):AK(n);if(i>j)sw(i,j);SK(i==j);
if(pinned&&cur.Ax&&AK(5)){switchEnd(i,j,AK(2),TE);
NX;}AP=head(i),r=Ab(AF);I MD=AK(2)?Ab(AA):head(j);if(l<MD&&MD<r)RM(cur,l,MD,r,TE,Ba);}}}if(Bc)colony[team]=RB;}
for(E&c:colony)RR(c);}E selectCut=J(Am BI){AY=I((BI&65535)*n>>16);I k=I(((BI>>16)&65535)*n>>16);
RT((BI>>56)>=85)&(GP[k+1].Bv>GP[AA].Bv)?k:i;};Am Bx=0x61af29d813c710d5ULL;E word=J(){Bx^=Bx>>12;Bx^=Bx<<25;Bx^=Bx>>27;
RT Bx*0x2545F4914F6CDD1DULL;};co evolve=useBand&&!an&&n>=100;Q<RC>AW;VI mateNext(n);E markEdges=J(cr&c){DP mateNext[CP Aj]=c.pi;
mateNext[CP.BA()]=-1;};E distinct=J(cr&c){I ne=W(3,n/12);DP if(mateNext[CP Aj]!=c.pi&&!--ne)RT TR;RT FA;};
E offer=J(cr&c){EX(c.CT>BU);markEdges(c);E it=AW BE;WH(it!=AW.ed&&it->f>=c.f){EX(!distinct(*it));++it;}it=AW.insert(it,c);
AW.erase(S remove_if(it+1,AW.ed,J(H&x){RT!distinct(x);}),AW.ed);if(AW SI>8)AW.Bs();};
E partner=J(cr&champion)->I{markEdges(champion);I id[8],CO=0;FZ(i,I(AW SI))if(distinct(AW[i]))id[CO++]=i;
RT CO?id[M(X(CO),X(CO))]:-1;};I HI=0;fz if(li SI){Ad=AV[u*PI+li[0]];HI+=(VP)>=64*16000;}
co bargain=HI*2>n&&n>=200&&!an&&m&&rb<.99*BU;H guidedStart=Cx(160);
EC{co GU=Al&&Bo?run>0||(n>=280&&rb<.99*BU&&(m>=3*n||HI*2<=n)):CL>=guidedStart;
if(GU){FZ(z,3&&CL<SS)interleave(RB,2+z*3);}RC CA=(!Al||rb>BU)&&run%(GU?9:4)==3?RS[X(RS SI)]:RB;BZ(CA.p,0,n);
if(!an&&GU&&BJ&&m&&(Al||run%3==1)){lr=.002*(qs);
RP=I(lr*16+.5);rankLinks((CA.CT>=.99*BU?3.:1.)*(qs)*IB);if(Al)fz{E un=Ct{Ad=AV[i*PI+j];RT W(0,VP);};
I top=M(2,li SI-1),k=M(2,BD[u]SI-1);sale[u]=top<0?0:un(u,li[top])/2;Cz=k<0?0:un(BD[u][k],u)/2;}BZ(CA.p,0,n);}
co volley=m&&(m>=2*n||n>=250);CI batch=(an?62:volley?150:96)*n+420;
CD initialTemp=GU&&((Al&&Bo)||run%9!=3)?(Al&&run>=2?.06:run%3?.105:.164):(run%2?0.16:0.28);edgeFloor=53*16000;
FZ(phase,100&&CL<SS){if(bargain&&BJ){Bw=(.01*51/16000.)/W(1.,qs)*S clamp((85-phase)/G(85-20),0.,1.);}else Bw=0.;
CD TE=(bargain?.01*119:1.)*initialTemp*S pow(GU?(Al?.115:.145):.032,phase/99.)/n*(GU&&Al?.84:1.);
WP=(Al&&GU&&m>=2*n)?(.75)*TE:0.;FZ(it,batch){if((an||NF*12>=n)&&BJ&&X(4)){AY=X(n),j;if(GU&&DR&&!CQ[CA.pi]EM){H&Y=CQ[CA.pi];
j=PS[Y[X(Y SI)]];if(DR)++i;else SK(--j<0);SK(i==n);}else{j=X(4)?i+X(61)-30:X(n);SK(j<0||j>=n);}H&u=a[CA.pi];H&v=a[CA.PJ];
if(u.LE<=AF&&u.RI>=AF&&v.LE<=AA&&v.RI>=AA)SF(CA,i,j,TE);
NX;}if(an){if(GU&&DR){AY=X(n);if(X(3)){E Bv=J(AX){AB=CA.PJ;if(AF==n||li EM)RT 0.;H&x=arcs[u*n+li[0]];H&y=arcs[u*n+CA.p[AF]];
RT x.GN-y.GN-.002*(qs)*(x.RK-y.RK);};I k=X(n);if(Bv(k)>Bv(i))i=k;}if(BJ&&!X(3))completeArc(CA,i,TE);else proposeLink(CA,i,TE,0);
}else{I LN=1;if(!X(3))LN+=X(8);I gap=1+X(M(n-LN,!X(3)?n:24));AP=X(n-LN-gap+1);RM(CA,l,l+(DR?LN:gap),l+LN+gap,TE);}NX;}
if(GU&&(it&8)){E BI=word();
I cut=selectCut(BI);if(volley){I FO=-1;if(Al&&BJ){if(HO>=0&&(BI&31)&&PS[HO]+1<n)cut=PS[HO];else HO=-1;if(cut+1<n)FO=cut+1;}
chase(CA,cut,TE,UN(BI>>32),FO);it+=2;}else if(BJ&&it%3==0)completeArc(CA,cut,TE);else proposeLink(CA,cut,TE,UN(BI>>32));NX;}
H BI=word();CI ll=W(1,I((BI&255)*24>>8)-15);CI CO=M(8,batch-it);CI SP=n-ll-CO+1;CI BX=(BI&0xff00)<0x5500?SP:M(SP,25-CO);
CI gap=1+I(((BI>>16)&65535)*BX>>16);CI l=I(((BI>>32)&65535)*(SP-gap+1)>>16);I r=l+ll+gap;
if(BI>>63){FZ(k,CO)RM(CA,l,l+ll,r+k,TE);}else{r+=CO-1;FZ(k,CO)RM(CA,l+k,r-ll,r,TE);}it+=CO-1;}}if(evolve){offer(CA);offer(RB);}}
Bw=0.;H finish=SS+BG(200);CI ST=n+1;Q<LL>N(ST),T(ST);VI cross(ST*ST),LS(n),Dd(n);VD join(ST*ST);E polish=J(){H&p=RB.p;
AR PS[pi]=i;
Bk=W(1e-12,QS+RB.g);CD un=sc/BU;AR{CI u=pi;N[AA]=N[i]+AE;T[AA]=T[i]+AN;LS[i]=AA-AD;Dd[i]=AU-i-1;
Cm join[(AA)*ST+j]=GN[u][PJ]-0.002*sc*RK[u][PJ];}CG(AL(cross),n);for(H&[u,v]:edges){Af=AM,y=AI;
TO(cut,x+1,y){I&FI=cross[cut*ST+x];
FI=M(FI,y);}}FR(cut,1,n){I*Y=cross.DA+cut*ST;DN(x,cut-2,0)Y[x]=M(Y[x],Y[x+1]);}st Choice{AP,MD,r,EN;};Q<Choice>choice(ST+1);
VD dp(ST+1);for(AP=0;l+1<n;++l){RF((l&7)==0&&CL>=finish);dp[l+1]=W(dp[l+1],dp[l]);I bRight=n;CD*rowL=join.DA+l*ST;
FR(MD,l+1,n){CI LI=cross[MD*ST+l];
bRight=M(bRight,Dd[MD-1]);BK(!bRight);AZ bOut=N[MD]-N[l],bPin=T[MD]-T[l];CD*rowM=join.DA+MD*ST;
CD partial=dp[l]-rowL[l]-rowM[MD];I cLeft=n,cRight=n;TO(r,MD+1,M(LI,MD+bRight)){cLeft=M(cLeft,LS[r-1]);cRight=M(cRight,Dd[r-1]);
AZ cOut=N[r]-N[MD],cPin=T[r]-T[MD];AZ bc=cOut*bPin-bOut*cPin;CD*rowR=join.DA+r*ST;CD ba=partial-rowR[r]+rowR[l]-un*bc;
if(cLeft>=MD-l&&rb+bc<=BU){CD VA=ba+rowL[MD]+rowM[r];
if(VA>dp[r+1]+1e-9){dp[r+1]=VA;
choice[r+1]={l,MD,r,r};}}if(MD-l>6){BK(cLeft<MD-l);NX;}CI maxEnd=M({LI,cross[r*ST+MD],MD+bRight,r+6,r+MD-l+cRight});
TO(t,r+1,maxEnd){BK(LS[t-1]<r-l);
SK(MD-l-(t-r)>cLeft);
AZ ex=(N[t]-N[r])*(bPin+cPin)-(T[t]-T[r])*(bOut+cOut);SK(rb+bc+ex>BU);CD*rowT=join.DA+t*ST;
CD VA=ba+rowL[r]+rowM[t]+rowT[MD]-rowT[t]-un*ex;if(VA>dp[t+1]+1e-9){dp[t+1]=VA;choice[t+1]={l,MD,r,t};}}}}}
TO(i,n,n+1)dp[i]=W(dp[i],dp Aj);
RF(dp[n+1]<=1e-9);
VI tr=p;for(I at=n+1;at>0;){if(dp[at]<=dp[at-1]){--at;NX;}H[l,MD,r,t]=choice[at];E DE=tr BE+l;DE=DS(pb+r,pb+t,DE);
DE=DS(pb+MD,pb+r,DE);DS(pb+l,pb+MD,DE);at=l;}E improved=EV(tr);RF(improved.CT>BU||improved.f<=As+1e-12);RR(improved);RT TR;};
WH(Bo&&CL<finish&&polish()){}
co flow=n>=64&&m<=n&&(Bu>8*n||!ac)&&!an&&rb<BU*.98&&S DF(AL(a),J Cv{RT XR<n*.65;})<=n/3;VD JP;if(OG||flow){VI SO(n),RA(n);
AR SO[i]=i;
S sort(AL(SO),Dp{RT AE*Bn<Bm*AN;});Q<LL>sumOut AS,sumPin AS;AR{AB=SO[i];RA[u]=i;sumOut[AA]=sumOut[i]+AE;sumPin[AA]=sumPin[i]+AN;
}E lift=J(AB,I k){RT AN*(sumOut[k]-sumOut[RA[u]])-AE*(sumPin[k]-sumPin[RA[u]]);};JP.Br(n*n);Bl{AZ le=AE+Bm,PR=AN+Bn;
I k=S lower_bound(AL(SO),le,J(I w,LL BC){RT a[w].N*PR<BC*a[w].T;})-SO BE;H ex=W(0LL,AE*Bn-Bm*AN);
JP Ar=(lift(u,k)+lift(v,k)+ex)*IB;}}if(flow&&!OG){H&p=RB.p;BZ(p,0,n);VI lo(n),hi(n);Q<LL>floor(n),shift(n*AS);fz{lo[u]=AD-1;
CN=AU;Bh lo[u]=W(lo[u],AI+1);Aq CN=M(CN,AI);floor[u]=EB;TO(t,lo[u],CN){LL c=AN*GP[t].N-AE*GP[t].T;shift[u*AS+t]=c;
floor[u]=M(floor[u],c);}}AR FZ(j,i){LL c=EB;I FI=W(lo[i],lo[j]),LA=M(hi[i],hi[j]);TO(t,FI,LA)c=M(c,shift[i*AS+t]+shift[j*AS+t]);
G v=FI>LA?100./S MB:(c-floor[i]-floor[j])*IB;JP[i*n+j]=JP[j*n+i]=v;}}VD Cq AS,Y AS,col AS;E auction=J(){CI k=n+1;Bk=S MB;
VD PR(k),Av(k*k);AR Cm Av[i*k+j]=GN[i][j]-sc*(.002*RK[i][j]+4*JP[i*n+j]);Cy Av[i*k+i]=-1e30;VI DE(k),owner(k),BF(k),PA;I bids=0;
for(G eps:{2.,.5,.125}){CG(AL(owner),-1);
Cy{Af=i;
WH(x>=0){EX(++bids>100000);
I t=-1;G hi=-1e60,lo=-1e60;FZ(j,k){G va=Av[x*k+j]-PR[j];if(va>hi)lo=hi,hi=va,t=j;else if(va>lo)lo=va;}PR[t]+=hi-lo+eps;Cq[x]=hi;
DE[x]=t;sw(x,owner[t]);}}}col=PR;Cy Y[i]=Av[i*k+DE[i]]-PR[DE[i]];EX(!OG);for(;;){CG(AL(BF),-1);I CO=0;
Cy if(BF[i]<0){for(AX=i;BF[j]<0;j=DE[j])BF[j]=CO;
++CO;}BK(CO==1);Af=0,y=0;G be=-1e90;Cy FZ(j,i)if(BF[i]!=BF[j]){G va=Av[i*k+DE[j]]+Av[j*k+DE[i]]-Av[i*k+DE[i]]-Av[j*k+DE[j]];
if(va>be)be=va,x=i,y=j;}sw(DE[x],DE[y]);}for(AY=DE[n];i!=n;i=DE[i])PA.PB(i);RR(EV(PA));};if(OG||flow)auction();
co canChain=flow&&n>=128&&m*8<=n;if(flow){H pairEnd=M(BV-BG(us?seamSlice:0),Cx(canChain?890:OG?3400:light?3330:3830));
Co I K=9,F=11;st Ring{Ad[K],LN;G w,Z;};Q<Ring>loops[K+1];CI k=n+1;VI DE(k),af(k),PA(n),id(k),deg(k);Cg US(k);Q<Cw<I,F>>lists(k);
VD w(k*k),Z(k*k),dual(k);I SO[2*K],OD[2*K];RC walk=RB,CA;for(I SW=0;CL<pairEnd;++SW){if(SW%20==0)walk=RB;H&p=walk.p;
Bk=W(1.,QS+walk.g);CD un=sc*IB;CD pe=dr?X(8)*(OG?1.2:.26):0.;CD factor=X(4)?.25+.18*dr:0.;CI SP=M(n,16+X(1<<(5+X(4))));
CI L=X(9)?X(n-SP+1):DR?0:n-SP,R=L+SP;BZ(p,0,n);E arc=Dl{RT!x||y==n?0.:GN[PX][p[y]]-.002*sc*RK[PX][p[y]];};
E tax=Dl{RT!x||y==n?0.:pe*sc*JP[PX*n+p[y]];};TO(x,L,R){AB=x?PX:n,v=x<n?p[x]:n;G PR=(Y[u]-col[v])*factor;
dual[x]=.5*(arc(x,x)-tax(x,x)-PR);}CD DI[]={.0,.02,.06,.15,.32};CD slope=DI[dr];TO(x,L,R){G d0=arc(x,x),t0=tax(x,x);I zc=0;
TO(y,L,R){G z=arc(x,y)-d0;
w[x*k+y]=z;G RA=z+t0-tax(x,y)+dual[x]-dual[y]-slope*Bi(x-y);if(x==y||x==y+1||(x&&y<n&&BQ[PX*n+p[y]]))RA=-1e60;Z[x*k+y]=RA;
if(RA>-55.)id[zc++]=y;}deg[x]=M(F,zc);S DD(id BE,id BE+deg[x],id BE+zc,J(I a,I b){RT Z[x*k+a]>Z[x*k+b];});
S copy_n(id BE,deg[x],lists[x]BE);}CD warm=SW%20<6?2.+X(4)*2.:0.;G be=-warm;I updated=0;E joinRings=J(DT&a1,DT&b1){I LN=0;
G sum=a1.w+b1.w;EX(sum<be-40.);for(DT*c:{&a1,&b1})FZ(i,c->LN){Af=c->v[i],j=LN++;WH(j&&SO[j-1]>x)SO[j]=SO[j-1],--j;
EX(j&&SO[j-1]==x);
SO[j]=x;DE[x]=c->v[AA==c->LN?0:AA];}FR(i,1,LN)af[SO Aj]=SO[i];Af=SO[0],PO=x;LL BS=GP[x].N,dc=0;FZ(i,LN-1){AP=DE[x];
EX(l==SO[LN-1]);
OD[i]=l;x=af[l];EX(!OG&&(a[p[l]].LE>PO+1||a[p[l]].RI<=PO));dc+=(BS-GA.N)*(GP[x].T-GA.T);BS+=GP[x].N-GA.N;PO+=x-l;}
EX(walk.BH>BU||sum-un*dc<=be+1e-7);
PA=p;E N=PA BE+SO[0];FZ(i,LN-1)N=DS(pb+OD[i],pb+af[OD[i]],N);if(!OG){FR(i,SO[0],SO[LN-1])EX(a[PA[i]].LE>AA||a[PA[i]].RI<=i);}
E cur=EV(PA);G real=(cur.f-walk.f)*sc;EX(real<=be+1e-7||cur.CT>BU);Cf EX(AM>=AI);be=real;updated=b1.LN?2:1;CA=CF(cur);};
CI AT=5+dr;CD slack=7.+X(9)*3.;I visits=0;Ring t{};for(E&GR:loops)GR cl;
E extend=J(E&&SE,I LN,DO,G RA)->void{Af=t.v[LN-1],y=t.v[0];if(LN>=2){t.Z=RA+Z[x*k+y];t.w=SC+w[x*k+y];t.LN=LN;
if(t.Z>-slack&&t.w>-37.){loops[LN].PB(t);
if(LN&1)joinRings(t,Ring{});}}EX(LN>=AT||LN>=K||++visits>32000);I ca=M(deg[x],LN<3?F:LN<5?5:3);FZ(j,ca){I z=lists[x][j];
SK(z<=y||US[z]);
G add=RA+Z[x*k+z];BK(add<-slack);t.v[LN]=z;US[z]=1;SE(SE,LN+1,SC+w[x*k+z],add);US[z]=0;}};FR(x,L,R){t.v[0]=x;
extend(extend,1,0.,0.);BK(visits>32000||be>5.);}I CO=15+X(28);
for(E&GR:loops)if(I(GR SI)>CO){S NT(GR BE,GR BE+CO,GR.ed,[](DT&u,DT&v){RT u.Z>v.Z;});
GR.Br(CO);}TO(i,2,AT)for(AX=i;j<=AT;j+=2)for(H&x:loops[i])for(H&y:loops[j]){SK(i==j&&x.v[0]>=y.v[0]);SK(x.Z+y.Z<be-slack);
joinRings(x,y);}if(updated&&CA.f>As-35./sc){walk=CF(CA);RR(walk);}}}
if(canChain){co road=S all_of(AL(RW),J(E&v){RT v.LE==1&&v.RI==n;});
H BB=M(BV-BG(us?(OG?1530:road?530:seamSlice):0),Cx(4460));Co I F=18;CI k=n+1;Bk=S MB,un=sc*IB;Q<FL>ME(k*k),weight(k);
Q<Cw<I,F>>be(4*k);VI keys(k),PO(k);FZ(u,k)FZ(v,k){G g=u==n||v==n?0.:Di;ME[u*k+v]=g-Y[u]-col[v];}
FZ(t,4){FZ(x,k){FZ(y,k){AB=(t&1)?y:x,v=(t&1)?x:y;
G fee=(t<2||u==n||v==n)?0.:4.*sc*JP Ar;weight[y]=u==v?-1e9:ME[u*k+v]-fee;keys[y]=y;}
S DD(keys BE,keys BE+F,keys.ed,Ct{RT weight[i]>weight[j];});S copy_n(keys BE,F,be[t*k+x]BE);}}st Path{VI p;DO;BW;I gap,By;};
st Step{I id,l,m,r,gap;BW;DO,Z;BL operator<(AC Step&s)AC{RT Z>s.Z;}};Q<Path>fr(221);Q<Step>NE,bank;using Aa=UN LL;
Q<Aa>srcBit(k),dstBit(k),AG(k),HI(k);FZ(i,m){E[u,v]=edges[i];srcBit[u]|=1ULL<<i;dstBit[v]|=1ULL<<i;}VD ma(k*k);VI seen(k*k,-1);
RC Bz=RB;I stale=0;I DH=0,hops=0;Q<S pair<I,FL>>Cc;Cg masked(k*k);for(I TU=0;CL<BB;++TU){BL RE=TU&1;
I ca=3+X(11),AT=8+X(14),fan=5+X(8);G delay=.86+.03*X(6);G rent=X(4)?1.:.45+X(12)*.14;E&p=Bz.p;E EN=J(H&p,AY){RT i==n?n:pi;};
E src=J(H&p,AY){RT i?p Aj:n;};E ED=Dl{RT RE?ME[y*k+x]:ME[x*k+y];};BL kick=road&&stale>=19;if(!road)Bz=RB;
else if(kick){if(Bz.f<As-100./sc||++hops==9)Bz=RB,hops=0;
I ta=1+X(4);FZ(i,ta){I id=0;G AG=1e30;FZ(j,4){I c=X(k),x=src(p,c),y=EN(p,c);DO=ME[x*k+y]-(x==n||y==n?0.:2.*sc*JP[x*n+y]);
if(SC<AG)AG=SC,id=x*k+y;}SK(masked[id]);Cc.PB({id,ME[id]});masked[id]=1;ME[id]-=52;}DH=8+X(8);stale=0;}G AQ=As;
I visits=M(220,ca*AT);ca=4;bank cl;G diversify=.09*X(6);Ac.p=p;Ac.SC=0.;Ac.CT=Bz.CT;Ac.By=0;LL frontRoot=Bz.CT;
if(RE)S re(Ac.pb,Ac.p.ed);
H&q=Ac.p;I ro=X(k);if(!Cc EM){AB=Cc[X(Cc SI)].FI;ro=S find(AL(q),RE?u/k:u%k)-q BE;}else FZ(i,4){I z=X(k);
if(ED(src(q,z),EN(q,z))<EF)ro=z;}Ac.gap=ro;G PE=0.;I origin=src(q,ro)*k+EN(q,ro);ma[origin]=-delay*EF;seen[origin]=TU;
BL pivot=dr;E better=[](H&a,H&b){RT a.Z<b.Z;};FZ(id,visits){NE cl;I OF=k*(RE+2*DR);{H&s=fr[id];H&a1=s.p;
Af=s.gap,Ae=src(a1,x),to=EN(a1,x);st Spot{AB,v;LL o,p;FL LO;};Spot CB[501];Bj=0,T=0;AR{Ad=a1[i],u=src(a1,i);PO[v]=i;
CB[i]={u,v,N,T,ED(u,v)};N+=RE?Bn:Bm;T+=RE?Bm:Bn;if(road&&!OG){AG[AA]=AG[i]^srcBit[v];HI[AA]=HI[i]^dstBit[v];}}PO[n]=n;
CB[n]={a1[AH],n,N,T,ED(a1[AH],n)};H&A=CB[x];I bw=OF+(RE?-k:k);I LE[F],RI[F];E AQ=J(AB){RT u==n?0:PO[u]+1;};
FZ(j,fan){LE[j]=PO[be[OF+Ae][j]];
RI[j]=AQ(be[bw+to][j]);}E BR=J(I y,I z)CE{AP,m,r;if(x<y&&y<z)l=x,m=y,r=z;else if(y<z&&z<x)l=y,m=z,r=x;
else if(z<x&&x<y)l=z,m=x,r=y;
else RT;
H&B=CB[y];H&C=CB[z];CM=(C.o-A.o)*(B.p-A.p)-(B.o-A.o)*(C.p-A.p);G t0=ED(Ae,B.v),t1=ED(B.u,C.v),t2=ED(C.u,to);
G WE=pivot?M({t0,t1,t2}):t2;DO=s.SC+t0+t1+t2-A.LO-B.LO-C.LO-un*dc;G Z=SC-delay*WE-un*(rent-1.)*(s.BH-frontRoot);
EX(EA&&SC<=PE+1e-6);
EX(road&&!OG&&(RE?((HI[m]^HI[l])&(AG[r]^AG[m])):((AG[m]^AG[l])&(HI[r]^HI[m]))));
AX=WE==t2?z:WE==t1?y:x,open=WE==t2?C.u*k+to:WE==t1?B.u*k+C.v:Ae*k+B.v;I SL=j==m?r:j==l?l:l+r-m;BW=s.BH;
if(Ax&&SC>PE+1.e-6){E OD=a1;
Dx;if(RE)S re(AL(OD));E tr=ev;BL ok=tr.Ax;if(!OG){FZ(u,n&&ok)ok=AD<=AM+1&&AU>AM;Cf if(AM>=AI){ok=FA;break;}}
if(ok)PE=SC,RR(tr),Bz=CF(tr);}EX((seen[open]==TU&&Z<=ma[open]+1.e-6)||(EA));seen[open]=TU;ma[open]=Z;
if(I(NE SI)==ca){S Cr(AL(NE));
NE.Bs();}NE.PB({id,l,m,r,SL,CT,SC,Z});S pu(AL(NE));};FZ(b,fan){I y=LE[b],z=RI[b];if(y!=x){AB=CB[y].u;
FZ(c,fan)BR(y,PO[be[OF+u][c]]);
FZ(c,fan)BR(y,RI[c]);
TO(t,1,2){if(x>=t)BR(y,x-t);
if(y+t<=n)BR(y,y+t);}}if(z!=x&&pivot){Ad=CB[z].v;FZ(c,fan)BR(AQ(be[bw+v][c]),z);TO(t,1,2){if(z>=t)BR(z-t,z);if(x+t<=n)BR(x+t,z);
}}}}BK(PE>4.||Ck);I By=fr[id].By+1;if(By<2*AT)for(E move:NE){move.Z-=diversify*By;bank.PB(move);S pu(AL(bank),better);}
BK(bank EM);
S Cr(AL(bank),better);E c=bank.BA();bank.Bs();E&x=fr[id+1];x.p=fr[c.id].p;x.By=fr[c.id].By+1;x.SC=c.SC;x.CT=c.CT;x.gap=c.gap;
S CV(x.pb+c.l,x.pb+c.m,x.pb+c.r);}if(AQ<As-1.e-12)stale=hops=0;else if(!DH)++stale;
if(DH&&--DH==0){for(E[id,v]:Cc)ME[id]=v,masked[id]=0;
Cc cl;}}}BL ES=FA;if(us&&useBand&&!an&&n>200){I rich=0;FZ(i,16*n)rich+=arcs[i].GN>45;ES=rich>=4*n;}
if(ES||(!an&&rb<.99*BU))BV=Cp;
if(us&&Bo&&CL<BV){CI PI=n+1;
G sc=S MB;Q<FL>va(PI*PI,(RB.g-.002*sc*RB.e)/(AH));Bl va UP=Di;Q<FL>sell(PI,-1.e6),buy(PI,-1.e6);
Dv if(u!=v){SK(u<n&&v<n&&(AD>=CJ||AU+1<Ay||BQ Ar));
sell[u]=W(sell[u],va UP);buy[v]=W(buy[v],va UP);}Dv va UP-=.46f*(sell[u]+buy[v]);E tip=J(H&p,AX){RT j==n?n:PJ;};
E src=J(H&p,AX){RT j?p[j-1]:n;};E ED=J(H&p,AX){RT va[src(p,j)*PI+tip(p,j)];};st Bt{Q<UN SH>p;Cw<SH,502>PL;BW;DO;I SL,scar,AJ=0;
};st Branch{G Z,SC;BW;I Ae,l,m,r,SL,ex=0,AJ=0;BL operator<(AC Branch&x)AC{RT Z>x.Z;}};st Cut{Bj,T;AB,v;SH fo,BA;FL LO;};
E exchange=[](E&p,AP,I r,I d,I k){E a=pb+l,b=pb+r;if(d==k)S swap_ranges(a,a+d,b);else{S CV(a,b,b+k);S CV(a+k,a+k+d,b+k);}};
st Near{UN SH v[4];I ex;};Q<Q<I>>outArc(n),inArc(n);Cf if(AU+I(Ca)>Ay&&!BQ Ar){outArc[u].PB(v);inArc[v]PU;}
Q<Near>succ(n),pred(n);AR{E pack=J(Near&b,AC VI&a,I none){b.ex=I(a SI)-4;FZ(k,4)b.v[k]=k<I(a SI)?a[k]:none;};
pack(succ[i],outArc[i],n);pack(pred[i],inArc[i],n+1);}st Bill{Bj,T;I LE,RI;};Q<Bill>bi(n);fz bi[u]={AE,AN,AD,AU};
Q<Cut>cells(n+7);E*w=cells.DA+3;Cg Cn(2*PI*PI,255);VD height(2*PI*PI);Q<Bt>fr(90),la(90);Q<Branch>HE,Be;RC RO=RB;I shaky=0;
DP shaky+=ED(RB.p,i)<-35;
co rough=SM||Ca||shaky*8>=n;Q<FL>CC;AR{AB=RB.pi;FL RA[125];I k=0;FR(j,W(0,i-59),M(n,i+62)){Ad=RB.PJ;
SK(i==j||AA==j||AD>=CJ||AU+1<Ay||BQ Ar);
RA[k++]=-va UP;}if(k>=5+1){S NT(RA,RA+5,RA+k);CC.PB(RA[5]-*S min_element(RA,RA+5));}}if(rough&&!di&&I(CC SI)>n/3){I at=CC SI/2;
S NT(CC BE,CC BE+at,CC.ed);G factor=S clamp(S pow(16/W(1.,G(CC[at])),85*.01),30*.01,220*.01);for(FL&x:va)x*=factor;sc*=factor;}
E clean=va;E normal=va;E updateMarks=J(){I where[500];H&PA=RB.p;AR where[PA[i]]=i;EX(!rough||di);
FL ma[501]={},ask[501]={},bid[501]={},fwd[501],RE[501];AP[501],r[501];LL O[501]={},P[501]={};FL avg=0;AR{AB=PA[i];O[AA]=O[i]+AE;
P[AA]=P[i]+AN;l[u]=AD-1;r[u]=AU-1;Bh l[u]=W(l[u],where[v]+1);Aq r[u]=M(r[u],where[v]-1);FL d=M(i-l[u],r[u]-i)+(r[u]-l[u])*.25f;
ma[u]=22*5/(5+d);avg+=ma[u];}avg/=n;fz ma[u]-=avg;E pe=J(AB,AY,AX){I t=j+(j>i);E dc=(O[t]-O[i])*AN-(P[t]-P[i])*AE;
I dx=W({0,l[u]-j,j-r[u]});RT FL(dc*sc*IB*.01*52+4*dx);};FZ(Ah,2){AC FL ca=30;AR{AB=PA[i];fwd[u]=RE[u]=-ca;Cl=S clamp(Cl,-ca,ca);
Cz=S clamp(Cz,-ca,ca);}AR{AB=PA[i];FL oldx=normal[u*PI+tip(PA,AA)];TO(j,W(0,i-95),M(AH,i+95)){Ad=PA[j];
SK(i==j||j==AA||l[u]>=r[v]||r[u]+1<l[v]||BQ Ar);
FL f=normal UP-.01f*22*Bi(j-i-1);SK(f<-3*ca);FL charge=M(pe(u,i,j-(j>i)),pe(v,j,i+(j>i)));f-=S clamp(charge,-ca,ca);
FL oldy=normal[src(PA,j)*PI+v];fwd[u]=W(fwd[u],f-.01f*60*oldy-bid[v]);RE[v]=W(RE[v],f-.01f*60*oldx-Cl);}}FL mean=0;
fz{Cl=M(fwd[u],ca);
Cz=M(RE[u],ca);mean+=Cl+Cz;}mean/=(2*n);fz Cl-=mean,Cz-=mean;}Dv clean UP=normal UP+ma[u]+ma[v]-.01f*48*(Cl+bid[v]);va=clean;};
updateMarks();I BY=0,pl=0,idle=0;H atStart=CL;for(I Ai=0;CL<BV;++Ai){AC UN stamp=Ai%255;if(!stamp&&Ai)CG(AL(Cn),255);
if(!(Ai%240)||RO.f<As-95./sc)RO=RB;
if(Ai%240==0||(BY&&BY<=Ai)){va=clean;
BY=0;}if(Ai&&!(Ai%36)&&!BY)updateMarks();if(pl>=5&&Ai>=10){pl=0;BY=Ai+15;FZ(i,10){I a=1+X(AH);FZ(h,22){I b=1+X(AH);
E fee=J(Af){AB=src(RO.p,x)*PI+tip(RO.p,x);RT 2*clean[u]-va[u];};if(fee(b)<fee(a))a=b;}va[src(RO.p,a)*PI+tip(RO.p,a)]-=13.f;
}}++pl;I pct=100*(CL-atStart)/W(Clock::duration(1),BV-atStart);I age=idle;if(RO.f>=As-1.e-10&&!BY)++idle;
co CS=!di&&(rough?(Ai<60||(age<3&&pct<50)):(Ai<32||(age<4&&pct<35)));co SW=di||Ca||(!SM&&n>=350);
CI De=CS?5+dr:0+(SW?31+X(33):12+X(28));CI repeat=CS?24+X(24):(SW?120+X(125):62+X(79));CD delay=1.-.005*X(6);I ro=1+X(AH);
FZ(i,(SW?6:3)){AX=1+X(AH);
if(ED(RO.p,j)<ED(RO.p,ro))ro=j;}I CO=1;Ac.p.assign(RO.pb,RO.p.ed);Ac.CT=RO.CT;Ac.SC=0.;Ac.SL=ro;Ac.scar=-1;Ac.AJ=0;
AR Ac.PL[RO.pi]=i;
Ac.PL[n]=n;Ac.PL[n+1]=-1;G PE=1.e-6;I OR=src(RO.p,ro)*PI+tip(RO.p,ro);Cn[OR]=stamp;height[OR]=0.;
FZ(AT,repeat&&CO&&CL<BV){I WD=CS?M(90,De+AT*4/20):SW?De:M(90,De+AT*8/10+M(pl,22));
HE cl;Be cl;G CU=-1.e100;CI freeSlot=AT%2;FZ(id,CO){H&s=fr[id];H&p=s.p;CI SL=s.SL,HO=s.AJ?s.SL:s.scar;
G dormant=HO<0?0.:M(0.,G(ED(p,HO)));I L=W(SL-(SW?34:26)-X(SW?42:36),0);I R=M(SL+(SW?34:26)+X(SW?42:36),n);
if(!freeSlot&&!CS){if(DR)L=W(0,L-(SW?138:108));
else R=M(n,R+(SW?138:108));}I jam=(Bi(s.AJ)&511)-1,far=Bi(s.AJ)>>9;if(s.AJ){L=W(0,jam-22);R=M(n,far+22+1);}H&PS=s.PL;
I center=s.AJ?jam:SL;LL sumO=0,sumP=0;DN(i,center-1,L){Ad=pi,u=src(p,i);sumO-=bi[v].N;sumP-=bi[v].T;
w[i]={sumO,sumP,u*PI,v,SH(bi[v].RI-i-1),SH(AA-bi[v].LE),va UP};}sumO=sumP=0;FR(i,center,R){Ad=pi,u=src(p,i);
w[i]={sumO,sumP,u*PI,v,SH(bi[v].RI-i-1),SH(AA-bi[v].LE),va UP};sumO+=bi[v].N;sumP+=bi[v].T;}I rowEnd=src(p,R)*PI,LA=tip(p,R);
w[R]={sumO,sumP,rowEnd,LA,SH(n),SH(n),va[rowEnd+LA]};E accept=J(AP,I m,I r,I FO,I WE,G Z,DO,CM,I AJ)DX((noinline)){Cn[WE]=stamp;
height[WE]=SC;if(AJ){if((I)Be SI==5){EX(Z<=Be.fr().Z);S Cr(AL(Be));Be.Bs();}Be.PB({Z,SC,s.BH,id,l,m,r,FO,0,AJ});S pu(AL(Be));RT;
}if(SC>PE){PE=SC;VI OD(AL(p));Dx;pl=0;RO=ev;if(RO.f>As+1.e-12)idle=0;RR(RO);}if DJ{EX(Z<=HE[0].Z);S Cr al;HE.Bs();}
HE.PB({Z,SC,s.BH,id,l,m,r,FO,0,AJ});S pu al;if DJ CU=HE[0].Z;};E slip=J(AP,I r,I d,I ex=0){I k=ex?ex:d;E&x=w[l];E&y=w[l+d];
E&z=w[r];E&a1=w[r+k];CM=(a1.N-y.N)*(z.T-x.T)-(a1.T-y.T)*(z.N-x.N);EX(s.BH>BU);
AC FL t0=va[x.u+z.v],t1=va[a1.u+y.v],t2=va[z.u+x.v],t3=va[y.u+a1.v];G sum=G(t0)+t1+t2+t3;FL FI=M(t0,t1),OT=M(t2,t3);
G AG=M(FI,OT);G se=M(W(FI,OT),M(W(t0,t1),W(t2,t3)));DO=s.SC+sum-x.LO-y.LO-z.LO-a1.LO-dc*sc*IB;
if(HO!=l&&HO!=l+d&&HO!=r&&HO!=r+k)se=M(dormant,se);
G Z=SC-delay*AG+.04*(sum-4*AG)-0.5*M(0.,se+20);EX(Z<=CU&&SC<=PE);I FO,WE;if(t0==AG)FO=l,WE=x.u+z.v;
else if(t1==AG)FO=l+k,WE=a1.u+y.v;
else if(t2==AG)FO=r+k-d,WE=z.u+x.v;
else FO=r+k,WE=y.u+a1.v;
EX(Dz-1.e-6&&SC<=PE);
FR(i,l,l+d){EX(ex&&w[i].fo<r+k-l-d);
IN(v,NE[pi])EX(UN(AI-l-d)<UN(r+k-l-d));}FR(i,r,r+k){EX(ex&&w[i].BA<r-l);IN(v,At[pi])EX(UN(AI-l)<UN(r-l));}
if(k!=d)FR(i,l+d,r)EX(w[i].fo<k-d||w[i].BA<d-k);
if(SC>PE){PE=SC;
VI OD(AL(p));exchange(OD,l,r,d,k);pl=0;RO=ev;if(RO.f>As+1.e-12)idle=0;RR(RO);}if DJ{EX(Z<=HE[0].Z);S Cr al;HE.Bs();}
Cn[WE]=stamp;height[WE]=SC;HE.PB({Z,SC,s.BH,id,l,-d,r,FO,ex});S pu al;if DJ CU=HE[0].Z;};
if(!s.AJ&&(Ca||!(Ai%8))){UN char events[502]={};
I lo=n,hi=0;FZ(t,6){I d=t/2+1,OF=t%2?d:0,i=SL-OF;SK(i<L||i+d>R);I Ae=L,to=R-d;FR(j,i,i+d){Ae=W(Ae,i-w[j].BA);to=M(to,i+w[j].fo);
IN(u,At[PJ])if(AM<i)Ae=W(Ae,AM+1);
IN(u,NE[PJ])if(AM>=i+d)to=M(to,AM-d);}SK(Ae+d>=i&&i+d>=to);lo=M(lo,Ae+OF);hi=W(hi,to+OF);events[Ae+OF]|=1<<t;
events[to+OF+1]|=1<<t;}I ac=0;TO(j,lo,hi){ac^=events[j];I DI=Bi(SL-j);SK(!ac||DI<2);I MA=ac&(DI>3?63:DI==3?15:3);
E bad=J(I k){RT(j<SL?w[k].fo:w[k].BA)<DI;};MA&=~(bad(j)?21:bad(AF)?20:bad(j+2)?16:0);
MA&=~(bad(j-1)?42:bad(j-2)?40:bad(j-3)?32:0);AP=M(SL,j),r=W(SL,j);for(;MA;MA&=MA-1){I t=DY(UN(MA)),d=t/2+1,OF=t%2?d:0;
slip(l-OF,r-OF,d);}}}if(!s.AJ&&HO>=L&&HO<=R&&dormant<-23&&Bi(HO-SL)<=50&&id<28&&!((id+AT)%2)){Co I ta=6;st Group{I PL[ta],si=0;
G VA[ta];void put(I p,DO){EX(si==ta&&SC<=VA[ta-1]);AY=ta-1;if(si<ta)i=si++;for(;i&&VA Aj<SC;--i){PL[i]=PL Aj;VA[i]=VA Aj;}
PL[i]=p;VA[i]=SC;}};E pair=J(AY,I OT){Group N{};I lo=W(L,i-32),hi=M(R,i+32);
E test=J(AX)CE{FL BD=va[w[i].u+w[j].v],outgoing=va[w[j].u+w[i].v];DO=G(BD)+outgoing-w[j].LO;SC-=.01*65*M(BD,outgoing);
N.put(j,SC);};if(i>lo&&w Aj.BA)FR(j,lo,i)if(j!=OT&&w[j].fo)test(j);if(i<hi&&w[i].fo)TO(j,AA,hi)if(j!=OT&&w[j-1].BA)test(j);RT N;
};E x=pair(SL,HO),y=pair(HO,SL);FZ(i,x.si)FZ(j,y.si){AP=M(SL,x.PL[i]),r=W(SL,x.PL[i]);I m=M(HO,y.PL[j]),h=W(HO,y.PL[j]);
if(m<l)sw(m,l),sw(r,h);
if(l<m&&m<r&&r<h&&w[l].fo>=h-m&&w[r].BA>=r-l)slip(l,r,m-l,h-r);}}
E expand=J(I a0,I b0,I BO,BL re=FA,BL repair=FA)CE{I jump=b0-a0;BL permit=Ca&&jump==1&&!repair;
if(jump>Dw)BO=re?W(BO,a0-Dw):M(BO,b0+Dw);
I at=repair?(re?jam:far+1):(re?a0-1:b0+1),AJ=0,blocked=0,FI=0;EX(re?at<BO:at>BO);H&x=w[a0];H&y=w[b0];AZ do1=y.N-x.N,dp1=y.T-x.T;
CD xy=va[x.u+y.v],ba=s.SC+xy-x.LO-y.LO;CD un=sc*IB;G pe=HO==a0||HO==b0?0.:dormant;using V=G DX((vector_size(16)));
AC V pivot={xy,xy};CD penalty0=M(0.,pe+20.);CI Ah=re?-1:1;AZ OF=repair?y.N*dp1-y.T*do1:0;
E clear=J(I q)CE{if(re?w[q].fo>=jump:w[q-1].BA>=jump)RT TR;RF(!permit||++blocked>4);I h=re?q+1:q-2;if(!AJ)FI=h;
AJ=re?-(h+1+512*FI):FI+1+512*h;RT TR;};for(;re?at>=BO:at<=BO;at+=Ah*2){BK(!clear(at));I debt0=AJ;BL both=at!=BO&&clear(at+Ah);
H&z0=w[at];H&z1=w[both?at+Ah:at];E CT=J(AC Cut&z){RT z.N*dp1-z.T*do1-OF;};LL dc0=CT(z0),dc1=CT(z1);
V yz={va[y.u+z0.v],va[y.u+z1.v]},zx={va[z0.u+x.v],va[z1.u+x.v]};V small=Df(zx,yz),large=__builtin_ia32_maxpd(zx,yz);
V AG=Df(small,pivot);V se=Df(__builtin_ia32_maxpd(small,pivot),large);V due={HO==at?0.:penalty0,HO==at+Ah?0.:penalty0};
V SC=ba+yz+zx-V{z0.LO,z1.LO}-V{G(dc0),G(dc1)}*un;V Z=SC-delay*AG+.04*(xy+yz+zx-3.*AG)-.5*Df(se+20.,due);
I flags=__builtin_ia32_movmskpd((V)((Z>CU)|(SC>PE)));if(__builtin_expect(BL(flags),FA)){E tryOne=J(I k)CE{I owed=k?AJ:debt0;
if(owed)Z[k]-=3;
EX((owed||k)&&Z[k]<=CU&&(owed||CK<=PE));
CM=k?dc1:dc0;EX(s.BH>BU);I PO=at+k*Ah;H&z=w[PO];AP=re?PO:a0,m=re?a0:b0,r=re?b0:PO;I WE,FO;if(re&&zx[k]==AG[k])WE=z.u+x.v,FO=l;
else if(xy==AG[k])WE=x.u+y.v,FO=re?r:l;
else if(re||yz[k]==AG[k])WE=y.u+z.v,FO=re?l+r-m:r;
else WE=z.u+x.v,FO=l+r-m;
if(owed)WE+=PI*PI;
EX(Dz[k]-1.e-6&&CK<=PE);
accept(l,m,r,FO,WE,Z[k],CK,dc,owed);};if(flags&1)tryOne(0);if((flags&2)&&both)tryOne(1);}BK(!both);}};
if(s.AJ){if(s.AJ>0){FR(m,far+1,R&&w[m-1].fo>0){I BO=W(L,m-w[m].BA);
IN(v,At[p[m]])BO=W(BO,AI+1);
if(BO<=jam)expand(m,m+1,BO,TR,TR);}}else{DN(l,jam-1,L&&w[l+1].BA>0){I BO=M(R,l+1+w[l].fo);IN(v,NE[p[l]])BO=M(BO,I(AI));
if(BO>far)expand(l,l+1,BO,FA,TR);}}NX;}BL BI[502]={};BL*US=BI+1;I LI=R,room=n;FR(m,SL+1,R){room=M(room,I(w[m-1].fo));BK(!room);
H&ns=succ[p[m-1]];E ma=J(AB){US[AM]=TR;LI=M(LI,I(AM));};FZ(k,4)ma(ns.v[k]);if nf ma(outArc[p[m-1]][k+4]);
if(LI<m)for(LI=m;LI<R&&!US[LI];++LI){}
expand(SL,m,M(LI,m+room));}UN DI=R-SL;I Ab=W(L,SL-W(I(Ca),I(w[SL].BA)));DN(l,SL-1,Ab){DI=M(DI,UN(w[l].fo));H&ns=succ[p[l]];
E scan=J(AB){DI=M(DI,UN(AM-SL));};FZ(k,4)scan(ns.v[k]);if nf scan(outArc[p[l]][k+4]);BK(!DI);expand(l,SL,SL+DI);}I free=n;
LI=L-1;for(I m=SL-1;m>L;--m){free=M(free,I(w[m].BA));BK(!free);H&ns=pred[p[m]];E ma=J(AB){US[AM]=TR;LI=W(LI,I(AM));};
FZ(k,4)ma(ns.v[k]);
if nf ma(inArc[p[m]][k+4]);
if(LI>=m)for(LI=m-1;LI>=L&&!US[LI];--LI){}
expand(m,SL,W(LI+1,m-free),TR);}}for(E&b:Be){if DJ{SK(b.Z<=HE.fr().Z);S Cr al;HE.Bs();}HE.PB(b);S pu al;}CO=HE SI;
FZ(i,(I)HE SI){E&b=HE[i];
E&CH=la[i];BP=DM.p;CH.CT=b.CT;CH.SC=b.SC;CH.SL=b.SL;CH.AJ=b.AJ;CH.PL=DM.PL;if(b.ex){exchange(BP,b.l,b.r,-b.m,b.ex);
FR(i,b.l,b.r+b.ex)CH.PL[CH.pi]=i;}else if(b.m<0){FZ(i,-b.m){sw(BP[b.l+i],BP[b.r+i]);CH.PL[BP[b.l+i]]=b.l+i;
CH.PL[BP[b.r+i]]=b.r+i;}}else{S CV(CH.pb+b.l,CH.pb+b.m,CH.pb+b.r);FR(i,b.l,b.r)CH.PL[CH.pi]=i;}I h=DM.AJ?DM.SL:DM.scar;
if(h<0||h==b.l||h==b.r||b.ex)h=-1;
else if(b.m>0){if(h==b.m)h=-1;
else if(b.l<h&&h<b.r)h+=h<b.m?br:b.l-b.m;}else{if(h==b.l-b.m||h==br)h=-1;else if(b.l<h&&h<b.l-b.m)h+=b.r-b.l;
else if(b.r<h&&h<br)h+=b.l-b.r;}Ci=h;E Bf=J(I q){if(q!=b.SL&&(Ci<0||ED(BP,q)<ED(BP,Ci)))Ci=q;};Bf(b.l);if(b.ex){Bf(b.l+b.ex);
Bf(b.r+b.ex+b.m);Bf(b.r+b.ex);}else{Bf(b.r);if(b.m<0){Bf(b.l-b.m);Bf(br);}else Bf(b.l+br);}
if(ED(BP,Ci)<-20&&ED(BP,Ci)<ED(BP,b.SL))sw(CH.SL,Ci);}la.swap(fr);BK(PE>1.e-5&&(CS||AT>=3));}}}
if(an&&Bo&&CL<Cp){E gateCycle=J(RC ba,E BB,I WD,I AT,I fan,G slack,G PR,I shortest){CI ST=n+1;
Bk=W(1.,QS+ba.g),un=sc/BU;VD w(ST*ST);Q<LL>O(ST),P(ST),Cq(ST);VI AG(n),HI(n),Ap BM,domain;E arc=Ct{RT w[i*ST+j];};
fz{Bg w[u*ST+v]=Di;}st Patch{I LE,RI,AQ,af,HO,Z;LL le,ra;G fi;};I ca=M(7,WD);Q<Q<Patch>>AW(n);st Choice{FL SC=-1e30f;I patch=-1;
};Q<Choice>matrix(n*n);Q<Q<I>>rows(n);VI previous BM,dirty(n),roots;VI taboo BM,expires BM,moved;I stalls=0;
FZ(Ah,84&&CL<BB){H&p=ba.p;
AR{AB=pi;
AM=i;O[AA]=O[i]+AE;P[AA]=P[i]+AN;Cq[u]=O[i]*AN-P[AA]*AE;}IN(u,p){Az=AD-1;HI[u]=AU-1;Bh Az=W(Az,AI+1);Aq HI[u]=M(HI[u],AI-1);}
domain cl;roots cl;E member=J(AP,I Z,AX){RT p[l+((Z>>(j*3))&7)];};for(AP=0;l<n;){EX(Ck);if(a[p[l]].LE==a[p[l]].RI){++l;NX;}
I r=l;WH(r<n&&r-l<ca&&a[p[r]].LE!=a[p[r]].RI)++r;BL changed=!S equal(pb+l,pb+r,previous BE+l);FR(i,l,r){AB=pi;domain PU;
dirty[u]=changed;Ap[u]=l;if(changed)AW[u]cl;}if(!changed){l=r+1;NX;}I d=r-l,OD[8],seen[8][8][8]={};G baseline=0;LL OR=0;
I prevNode=l?p[l-1]:n,nextNode=r<n?p[r]:n;FZ(j,d){OD[j]=j;AB=p[l+j];baseline+=arc(j?p[l+j-1]:prevNode,u);OR+=(O[l+j]-O[l])*AN;}
baseline+=arc(p[r-1],nextNode);do{I Z=0,wrong=0,AQ=prevNode;LL sum=0,dc=-OR;G VA=-baseline;FZ(j,d){Z|=OD[j]<<(3*j);
AB=p[l+OD[j]];if(Az>l+j||HI[u]<l+j)++wrong;VA+=arc(AQ,u);AQ=u;dc+=sum*AN;sum+=AE;}SK(wrong>1);VA+=arc(AQ,nextNode)-un*PR*dc;
LL le=0,ra=0;FZ(j,d){AB=p[l+OD[j]];ra+=AN;
if(!wrong||Az>l+j||HI[u]<l+j){I b=j?p[l+OD[j-1]]:prevNode,e=AF==d?nextNode:p[l+OD[AF]];
G f=VA-arc(b,u)-arc(u,e);E&opts=AW[u];I&known=seen[OD[j]][j?OD[j-1]:d][AF==d?d:OD[AF]];
if(!known){opts.PB({l,r,b,e,l+j,Z,le,ra,f});
known=I(opts SI);}else if(f>opts[known-1].fi)opts[known-1]={l,r,b,e,l+j,Z,le,ra,f};}le+=AE;}}WH(S next_permutation(OD,OD+d));
l=r+1;}IN(u,domain){EX(Ck);E&Y=rows[u];Y cl;E Aw=matrix.DA+u*n;IN(v,domain){E&c=Aw[v];
if(Ap[u]==Ap[v]||Ap[v]>HI[u]||Ap[v]+ca-1<Az){c={};
NX;}if(dirty[u]||dirty[v]){c={};LL dx=AE-Bm,dy=AN-Bn;FZ(h,I(AW[v]SI)){H&b=AW[v][h];SK(b.HO<Az||b.HO>HI[u]);
CM=dy*(O[b.LE]+b.le)-dx*(P[b.LE]+b.ra)-Cq[u]+Cq[v];G va=b.fi+arc(b.AQ,u)+arc(u,b.af)-PR*un*dc;if(va>c.SC)c={FL(va),h};}}
if(c.patch>=0)Y.PB(v);}I ta=M(fan,I(Y SI));S DD(Y BE,Y BE+ta,Y.ed,Ct{RT Aw[i].SC>Aw[j].SC;});Y.Br(ta);
if(ta&&Aw[Y[0]].SC>-slack)roots PU;}I PA[9],ticks=0;G be=-12;RC KE;Cg US(n);E close=J(I k,G ME){EX(ME<be-3.);E tr=p;
Cy{AB=PA[i],v=PA[(AA)%k];
H&b=AW[v][matrix Ar.patch];FR(x,b.LE,b.RI)tr[x]=x==b.HO?u:member(b.LE,b.Z,x-b.LE);}E c=EV(tr);
EX(c.CT>BU||c.f<=ba.f+be/sc+1e-12);
if(c.f<=As+1e-12){FZ(j,k){AB=PA[j],v=PA[(AF)%k];
EX(expires[u]>=Ah&&taboo[u]==Ap[v]);}}AR EX(PS[i]+1<a[i].LE||PS[i]+1>a[i].RI);Cf EX(AM>=AI);KE=c;moved.assign(PA,PA+k);
be=(c.f-ba.f)*sc;};BL timed=FA;E extend=J(E&&SE,I LN,G ME)->void{if(!(++ticks&127)&&Ck){timed=TR;RT;}AB=PA[LN-1];
E Y=matrix.DA+u*n;if(LN>=shortest&&Y[PA[0]].patch>=0)close(LN,ME+Y[PA[0]].SC);EX(LN>=AT||LN>=7);IN(v,rows[u]){SK(US[Ap[v]]);
G BC=ME+Y[v].SC;BK(BC<-slack||timed);US[Ap[v]]=1;PA[LN]=v;SE(SE,LN+1,BC);US[Ap[v]]=0;}};IN(u,roots){BK(timed);PA[0]=u;
US[Ap[u]]=1;extend(extend,1,0.);US[Ap[u]]=0;}BK(KE.p EM);if(KE.f>As+1e-12){RR(KE);stalls=0;}
else BK(++stalls>=14||KE.f<As-35./sc);
IN(u,moved){taboo[u]=Ap[u];
expires[u]=Ah+4;}previous=p;ba=KE;}};H ringStop=M(Cp,CL+BG(200));gateCycle(RB,ringStop,6,6,10,5.,1.,2);}
if(useBand&&!ES&&Bo){using Aa=UN LL;
Co I D=37,beam=40;st Bt{Aa rem;I Ab,Ae,PO;Bj,T;G VA;};Q<Bt>Cd[D];VI who(n),ma AS,SL(8192),US(8192);Q<Aa>ac AS,Ce AS;I epoch=0;
VI donor BM;for(I TU=1;CL<Cp;++TU){co RE=DR;E p=RB.p;if(RE)S re(AL(p));Bk=S MB,un=.5*sc*IB;CI k=M(n,D-1);
I SP=M(n,k+X(k*(1<<X(3))));I L=X(n-SP+1),R=L+SP;E ED=Ct{if(!i||j==n)RT 0.;AB=p Aj,v=PJ;if(RE)sw(u,v);RT Di;};I b[D]={L};b[k]=R;
I FC=1;if(evolve&&X(100)<70){I id=partner(RB);if(id>=0){H&q=AW[id].p;if(RE){donor[q.fr()]=-1;DP donor[q[i]]=q Aj;}
else{donor[q.BA()]=-1;
DP donor[q Aj]=q[i];}FR(i,L,R)PS[pi]=i;Q<S pair<G,I>>Aw;FR(x,L+1,R){Ad=donor[PX];SK(v<0);I y=AI;SK(y<=L||y>=R||p[y]!=v||x==y);
G VA=ED(x,y)-.5*(ED(x,x)+ED(y,y))+.01*X(600);Aw.EP(-VA,x);}I CO=M(13,I(Aw SI));S DD(Aw BE,Aw BE+CO,Aw.ed);
FZ(j,CO&&FC+2<k){Af=Aw[j].se,y=PS[donor[PX]];
for(I z:{x,y})if(ma[z]!=TU)b[FC++]=z,ma[z]=TU;
if(!X(3)){I z=DR?x-1-dr:y+1+dr;
if(z>L&&z<R&&ma[z]!=TU)b[FC++]=z,ma[z]=TU;}}}}FR(t,FC,k){Af=-1;FZ(c,4){I y=1+L+X(SP-1);if(ma[y]!=TU&&(x<0||ED(y,y)<ED(x,x)))x=y;
}if(x<0){do x=1+L+X(SP-1);WH(ma[x]==TU);}ma[x]=TU;b[t]=x;}S sort(b+1,b+k);I lo[D]={},hi[D],WD[D]={};Aa ne[D]={};
Bj[D]={},T[D]={},po[D]={},pp[D]={};AR PS[pi]=i;FZ(x,k){hi[x]=R;WD[x]=b[x+1]-b[x];FR(i,b[x],b[x+1]){AB=pi;who[u]=x;
lo[x]=W(lo[x],(RE?n-AU:AD-1)-i+b[x]);hi[x]=M(hi[x],(RE?n-AD:AU-1)-i+b[x]);N[x]+=AE;T[x]+=AN;
IN(v,(RE?NE[u]:At[u]))if(AI>=L&&who[v]!=x)ne[x]|=1ull<<who[v];}if(RE)sw(N[x],T[x]);po[x+1]=po[x]+N[x];pp[x+1]=pp[x]+T[x];}
TO(i,L,R)ac[i]=Ce[i]=0;
FZ(x,k){FM{I y=bu(r);
lo[x]=W(lo[x],lo[y]+WD[y]);}}DN(x,k-1,0){FM{I y=bu(r);hi[y]=M(hi[y],hi[x]-WD[y]);}ac[W(L,lo[x])]|=1ull<<x;
if(hi[x]<R)Ce[hi[x]+1]|=1ull<<x;}TO(i,L+1,R){Ce[i]|=Ce Aj;ac[i]=(ac[i]|ac Aj)&~Ce[i];}G s[D][D],BR[D][D];Aa allow[D]={};
TO(i,0,k){I LE=i==k?L:b[AA];
TO(j,0,k){s[i][j]=ED(LE,b[j])-.5*ED(LE,LE)-.5*ED(b[j],b[j]);
if(s[i][j]>=-30.)allow[i]|=1ull<<j;
BR[i][j]=.1*W(-60.,s[i][j]);}}Cd[0]={{(1ull<<k)-1,k,0,L,0,0,0.}};FZ(t,k){E&q=Cd[t+1];q cl;++epoch;FZ(j,I(Cd[t]SI)){H&h=Cd[t][j];
Aa opt=HR&ac[h.PO];if(k-t>8)opt&=allow[h.Ab]|(-HR&HR);for(Aa r=opt;r;r&=r-1){Af=bu(r),at=h.PO+WD[x];
SK((ne[x]&HR)||(Ce[at]&HR&~UL));
G v=h.VA+s[h.Ab][x]-un*((h.N-po[x])*T[x]-(h.T-pp[x])*N[x]);I FI=bu(HR);if(t+1==k)v+=s[x][k]-BR[h.Ab][x]-BR[x][k];
else if(x==FI)v-=BR[h.Ab][x];
else{I AQ=63-__builtin_clzll(HR&(UL-1));
I af=bu((HR|(1ull<<k))&(-2ull<<x));v+=BR[x][FI]+BR[AQ][af]-BR[h.Ab][FI]-BR[AQ][x]-BR[x][af];}Aa Z=HR*56+x;
I id=(Z^(Z>>18)^(Z>>36))&8191;if(US[id]!=epoch||Dq.Ab!=x||Dq.rem!=(HR^UL)){US[id]=epoch;SL[id]=I(q SI);q.EP();}
else SK(Dq.VA>=v);
Dq={HR^UL,x,j,at,h.N+N[x],h.T+T[x],v};}}if(I(q SI)>beam){S NT(q BE,q BE+beam,q.ed,[](E&x,E&y){RT x.VA>y.VA;});q.Br(beam);}}
E&finals=Cd[k];I id=-1;FZ(i,I(finals SI))if(finals[i].VA>1e-8&&(id<0||finals[i].VA>finals[id].VA))id=i;SK(id<0);E tr=p;
E dst=tr BE+R;for(AY=k;i>0;--i){H&h=Cd[i][id];Af=h.Ab;dst=S copy_backward(pb+b[x],pb+b[x+1],dst);id=h.Ae;}if(RE)S re(AL(tr));
RR(EV(tr));}}IN(u,RB.p)Ch<<u+1<<' ';Ch<<'\n';RT 0;}if(n<=32&&!be EM){E LM=J(AC VI&OD,LL&CT,G&g,G&e){VI PO;measure(OD,PO,CT,g,e);
RF(CT>BU);
fz{RF(PO[u]+1<AD||PO[u]+1>AU);}fz{Aq RF(PO[u]>=PO[v]);}RT TR;};VI cb=be;LL cc=0;G cg=0,Dg=0;
if(LM(cb,cc,cg,Dg)){G Dh=OB(cc,cg,Dg);
FZ(pass,4){G PV=Dh;
VI passBest=cb;FZ(l,n){FR(MD,l+1,n){TO(r,MD+1,n){VI CA=cb;S CV(CA BE+l,CA BE+MD,CA BE+r);LL Dr=0;G Ds=0,Dt=0;
SK(!LM(CA,Dr,Ds,Dt));
CD VA=OB(Dr,Ds,Dt);if(VA>PV+1e-12){PV=VA;passBest=CF(CA);}}}}BK(PV<=Dh+1e-12);cb=CF(passBest);Dh=PV;LM(cb,cc,cg,Dg);be=cb;}}}
IN(u,be)Ch<<u+1<<' ';
Ch<<'\n';}
