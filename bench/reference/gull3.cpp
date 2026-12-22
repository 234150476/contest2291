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
#define ca candidate
#define bg budget
#define ps position
#define sd stride
#define rC RefCandidate
#define rb refBest
#define cU current
#define cc currentCost
#define st state
#define oq oldQuality
#define cH chosen
#define mb refMoveBlock
#define cg currentGain
#define ob objective
#define rc refRecord
#define ex expanded
#define cr currentRisk
#define ns nextState
#define ds dest
#define ev evaluate
#define re result
#define dr draw
#define rm remaining
#define rg randomState
#define so sorted
#define sc scale
#define nq newQuality
#define dC deltaCost
#define rt refStarts
#define bS BeamState
#define cb currentBest
#define cn chain
#define fb forbidden
#define il initial
#define wd width
#define lm limit
#define us used
#define nl nextLayer
#define bs best
#define iD indegree
#define cV currentValue
#define ll leftLength
#define pm predecessorMask
#define qs qsum
#define bk blocks
#define pr price
#define dG deltaGain
#define ql quality
#define rf refresh
#define og openGraph
#define lM legalMeasured
#define dd deadline
#define mz maskSize
#define co cheapestOnly
#define pv passValue
#define dE deltaRisk
#define os outputSum
#define sa stopSA
#define ib invBudget
#define jp joinPrice
#define ur unreachable
#define rw riskWeight
#define rs rightSlack
#define pn penalty
#define aT attempt
#define va value
#define od order
#define ct cost
#define cx context
#define sr score
#define gn gain
#define rk risk
#define ls last
#define mk mask
#define lt left
#define gt right
#define cl color
#define sg strong
#define lk links
#define ac active
#define ly layer
#define ST struct
#define DB double
#define LL long long
#define OC out
#define IP pin
#define I int
#define S std
#define CA const auto
#define TM Clock::now()
#define MS std::chrono::milliseconds
#define CIN std::cin
#define RET return
#define VC std::vector
#define FO for
#define A auto
#define VD std::vector<double>
#define RW row
#define BL bool
#define NEXT continue
#define AD static_cast<double>
#define NT next
#define VI std::vector<int>
#define PB push_back
#define FI for(int i=0;i<n;++i)
#define EM empty()
#define FR front
#define NEXT_V for(int v:next[u])
#define VX a[v].left
#define MX std::max
#define UL a[u].left
#define UR a[u].right
#define MN std::min
#define VY a[v].right
#define C const
#define RD resize
#define FK for(int k=0;k<n;++k)
#define UP a[u].pin
#define UO a[u].out
#define CD const double
#define U64 std::uint64_t
#define RK rank
#define ARR std::array
#define U unsigned
#define FV for(int v=0;v<n;++v)
#define VL std::vector<long long>
#define CI const int
#define AI static_cast<int>
#define BA back()
#define FU for(int u=0;u<n;++u)
#define CL const long long
#define CR const auto&
#define PO pos
#define CLR clear()
#define ZS size()
#define BRK break
#define NE std::nth_element
#define BE begin()
#define EN end()
#define VB std::vector<unsigned char>
#define GU gain[u][v]
#define RU risk[u][v]
#define EACH_UV for(auto [u,v]:edges)
#define REV_I for(int i=n-1;i>=0;--i)
#define POS1 for(int pos=1;pos<=n;++pos)
#define KY key
#define COUT std::cout
#define BC refBest.cost
#define CC candidate.cost
#define TA tail
#define RO root
#define BF before
#define POB pop_back()
#define SL slot
#define PN parent
#define PREV_V for(int v:prev[u])
#define TG target
#define LO low
#define HI high
#define MD mid
#define BP refBest.p
#define UN unit
#define CT count
#define PA path
#define UT until
#define TK traceKind
#define RA radius
#define MK Mask
#define PF prefix
#define FJ for(int j=0;j<n;++j)
#define DP depth
#define RN round
#define FXD fixed
#define TT total
#define TL trial
#define AF after
#define EP emplace_back
#define CB const bool
#define PT pitch
#define LT lost
#define LR linkRisk
#define GP gaps
#define SW std::swap
#define CP candidate.p
#define ROT std::rotate
#define TP temp
#define MT merit
#define PS std::partial_sort
#define BS base
#define EG edge
#define AN anchors
#define LN len
#define BT bits
#define FW forward
#define PK pick
#define PR profit
#define WK weak
#define EACH_SLOT for(int u:slots[j])
#define LK linked
#define SM stream
#define PL pool
#define RDY guided
#define SP span
#define LG length
#define PTL potential
#define VA val
#define PH std::push_heap
#define TC touched
#define HP heap
#define RG region
#define CH choices
#define KR keeper
#define SG stages
#define FC firstCut
#define BG bridge
ST Agent{DB q;
LL OC,IP,pout;
I lt,gt;
};
ST Move{LL ct;
DB gn,rk;
};
#pragma GCC optimize("O3")
I main(){using Clock=S::chrono::steady_clock;
CA start=TM;
CA stop=start+MS(2490);
S::ios::sync_with_stdio(false);
CIN.tie(nullptr);
I n;
LL il,bg;
if(!(CIN>>n>>il>>bg))RET 0;
VC<Agent>a(n);
DB qs=0;
FO(A&x:a){CIN>>x.q>>x.OC>>x.IP>>x.pout;
qs+=x.q;
}
VC<VC<DB>>gn(n,VD(n));
VC<VC<DB>>rk(n,VD(n));
A readMatrix=[](VC<VC<DB>>&matrix){S::string token;
FO(A&RW:matrix)FO(DB&x:RW){CIN>>token;
I va=0,divisor=1;
BL fractional=false;
FO(char ch:token){if(ch=='.'){fractional=true;
NEXT;
}
va=10*va+(ch-'0');
if(fractional)divisor*=10;
}
x=AD(va)/divisor;
}};
readMatrix(gn);
readMatrix(rk);
I m;
CIN>>m;
VC<S::pair<I,I>>edges(m);
VC<VC<I>>NT(n),prev(n);
VI iD(n);
FO(A&[u,v]:edges){CIN>>u>>v;
--u;
--v;
NT[u].PB(v);
prev[v].PB(u);
++iD[v];
}
FO(A&x:a)CIN>>x.lt>>x.gt;
CA rawWindow=a;
S::queue<I>q;
FI if(!iD[i])q.push(i);
VI topo;
VI deg=iD;
while(!q.EM){I u=q.FR();
q.pop();
topo.PB(u);
NEXT_V if(--deg[v]==0)q.push(v);
}
for(int u:topo)NEXT_V VX=MX(VX,UL+1);
FO(I z=n-1;z>=0;--z){I u=topo[z];
NEXT_V UR=MN(UR,VY-1);
}
A measure=[&](C VI&od,VI&ps,LL&ct,DB&g,DB&e){ps.RD(n);
FK ps[od[k]]=k;
LL cx=il;
ct=0;
g=0;
e=0;
FK{I u=od[k];
ct+=UP*cx+a[u].pout*UO;
cx+=UO;
if(k+1<n)g+=gn[u][od[k+1]],e+=rk[u][od[k+1]];
}};
A ob=[&](LL ct,DB g,DB e){DB ql=qs+g;
if(qs+100.0*(n-1)==0)RET-AD(ct)/bg-0.002*e;
if(ql<=0)RET-1e100-AD(ct)/bg-0.002*e;
RET std::log(ql)-AD(ct)/bg-0.002*e;
};
VI ps(n),bs;
CD riskScale=0.002*(qs+85*(n-1));
if(n<=22){DB bestValue=-1e100;
ST bS{U64 mk=0;
I ls=-1;
LL ct=0;
DB g=0;
DB e=0;
DB RK=-1e100;
ARR<U char,22>od{};
};
VC<U64>pm(n,0);
FV{FO(I u:prev[v])pm[v]|=(U64{1}<<u);
}
C U64 mz=U64{1}<<n;
VL os(mz,0);
FO(U64 mk=1;mk<mz;++mk){C U64 bit=mk&(~mk+1);
CI u=AI(__builtin_ctzll(bit));
os[mk]=os[mk^bit]+UO;
}
VL rm(mz,bg+1);
rm.BA=0;
VC<U>eligible(n+1);
FU FO(I k=UL;k<=UR;++k)eligible[k]|=1u<<u;
FO(I mk=I(mz)-2;mk>=0;--mk){CI place=1+__builtin_popcount(U(mk));
CL ctx=il+os[mk];
FO(U avail=eligible[place]&~U(mk);avail;avail&=avail-1){CI u=__builtin_ctz(avail);
if(pm[u]&~U64(mk))NEXT;
CR x=a[u];
LL ct=ctx*x.IP+x.OC*x.pout+rm[mk|(1<<u)];
rm[mk]=MN(rm[mk],ct);
}}
CI beamLimit=n<=18?9000:6000;
C ARR<DB,9>rankRisk={0.0000,0.0010,0.0020,0.0035,0.0050,0.0100,0.0200,0.0350,0.0600};
FO(DB rw:rankRisk){VC<bS>beam(1),ex;
FO(I PO=0;PO<n;++PO){ex.CLR;
ex.reserve(beam.ZS*4);
FO(C bS&st:beam){FU{C U64 bit=U64{1}<<u;
if(st.mk&bit)NEXT;
CI place=PO+1;
if(place<UL||place>UR)NEXT;
if((pm[u]&~st.mk)!=0)NEXT;
CL nextCost=st.ct+UP*(il+os[st.mk])+a[u].pout*UO;
CL lowerCost=nextCost+rm[st.mk|bit];
if(lowerCost>bg)NEXT;
bS ns=st;
ns.mk|=bit;
ns.ls=u;
ns.ct=nextCost;
if(st.ls>=0){ns.g+=gn[st.ls][u];
ns.e+=rk[st.ls][u];
}
ns.od[PO]=u;
CD ql=qs+ns.g;
CD qualityTerm=rw>=0.035?0.0:(ql>0?std::log(ql):-1e100);
CD costTerm=rw>=0.060?0.0:-AD(lowerCost)/bg;
ns.RK=qualityTerm+costTerm-rw*ns.e;
ex.PB(ns);
}}
if(ex.EM)BRK;
if(AI(ex.ZS)>beamLimit){NE(ex.BE,ex.BE+beamLimit,ex.EN,[](C bS&lhs,C bS&rhs){RET lhs.RK>rhs.RK;});
ex.RD(beamLimit);
}
std::sort(ex.BE,ex.EN,[](C bS&lhs,C bS&rhs){RET lhs.RK>rhs.RK;});
beam.swap(ex);
}
FO(C bS&st:beam){if(st.mk!=mz-1)NEXT;
VI od(n);
FK od[k]=st.od[k];
CD va=ob(st.ct,st.g,st.e);
if(bs.EM||va>bestValue){bestValue=va;
bs=od;
}}}}
if(n>22){ST rC{VI p;
LL ct=0;
DB g=0,e=0,f=-1e100;
};
VB fb(n*n,0);
ST Arc{DB gn,rk;
};
VC<Arc>arcs(n*n);
FU FV arcs[u*n+v]={GU,RU};
EACH_UV fb[v*n+u]=1;
if(m>=4*n){VB reach(n*n);
REV_I{I u=topo[i];
NEXT_V{reach[u*n+v]=1;
FO(I w=0;w<n;++w)if(reach[v*n+w]){reach[u*n+w]=1;
fb[u*n+w]=fb[w*n+u]=1;
}}}}
S::mt19937 refRng(2291);
A ev=[&](C VI&od){rC c;
c.p=od;
measure(od,ps,c.ct,c.g,c.e);
c.f=ob(c.ct,c.g,c.e);
RET c;
};
VC<rC>rt;
VC<VC<I>>refSeen;
VD costKey(n);
FU costKey[u]=S::log1p(AD(UO)/UP);
FO(I aT=0;aT<48;++aT){VI deg=iD,od;
I ls=-1;
BL ok=true;
CD beta=0.5*(aT%12);
POS1{I cH=-1;
DB bestKey=1e100;
FU{if(deg[u]||UL>PO||PO>UR)NEXT;
DB KY=(UR-PO)+beta*costKey[u]+0.25*(refRng()*(1.0/4294967296.0));
if(ls>=0&&aT>0)KY+=(aT%4)*(arcs[ls*n+u].rk-0.02*arcs[ls*n+u].gn);
if(KY<bestKey)bestKey=KY,cH=u;
}
if(cH<0){ok=false;
BRK;
}
od.PB(cH);
deg[cH]=-1;
FO(I v:NT[cH])--deg[v];
ls=cH;
}
if(!ok||S::find(refSeen.BE,refSeen.EN,od)!=refSeen.EN)NEXT;
refSeen.PB(od);
rt.PB(ev(od));
}
if(rt.EM){VI deg=iD,od;
POS1{I cH=-1;
FU{if(deg[u]||UL>PO||PO>UR)NEXT;
if(cH<0||UR<a[cH].gt)cH=u;
}
if(cH<0)BRK;
od.PB(cH);
deg[cH]=-1;
FO(I v:NT[cH])--deg[v];
}
if(AI(od.ZS)!=n){FO(I i=1;i<=n;++i)COUT<<i<<(i==n?'\n':' ');
RET 0;
}
rt.PB(ev(od));
}
std::sort(rt.BE,rt.EN,[&](C rC&x,C rC&y){if((x.ct<=bg)!=(y.ct<=bg))RET x.ct<=bg;RET x.ct>bg?x.ct<y.ct:x.f>y.f;});
rC rb=rt.FR();
A rc=[&](C rC&ca){if(BC>bg?CC<BC:(CC<=bg&&ca.f>rb.f+1e-12)){rb=ca;
}};
A cheapestChains=[&](){FU if(prev[u].ZS>1||NT[u].ZS>1)RET;
ST Block{I head,TA;
LL OC,IP;
};
A earlier=[](C Block&x,C Block&y){RET x.OC*y.IP<y.OC*x.IP;
};
VC<Block>bk;
FO(I RO=0;RO<n;++RO)if(prev[RO].EM){CI first=AI(bk.ZS);
FO(I u=RO;;u=NT[u][0]){Block b{u,u,UO,UP};
while(AI(bk.ZS)>first&&earlier(b,bk.BA)){CR BF=bk.BA;
b.head=BF.head;
b.OC+=BF.OC;
b.IP+=BF.IP;
bk.POB;
}
bk.PB(b);
if(NT[u].EM)BRK;
}}
S::stable_sort(bk.BE,bk.EN,earlier);
VI od;
FO(CR b:bk){FO(I u=b.head;;u=NT[u][0]){I PO=AI(od.ZS)+1;
if(UL>PO||PO>UR)RET;
od.PB(u);
if(u==b.TA)BRK;
}}
rc(ev(od));
};
if(BC>bg)cheapestChains();
A optimizeWindows=[&](){constexpr I maxWidth=14;
VC<VC<I>>ac(n+1);
VI SL(n),due(n+1);
I wd=0;
POS1{I occupied=0;
FU{if(UL>PO||UR<PO)NEXT;
ac[PO].PB(u);
if(UL<PO)occupied|=1<<SL[u];
}
wd=MX(wd,AI(ac[PO].ZS));
if(wd>maxWidth)RET false;
FO(I u:ac[PO]){if(UL==PO){SL[u]=__builtin_ctz(~static_cast<U>(occupied));
occupied|=1<<SL[u];
}
if(UR==PO)due[PO]|=1<<SL[u];
}}
ST State{I mk,ls,PN;
LL cx,ct;
DB va;
};
ST Trace{I ls,PN;
};
VI lookup(wd*(1<<wd),-1);
VI required(n);
VC<VC<Trace>>history(n+1);
CA dd=MN(stop,TM+MS(600));
A solve=[&](DB ql,DB weight,BL co){VC<State>ly={{0,-1,-1,il,0,0.0}},nl;
POS1{if(TM>=dd)RET rC{};
I available=0;
I bySlot[maxWidth];
FO(I u:ac[PO]){available|=1<<SL[u];
bySlot[SL[u]]=u;
required[u]=0;
PREV_V if(VY>=PO)required[u]|=1<<SL[v];
}
nl.CLR;
FO(I i=0;i<AI(ly.ZS);++i){C State&s=ly[i];
CI forced=due[PO]&~s.mk;
if(forced&(forced-1))NEXT;
I options=forced?forced:(available&~s.mk);
while(options){CI bit=options&-options;
options^=bit;
CI k=__builtin_ctz(static_cast<U>(bit));
CI u=bySlot[k];
if(required[u]&~s.mk)NEXT;
CI mk=(s.mk|bit)&~due[PO];
CL add=UP*s.cx+a[u].pout*UO;
CL ct=s.ct+add;
DB va=s.va;
if(!co){va-=weight*AD(add)/bg;
if(s.ls>=0)va+=gn[s.ls][u]/ql-0.002*rk[s.ls][u];
}
I&id=lookup[mk*wd+k];
if(id<0){id=AI(nl.ZS);
nl.PB({mk,u,i,s.cx+UO,ct,va});
}
else{State&old=nl[id];
if(co?ct<old.ct:va>old.va)old={mk,u,i,s.cx+UO,ct,va};
}}}
history[PO].CLR;
FO(CR s:nl){lookup[s.mk*wd+SL[s.ls]]=-1;
history[PO].PB({s.ls,s.PN});
}
ly.swap(nl);
}
if(ly.EM)RET rC{};
I bestId=0;
FO(I i=1;i<AI(ly.ZS);++i){if(co?ly[i].ct<ly[bestId].ct:ly[i].va>ly[bestId].va)bestId=i;
}
VI od(n);
FO(I PO=n;PO>0;--PO){CR step=history[PO][bestId];
od[PO-1]=step.ls;
bestId=step.PN;
}
A re=ev(od);
rc(re);
RET re;
};
if(BC>bg)solve(1.0,0.0,true);
DB TG=MX(1.0,qs+rb.g);
FO(I pass=0;pass<5;++pass){A re=solve(TG,1.0,false);
if(re.p.EM)RET false;
if(re.ct>bg){DB LO=1.0,HI=2.0;
FO(I step=0;step<12;++step){re=solve(TG,HI,false);
if(re.p.EM)RET false;
if(re.ct<=bg)BRK;
LO=HI;
HI*=2.0;
}
FO(I step=0;step<8;++step){DB MD=(LO+HI)/2;
re=solve(TG,MD,false);
if(re.p.EM)RET false;
if(re.ct<=bg)HI=MD;
else LO=MD;
}
RET false;
}
CD actual=qs+re.g;
if(actual==TG)RET true;
if(actual<=0.0)RET false;
TG=actual;
}
RET false;
};
if(optimizeWindows()){FO(I u:BP)COUT<<u+1<<' ';
COUT<<'\n';
RET 0;
}
A repairPaths=[&](){if(m<n-20)RET;
VI mate(n,-1),seen(n,-1),child(n,-1);
A match=[&](A&&self,I u,I id)->BL{NEXT_V if(seen[v]!=id){seen[v]=id;
if(mate[v]<0||self(self,mate[v],id)){mate[v]=u;
RET true;
}}
RET false;
};
for(int u:topo)match(match,u,u);
FV if(mate[v]>=0)child[mate[v]]=v;
VC<VC<I>>paths;
VI UN,owner(n),index(n);
I CT=1;
FO(I RO:topo)if(mate[RO]<0){VI PA;
FO(I u=RO;u>=0;u=child[u]){owner[u]=I(paths.ZS);
index[u]=I(PA.ZS);
PA.PB(u);
}
UN.PB(CT);
if(CT>2000000/(1+I(PA.ZS)))RET;
CT*=1+I(PA.ZS);
paths.PB(S::move(PA));
}
I w=I(paths.ZS);
VL ct(CT,bg+1),ctx(CT);
VI ls(CT,-1),taken(w);
ct[0]=0;
ctx[0]=il;
CA UT=MN(stop,TM+MS(430));
FO(I s=0;s<CT-1;++s){if((s&2047)==0&&TM>=UT)RET;
if(ct[s]>bg)NEXT;
I PO=1;
FO(I k=0;k<w;++k){taken[k]=s/UN[k]%(1+I(paths[k].ZS));
PO+=taken[k];
}
FO(I k=0;k<w;++k){if(taken[k]==I(paths[k].ZS))NEXT;
I u=paths[k][taken[k]];
if(PO<UL||PO>UR)NEXT;
BL ok=true;
PREV_V if(taken[owner[v]]<=index[v]){ok=false;
BRK;
}
if(!ok)NEXT;
I t=s+UN[k];
LL va=ct[s]+ctx[s]*UP+UO*a[u].pout;
if(va<ct[t]){ct[t]=va;
ctx[t]=ctx[s]+UO;
ls[t]=u;
}}}
if(ct.BA>bg)RET;
VI od(n);
I s=CT-1;
REV_I{od[i]=ls[s];
s-=UN[owner[od[i]]];
}
rc(ev(od));
};
if(BC>bg)repairPaths();
VB signal;
I TK=-1,traceCut=0;
A decode=[&](){if(n>500)RET;
I cnt[3][201]={};
DB hit[3][201]={},sum=0,sq=0;
A KY=[&](I u,I v,I k){CR e=arcs[u*n+v];
RET I(k==0?e.gn:(k==1?0:e.gn)+100*(1-e.rk));
};
FU FV if(u!=v){A&x=a[u];
A&y=a[v];
I overlap=MN(x.gt+1,y.gt)-MX(x.lt+1,y.lt)+1;
I area=(x.gt-x.lt+1)*(y.gt-y.lt+1);
DB w=S::clamp(DB(n*overlap)/area,0.,8.);
sum+=w;
sq+=w*w;
FO(I k=0;k<3;++k){I t=KY(u,v,k);
++cnt[k][t];
hit[k][t]+=w;
}}
DB mean=sum/(n*(n-1)),var=sq/(n*(n-1))-mean*mean;
DB HI=5.;
I kind=-1,cut=0;
FO(I k=0;k<3;++k){I d=0;
DB s=0;
FO(I t=200;t>0;--t){if(!cnt[k][t])NEXT;
d+=cnt[k][t];
s+=hit[k][t];
if(d>32*n)BRK;
if(d<n/2)NEXT;
DB z=(s-d*mean)/S::sqrt(d*MX(.01,var));
I gap=1;
while(gap<t&&!cnt[k][t-gap])++gap;
z*=1.+.025*MN(20,gap-1);
if(z>HI)HI=z,kind=k,cut=t;
}}
if(kind<0&&var<.01){I d=0;
FO(I t=100;t>0&&d<=2*n;--t){d+=cnt[0][t];
if(d>=n-1&&d<=2*n){kind=0;
cut=t;
BRK;
}}}
if(kind<0)RET;
if(HI>5&&HI<3*S::sqrt(n))TK=kind;
traceCut=cut;
I pins=0;
FO(A&x:a)pins+=x.lt==x.gt;
if(n>=280&&HI>6&&HI<3*S::sqrt(n)&&pins<=n/50)signal.assign(n*n,0);
VC<VC<I>>in(n),OC(n),live(n);
FU{FO(I j=UL-1;j<UR;++j)live[j].PB(u);
FV if(u!=v&&!fb[u*n+v]&&UL<VY&&UR+1>=VX&&KY(u,v,kind)>=cut){OC[u].PB(v);
in[v].PB(u);
if(!signal.EM)signal[u*n+v]=1;
}}
I RA=0;
FO(A&x:rawWindow)if(x.gt-x.lt<n-1)RA=MX(RA,(x.gt-x.lt+1)/2);
RA+=2+RA/25;
VI LO(n),highPos(n);
FU{A&x=rawWindow[u];
LO[u]=UL-1;
highPos[u]=UR-1;
if(x.gt-x.lt<n-1){LO[u]=MX(LO[u],x.gt-RA-1);
highPos[u]=MN(highPos[u],x.lt+RA-1);
}}
using MK=S::bitset<500>;
VC<MK>PF(n+1);
FJ PF[j+1]=PF[j],PF[j+1].set(j);
A UT=TM+MS(105);
A solve=[&](A&&self,VC<MK>d,I DP)->BL{I ls=n*n+1;
VI beforeOf(n,-1),afterOf(n,-1);
FO(I RN=0;RN<100;++RN){if(TM>=UT)RET false;
MK any,multi,FXD;
I TT=0,branch=-1,few=n+1;
FU{I k=d[u].CT();
if(!k)RET false;
TT+=k;
if(k==1){if((FXD&d[u]).any())RET false;
FXD|=d[u];
}
else if(k<few)branch=u,few=k;
multi|=any&d[u];
any|=d[u];
}
if(I(any.CT())!=n)RET false;
if(TT==n){VI p(n);
FU p[d[u]._Find_first()]=u;
EACH_UV if(d[u]._Find_first()>=d[v]._Find_first())RET false;
A c=ev(p);
if(c.ct>bg)RET false;
rc(c);
RET true;
}
if(ls==TT){if(DP>=36||TT>80*n)RET false;
FO(I j=d[branch]._Find_first();j<n;j=d[branch]._Find_next(j)){if(TM>=UT)RET false;
A TL=d;
TL[branch].reset().set(j);
if(self(self,S::move(TL),DP+1))RET true;
}
RET false;
}
ls=TT;
FU{if((d[u]&~multi).any()){d[u]&=~multi;
if(d[u].CT()>1)RET false;
}
if(d[u].CT()>1)d[u]&=~FXD;
}
for(int u:topo){I j=d[u]._Find_first();
if(j>=n)RET false;
NEXT_V d[v]&=~PF[j+1];
}
REV_I{I u=topo[i],j=UR-1;
while(j>=0&&!d[u][j])--j;
if(j<0)RET false;
PREV_V d[v]&=PF[j];
}
for(int u:topo){MK BF,AF;
BF.set(0);
AF.set(n-1);
I pred=-1,succ=-1;
A add=[](I&id,I u){id=id==-1?u:-2;
};
FO(I v:in[u])if(afterOf[v]<0||afterOf[v]==u){A t=d[v]<<1;
if((d[u]&t).any())add(pred,v),BF|=t;
}
FO(I v:OC[u])if(beforeOf[v]<0||beforeOf[v]==u){A t=d[v]>>1;
if((d[u]&t).any())add(succ,v),AF|=t;
}
d[u]&=BF&AF;
if(pred>=0&&!d[u][0]){d[pred]&=d[u]>>1;
if(afterOf[pred]<0)afterOf[pred]=u,ls=n*n+1;
}
if(succ>=0&&!d[u][n-1]){d[succ]&=d[u]<<1;
if(beforeOf[succ]<0)beforeOf[succ]=u,ls=n*n+1;
}}}
RET false;
};
I tails=0;
FO(A&RW:OC)tails+=RW.EM;
FO(I mode=0;mode<2&&tails<=1;++mode){VC<MK>d(n);
FU{d[u]=PF[UR]&~PF[UL-1];
if(!mode){if(LO[u]>highPos[u]){d[u].reset();
BRK;
}
d[u]&=PF[highPos[u]+1]&~PF[LO[u]];
}}
if(solve(solve,S::move(d),0))RET;
}};
decode();
A isStrong=[&](I u,I v){RET signal.EM?GU>45:signal[u*n+v]!=0;
};
VC<S::pair<I,I>>sg;
I ac=0,dense=0;
FO(I u=0;u<n&&dense<=8*n;++u){FV dense+=isStrong(u,v);
BL has=false;
FV if(isStrong(u,v)&&u!=v&&!fb[u*n+v]&&UL<VY&&UR+1>=VX){sg.EP(u,v);
has=true;
}
ac+=has;
}
I FXD=0,narrow=0;
FO(CR v:a){FXD+=v.lt==v.gt;
narrow+=v.gt-v.lt<=2;
}
CB pinned=FXD||narrow>n/25;
CB sparseMode=(m||!signal.EM||(pinned&&BC<=bg))&&ac*2>=n&&dense<=8*n;
CI PT=n+1;
VI code(PT*PT);
FU FV code[u*PT+v]=I(GU*1000+.5)*4096+I(RU*1000+.5);
ST Gap{LL OC,IP;
I RW,TG,LT,regret;
};
VI desired(n+1);
DB LR=riskScale;
I riskPrice=I(LR*16+.5);
VC<Gap>GP(n+1);
A rf=[&](C VI&p,I l,I r){I RW=(l?p[l-1]:n)*PT;
LL OC=GP[l].OC,IP=GP[l].IP;
FO(I i=l;i<=r;++i){I v=i<n?p[i]:n;
CI LT=code[RW+v],aim=i&&i<n?desired[p[i-1]]:0;
CI regret=aim?((aim>>12)-(LT>>12))*16-riskPrice*((aim&4095)-(LT&4095)):0;
GP[i]={OC,IP,RW,v,LT,regret};
if(i<r){ps[v]=i;
OC+=a[v].OC;
IP+=a[v].IP;
RW=v*PT;
}}};
if(BC>bg){CA UT=TM+MS(45);
VI lo(n),hi(n);
while(BC>bg&&TM<UT){A&p=BP;
rf(p,0,n);
FI{I u=p[i];
lo[i]=UL-1;
hi[i]=UR-1;
PREV_V lo[i]=MX(lo[i],ps[v]+1);
NEXT_V hi[i]=MN(hi[i],ps[v]-1);
}
LL bestChange=0;
I l=-1,r=-1;
FI{CR u=a[p[i]];
FO(I j=i+1;j<=hi[i];++j)if(lo[j]<=i){CR v=a[p[j]];
LL dc=v.OC*u.IP-u.OC*v.IP+(v.OC-u.OC)*(GP[j].IP-GP[i+1].IP)+(u.IP-v.IP)*(GP[j].OC-GP[i+1].OC);
if(dc<bestChange)bestChange=dc,l=i,r=j;
}}
if(l<0)BRK;
SW(p[l],p[r]);
rb=ev(p);
}}
U rg=22736231;
A dr=[&](U bound){rg^=rg<<13;
rg^=rg>>17;
rg^=rg<<5;
RET I((U64(rg)*bound)>>32);
};
DB logProb[8192];
FO(I i=0;i<8192;++i)logProb[i]=std::log((i+.5)/8192);
CD ib=1./bg;
DB wallPrice=0.;
A tryRotate=[&](rC&ca,I l,I MD,I r,Move change,DB cutoff)__attribute__((noinline)){CA[dC,dG,dE]=change;
CD oq=qs+ca.g;
CD nq=oq+dG;
CD pn=DB(dC)*ib+.002*dE;
I walls=0,released=0;
A pressure=[&](I u,I old,I ds){if(old<ds){walls+=ds+1>=UR&&old+1<UR;
released+=old-1<=UL&&ds-1>UL;
}
else{walls+=ds-1<=UL&&old-1>UL;
released+=old+1>=UR&&ds+1<UR;
}};
FO(I i=l;i<MD;++i){I u=CP[i];
if(i+1+r-MD>UR)RET;
if(wallPrice)pressure(u,i+1,i+1+r-MD);
if(MD-l<=r-MD)NEXT_V if(ps[v]>=MD&&ps[v]<r)RET;
}
FO(I j=MD;j<r;++j){I v=CP[j];
if(j+1-(MD-l)<VX)RET;
if(wallPrice)pressure(v,j+1,j+1-(MD-l));
if(MD-l>r-MD)FO(I u:prev[v])if(ps[u]>=l&&ps[u]<MD)RET;
}
CD delta=oq>0&&nq>0?std::log(nq/oq)-pn:ob(CC+dC,ca.g+dG,ca.e+dE)-ca.f;
if(CC<=bg&&delta<cutoff+wallPrice*MN(2,walls-released))RET;
ROT(CP.BE+l,CP.BE+MD,CP.BE+r);
rf(CP,l,r);
CC+=dC;
ca.g+=dG;
ca.e+=dE;
ca.f=oq>0&&nq>0?ca.f+delta:ob(CC,ca.g,ca.e);
rc(ca);
};
CB currents=n>=200&&!pinned&&m&&(m>=2*n||n>=250);
VI sale(n+1),bid(n+1);
I hole=-1;
constexpr DB forgive=.65/16000.;
A mb=[&](rC&ca,I l,I MD,I r,DB TP)__attribute__((always_inline)){CL dC=(GP[r].OC-GP[MD].OC)*(GP[MD].IP-GP[l].IP)-(GP[MD].OC-GP[l].OC)*(GP[r].IP-GP[MD].IP);
if(CC<=bg&&CC+dC>bg)RET;
CR x=GP[l];
CR y=GP[MD];
CR z=GP[r];
CI xy=code[x.RW+y.TG],yz=code[y.RW+z.TG],zx=code[z.RW+x.TG];
CI more=xy+yz+zx;
CI less=x.LT+y.LT+z.LT;
CD dG=((more>>12)-(less>>12))*.001;
CD dE=((more&4095)-(less&4095))*.001;
CD oq=qs+ca.g;
CD pr=DB(dC)*ib;
CD pn=pr+0.002*dE;
CD cutoff=TP*logProb[dr(8192)];
if(CC>bg){if(-pr<cutoff*.04)RET;
}
else if(oq>0&&dG<(pn+cutoff)*oq)RET;
tryRotate(ca,l,MD,r,{dC,dG,dE},cutoff);
};
CI fanout=MN(16,n-1);
ST Picks{U short ids[16],CT;
I ZS C{RET CT;
}
BL EM C{RET!CT;
}
I operator[](I x)C{RET ids[x];
}};
VC<Picks>lk(n),incoming(n);
A rankLinks=[&](DB fee){FO(A&RW:incoming)RW.CT=0;
VC<ARR<float,16>>bestIn(n);
VI lo(n),hi(n);
VD MT(n);
if(fee&&currents){FU lo[u]=UL-1,hi[u]=UR;
EACH_UV{lo[v]=MX(lo[v],ps[u]+1);
hi[u]=MN(hi[u],ps[v]);
}}
FU{VI RW;
FV if(u!=v&&!fb[u*n+v]&&UL<VY&&UR+1>=VX)RW.PB(v);
FO(I v:RW){MT[v]=GU-LR*RU;
if(fee){CR x=GP[ps[u]+1],&y=GP[ps[v]];
LL d=y.OC-x.OC,b=y.IP-x.IP;
if(!currents){MT[v]-=fee*MX(0LL,MN(a[v].OC*b-a[v].IP*d,UP*d-UO*b));
NEXT;
}
I i=ps[u]+1,j=ps[v];
LL cv=a[v].OC*b-a[v].IP*d,cu=UP*d-UO*b;
BL av=i<j?lo[v]<=i:hi[v]>=i,au=i<j?hi[u]>=j:lo[u]<=j;
MT[v]-=(6.*S::abs(i-j)/(S::abs(i-j)+5.))+fee*MX(0LL,av==au?MN(cv,cu):av?cv:cu);
if(!av&&!au)MT[v]-=15.;
}}
CI CT=MN(fanout,AI(RW.ZS));
PS(RW.BE,RW.BE+CT,RW.EN,[&](I x,I y){RET MT[x]>MT[y];});
lk[u].CT=CT;
S::copy_n(RW.BE,CT,lk[u].ids);
if(CT)desired[u]=code[u*PT+RW[0]];
if(fee&&currents)FO(I v:RW){A&p=incoming[v];
A&sr=bestIn[v];
I k=p.CT;
if(k==16){if(MT[v]<=sr[k-1])NEXT;
--k;
}
else++p.CT;
while(k&&MT[v]>sr[k-1]){p.ids[k]=p.ids[k-1];
sr[k]=sr[k-1];
--k;
}
p.ids[k]=u;
sr[k]=MT[v];
}}};
rankLinks(0);
ST Cell{DB sr[2];
U char PN[2];
};
VC<Cell>table;
VI cl(n),index(n),need(n);
A interleave=[&](C rC&BS,I wd){VI cn[2];
VL sums[2]={{0},{0}};
I side=refRng()&1,rm=0;
FO(I u:BS.p){if(!rm){rm=1+AI(refRng()%wd);
side^=1;
}--rm;
cl[u]=side;
index[u]=AI(cn[side].ZS)+1;
cn[side].PB(u);
sums[side].PB(sums[side].BA+UO);
}
FO(I u:BS.p){need[u]=0;
PREV_V if(cl[v]!=cl[u])need[u]=MX(need[u],index[v]);
}
CI rows=AI(cn[0].ZS)+1;
CI cols=AI(cn[1].ZS)+1;
table.RD(rows*cols);
CD sc=MX(1.0,qs+BS.g);
CB repair=BS.ct>bg;
A EG=[&](I u,I v){RET repair?0.0:GU/sc-0.002*RU;
};
CD ur=-1e90;
FO(I i=0;i<rows;++i){FO(I j=0;j<cols;++j){Cell&ds=table[i*cols+j];
ds.sr[0]=ds.sr[1]=ur;
CI PO=i+j;
if(!PO)NEXT;
CL sum=il+sums[0][i]+sums[1][j];
FO(I k=0;k<2;++k){I CT=k?j:i;
if(!CT)NEXT;
I u=cn[k][CT-1];
if(need[u]>PO-CT||PO<UL||PO>UR)NEXT;
CD pr=DB(UP*(sum-UO))/bg;
if(PO==1){ds.sr[k]=-pr;
ds.PN[k]=0;
NEXT;
}
I x=i-(k==0),y=j-(k==1);
C Cell&src=table[x*cols+y];
FO(I ls=0;ls<2;++ls){if(src.sr[ls]==ur)NEXT;
CI v=cn[ls][(ls?y:x)-1];
CD sr=src.sr[ls]+EG(v,u)-pr;
if(sr>ds.sr[k]){ds.sr[k]=sr;
ds.PN[k]=static_cast<U char>(ls);
}}}}}
FO(I end=0;end<2;++end){if(table.BA.sr[end]==ur)NEXT;
I i=rows-1,j=cols-1,k=end;
VI od(n);
FO(I t=n-1;t>=0;--t){I ls=table[i*cols+j].PN[k];
od[t]=k?cn[1][--j]:cn[0][--i];
k=ls;
}
rc(ev(od));
}};
CB og=m==0&&n>=128&&(dense>8*n||ac==0)&&BC<bg*.94&&S::all_of(a.BE,a.EN,[&](C Agent&x){RET x.lt==1&&x.gt==n;});
CB swapMode=S::count_if(a.BE,a.EN,[&](C Agent&x){RET x.gt-x.lt<n/2;})>n/6;
CB AN=S::count_if(a.BE,a.EN,[](C Agent&x){RET x.lt==x.gt;})>n/50;
A swapFixed=[&](rC&c,I l,I r,DB TP,I chosenLength=0){if(l==n||l==r)RET;
if(l>r)SW(l,r);
CI cap=MN({r-l,n-r,10});
I LN=1;
if(chosenLength)LN=chosenLength;
else if(dr(2)){CD sc=.002*(qs+c.g);
A strength=[&](I at){I u=c.p[at-1],v=c.p[at];
RET GU-sc*RU;
};
FO(;LN<cap;++LN){if(MX(strength(l+LN),strength(r+LN))<.91*c.g/(n-1))BRK;
if(!dr(5))BRK;
}}
else if(!dr(3))LN=1+dr(cap);
CI x=l+LN,y=r+LN;
CL b=GP[x].OC-GP[l].OC,d=GP[y].OC-GP[r].OC;
CL bp=GP[x].IP-GP[l].IP,dp=GP[y].IP-GP[r].IP;
CL dc=d*bp-b*dp+(d-b)*(GP[r].IP-GP[x].IP)+(bp-dp)*(GP[r].OC-GP[x].OC);
if(c.ct+dc>bg)RET;
A EG=[&](I i,I j){RET code[GP[i].RW+GP[j].TG];
};
I more=EG(l,r)+EG(x,y),less=GP[l].LT+GP[y].LT+GP[x].LT;
if(x==r)more+=EG(y,l);
else{more+=EG(y,x)+EG(r,l);
less+=GP[r].LT;
}
CD dg=((more>>12)-(less>>12))*.001;
CD de=((more&4095)-(less&4095))*.001;
CD q=qs+c.g,pn=dc*ib+.002*de;
CD lm=TP*logProb[dr(8192)];
if(q<=0||dg<=-q||dg<q*(pn+lm))RET;
DB delta=S::log1p(dg/q)-pn;
if(delta<lm)RET;
FO(I k=0;k<LN;++k){I u=c.p[l+k],v=c.p[r+k];
if(r+k+1>UR||l+k+1<VX)RET;
FO(I w:NT[u])if(ps[w]>=x&&ps[w]<y)RET;
FO(I w:prev[v])if(ps[w]>=l&&ps[w]<r)RET;
}
std::swap_ranges(c.p.BE+l,c.p.BE+x,c.p.BE+r);
rf(c.p,l,y);
c.ct+=dc;
c.g+=dg;
c.e+=de;
c.f+=delta;
rc(c);
};
A completeArc=[&](rC&c,I i,DB TP){I u=c.p[i];
if(lk[u].EM)RET;
CI j=ps[lk[u][dr(lk[u].ZS)]];
if(j==i+1)RET;
I lt=-1,split=0,gt=0;
DB bs=-1e100;
CD sc=qs+c.g;
CD riskPrice=.002*sc,costPrice=1000*sc*ib;
A tryCut=[&](I l,I m,I r){if(l>=m||m>=r)RET;
if(a[c.p[m-1]].gt<r||a[c.p[m]].lt>l+1)RET;
LL dc=(GP[r].OC-GP[m].OC)*(GP[m].IP-GP[l].IP)-(GP[m].OC-GP[l].OC)*(GP[r].IP-GP[m].IP);
if(c.ct+dc>bg)RET;
CR x=GP[l];
CR y=GP[m];
CR z=GP[r];
CI more=code[x.RW+y.TG]+code[y.RW+z.TG]+code[z.RW+x.TG];
CI less=x.LT+y.LT+z.LT;
DB KY=((more>>12)-(less>>12))-riskPrice*((more&4095)-(less&4095))-costPrice*dc;
if(KY>bs)bs=KY,lt=l,split=m,gt=r;
};
if(i<j){if(a[c.p[j]].lt<=i+2){FO(I z=j+1;z<=MN(n,j+3);++z){if(a[c.p[z-1]].lt>z-(j-i-1))BRK;
tryCut(i+1,j,z);
}}
if(UR>=j){FO(I z=i;z>=MX(0,i-2);--z){if(a[c.p[z]].gt<z+j-i)BRK;
tryCut(z,i+1,j);
}}}
else{FO(I k=1;k<=MN(i-j,3);++k){tryCut(j,j+k,i+1);
if(i+1-k>j+3)tryCut(j,i+1-k,i+1);
}}
I v=c.p[j];
if(lt>=0)mb(c,lt,split,gt,TP);
if(swapMode&&ps[u]==i&&ps[v]==j&&i+1<n&&VX<=i+2&&i+2<=VY&&a[c.p[i+1]].lt<=j+1&&j+1<=a[c.p[i+1]].gt)swapFixed(c,i+1,j,TP);
};
A proposeLink=[&](rC&ca,I i,DB TP,U BT){CR RW=lk[CP[i]];
if(RW.EM)RET;
CI j=ps[RW[AN?dr(RW.ZS):I((BT&255)*RW.ZS>>8)]];
if(j==i+1)RET;
CI LN=AN?(dr(3)?1:2+dr(6)):MX(1,I(((BT>>8)&255)*18>>8)-10);
CB FW=AN?dr(2):(BT&65536);
if(j>i){if(FW)mb(ca,i+1,j,MN(n,j+LN),TP);
else mb(ca,MX(0,i+1-LN),i+1,j,TP);
}
else{CI size=MN(LN,i-j);
mb(ca,j,FW?j+size:i+1-size,i+1,TP);
}};
A chase=[&](rC&c,I i,DB TP,U BT,I focus){BL back=focus>=0&&(!(BT>>31))&&!incoming[c.p[i+1]].EM;
I source=c.p[i+back];
CR RW=back?incoming[source]:lk[source];
if(RW.EM)RET;
I PK=BT&255;
if(BT&(1u<<17))PK=PK*PK>>8;
I TG=RW[PK*RW.ZS>>8];
if(BT&(1u<<18)){I w=RW[((BT>>19)&255)*RW.ZS>>8];
A PR=[&](I h){I j=ps[h]+back;
if(j==i+1)RET-10000000;
I added=back?code[h*PT+source]:code[source*PT+h],LT=GP[j].LT;
RET((added>>12)-(LT>>12))*16-riskPrice*((added&4095)-(LT&4095));
};
if(PR(w)>PR(TG))TG=w;
}
I u=back?TG:source,v=back?source:TG;
if(back)i=ps[u];
I x=i+1,y=ps[v];
if(x==y)RET;
CR lt=GP[x];
CR gt=GP[y];
CL d=gt.OC-lt.OC,b=gt.IP-lt.IP;
CD ql=qs+c.g;
CI xy=code[lt.RW+gt.TG];
A va=[&](I EG){RET(EG>>12)*16-riskPrice*(EG&4095);
};
A worth=[&](I cut,I EG,I to){RET cut&&to<n?va(EG)-sale[c.p[cut-1]]-bid[to]:2000000;
};
CI benefit=worth(x,xy,gt.TG);
CI prior=focus<0?0:worth(focus,GP[focus].LT,GP[focus].TG);
A aT=[&](I l,I MD,I r,I z)__attribute__((always_inline)){if(focus<0||ql<=0){mb(c,l,MD,r,TP);
RET;
}
CR end=GP[z];
LL dc=(end.OC-gt.OC)*b-(end.IP-gt.IP)*d;
if(c.ct+dc>bg)RET;
I yz=code[gt.RW+end.TG],zx=code[end.RW+lt.TG];
I more=xy+yz+zx,less=lt.LT+gt.LT+end.LT;
DB dg=((more>>12)-(less>>12))*.001;
DB de=((more&4095)-(less&4095))*.001;
DB lm=TP*logProb[dr(8192)];
I v1=worth(y,yz,end.TG),v2=worth(z,zx,lt.TG);
I WK=MN({benefit,v1,v2}),debt=WK-prior;
if(dg<(dc*ib+.002*de+lm)*ql+debt*forgive)RET;
I old=c.p[l];
tryRotate(c,l,MD,r,{dc,dg,de},lm+debt*forgive/ql);
if(c.p[l]!=old){I u=l==x?benefit:l==y?v1:v2;
I v=MD==x?benefit:MD==y?v1:v2;
hole=c.p[(WK==u?l:WK==v?r:l+r-MD)-1];
}};
if(focus>=0){U seed=BT*2654435761U;
FO(I t=0;t<2;++t){BL pull=(t&1);
if(pull?x==n:y==0)NEXT;
CR other=pull?incoming[c.p[x]]:lk[c.p[y-1]];
I size=other.ZS;
if(!size)NEXT;
I z=ps[other[(seed>>24)*size>>8]]+pull;
seed=seed*1664525U+1013904223;
if(z==x||z==y)NEXT;
if(x<y?z>x&&z<y:z<y||z>x)NEXT;
I l=MN({x,y,z}),r=MX({x,y,z}),m=x+y+z-l-r;
if(MN(m-l,r-m)>7||a[c.p[m-1]].gt<r||a[c.p[m]].lt>l+1)NEXT;
aT(l,m,r,z);
if(ps[u]!=i||ps[v]!=y)RET;
}}
I k=2+I(((BT>>8)&255)*3>>8);
if(x<y){if(VX<=x+1){aT(x,y,y+1,y+1);
if(ps[v]!=y)RET;
if(y+k<=n)aT(x,y,y+k,y+k);
if(ps[v]!=y)RET;
}
if(UR>=y){aT(i,x,y,i);
if(ps[u]!=i)RET;
if(x>=k)aT(x-k,x,y,x-k);
if(ps[u]!=i)RET;
}}
else{aT(y,y+1,x,y+1);
if(ps[u]!=i)RET;
if(x-y>2)aT(y,x-1,x,x-1);
if(ps[u]!=i)RET;
if(y+k<x-1){aT(y,y+k,x,y+k);
if(ps[u]!=i)RET;
if(x-k!=y+k)aT(y,x-k,x,x-k);
if(ps[u]!=i)RET;
}}
if(swapMode&&x<n&&VX<=x+1&&x+1<=VY&&a[c.p[x]].lt<=y+1&&y+1<=a[c.p[x]].gt)swapFixed(c,x,y,TP);
};
CI nearFixed=S::count_if(a.BE,a.EN,[](C Agent&x){RET x.gt-x.lt<=8;});
[&](){if(n<100||(!AN&&nearFixed*12<n))RET;
CA UT=TM+MS(260);
using V=VI;
using D=VD;
VC<V>to(n),back(n),slots(n);
V FXD(n,-1);
if(TK<0)RET;
A support=[&](I u,I v){RET I(TK==0?GU:(TK==1?0:GU)+100*(1-RU))>=traceCut;
};
I CT=0,holes=0;
FU{if(UL==UR)FXD[UL-1]=u;
FV if(u!=v&&support(u,v)&&!fb[u*n+v]&&UL<VY&&VX<=UR+1){to[u].PB(v);
back[v].PB(u);
if(++CT>16*n)RET;
}}
FU holes+=to[u].EM+back[u].EM;
if(holes*20>n)RET;
I solved=0;
FO(I j=1;j<n;++j){I u=BP[j-1],v=BP[j];
solved+=support(u,v);
}
if(BC<=bg&&solved*100>=99*(n-1))RET;
I rad=0;
FO(A&x:rawWindow)if(x.gt-x.lt<n-1)rad=MX(rad,(x.gt-x.lt+1)/2);
rad+=1+rad/30;
D prob(n*n),UN(n,1),f(n*n),b(n*n),PF(n*n),prior(n*n,1);
FU UN[u]=S::pow(DB(UR-UL+1),-0.6);
FJ FU if(UL<=j+1&&j+1<=UR&&(FXD[j]<0||u==FXD[j])){slots[j].PB(u);
A&x=rawWindow[u];
if(x.gt-x.lt<n-1&&(x.gt-rad>j+1||x.lt+rad<j+1))prior[j*n+u]=.001;
if(x.gt-x.lt>=2&&((x.lt>1&&j+1==x.lt)||(x.gt<n&&j+1==x.gt)))prior[j*n+u]*=.02;
prob[j*n+u]=UN[u]*prior[j*n+u];
}
FO(I iter=0;iter<64&&TM<UT;++iter){DB WK=.0001/(1+iter);
FO(I rev=0;rev<2;++rev){CR graph=rev?to:back;
D&z=rev?b:f;
FK{I j=rev?n-1-k:k,t=j*n,h=t+(rev?n:-n);
DB sum=0;
EACH_SLOT{DB x=WK;
if(k)FO(I v:graph[u])x+=z[h+v];
sum+=z[t+u]=x*prob[t+u];
}
EACH_SLOT z[t+u]/=sum;
}}
V due(n+1),deg=iD,PA;
FO(A&u:a)++due[u.gt];
D mass(n);
FJ{I t=j*n;
DB sum=0;
EACH_SLOT sum+=f[t+u]=f[t+u]*b[t+u]/prob[t+u];
EACH_SLOT mass[u]+=f[t+u]/=sum;
std::copy(mass.BE,mass.EN,PF.BE+t);
if(I(PA.ZS)!=j)NEXT;
I lm=n,x=-1,s=0;
FO(I k=j+1;k<=n;++k)if((s+=due[k])==k-j){lm=k;
BRK;
}
DB HI=-1;
EACH_SLOT if(!deg[u]&&UR<=lm){DB sr=f[t+u];
if(j&&iter%3){I v=PA.BA;
sr*=support(v,u)?20:1;
}
if(sr>HI)HI=sr,x=u;
}
if(x<0)NEXT;
PA.PB(x);
--due[a[x].gt];
deg[x]=-1;
FO(I v:NT[x])--deg[v];
}
if(I(PA.ZS)==n)rc(ev(PA));
FU UN[u]=S::clamp(UN[u]/S::sqrt(mass[u]+1e-8),1e-5,1e5);
FJ EACH_SLOT{DB likelihood=1;
PREV_V likelihood*=PF[(j-1)*n+v]/mass[v];
NEXT_V likelihood*=1-PF[j*n+v]/mass[v];
prob[j*n+u]=prior[j*n+u]*UN[u]*S::sqrt(MX(1e-10,likelihood))*S::pow(1./MX(.001,1-f[j*n+u]/mass[u]),0.65);
}}}();
CB useBand=AN||(m>=n&&dense>8*n);
CB useSeam=!og;
CB across=AN||pinned||nearFixed*12>=n;
CI seamSlice=AN?800:sparseMode?760:2680;
CA bandEnd=start+MS(4320);
A dd=bandEnd-MS(AN?440:useBand?440:0);
CB light=n>=128&&(dense>8*n||!ac)&&!AN&&m*2<=n&&BC<bg*.98&&S::count_if(a.BE,a.EN,[&](C Agent&x){RET x.gt-x.lt<.65*n;})<=n/3;
CA sa=start+MS(og?210:light?1080:sparseMode?(AN?2410:2790):AN?2370:useSeam?(n>=280&&nearFixed*12>=n?520:920):2870);
if(sparseMode){CI pairs=AI(sg.ZS);
FO(I i=0;i<pairs;++i){CA[u,v]=sg[i];
DB va=GU-riskScale*RU;
if(va>70)sg.EP(u,v);
if(va>80)sg.EP(u,v);
if(va>85)sg.EP(u,v);
}
U st=16704889;
A PK=[&](I lm){st^=st<<13;
st^=st>>17;
st^=st<<5;
RET I((U64(st)*lm)>>32);
};
FO(I run=0;TM<sa;++run){rC cur=rb;
rf(cur.p,0,n);
A LK=[&](I b){RET b&&b<n&&isStrong(cur.p[b-1],cur.p[b]);
};
A head=[&](I b){while(LK(b))--b;
RET b;
};
A TA=[&](I b){while(LK(b))++b;
RET b;
};
A switchEnd=[&](I i,I j,BL backward,DB TP){if(i==j)RET;
if(backward)--i,--j;
if(i<0||i==n||j<0||j==n)RET;
CR a1=a[cur.p[i]];
CR a2=a[cur.p[j]];
if(a1.lt>j+1||a1.gt<j+1||a2.lt>i+1||a2.gt<i+1)RET;
I LN=1;
if(PK(5)){CI cap=MN(S::abs(i-j),backward?MN(i,j)+1:n-MX(i,j));
if(backward){while(LN<cap&&(LK(i+1-LN)||LK(j+1-LN)))++LN;
i-=LN-1;
j-=LN-1;
}
else{while(LN<cap&&(LK(i+LN)||LK(j+LN)))++LN;
}}
swapFixed(cur,i,j,1.3*TP,LN);
};
CD upper=run?(run%3==1?.12:run%3==2?.19:.24):.36;
FO(I phase=0;phase<100&&TM<sa;++phase){CD TP=upper*S::pow((run?.021:.006)/upper,phase/99.)/n;
FO(I it=0;it<(run?58:24)*n;++it){if(PK(4)){CA[u,v]=sg[PK(sg.ZS)];
CI x=ps[u]+1,y=ps[v];
if(x==y)NEXT;
if(pinned&&cur.ct<=bg&&PK(3)){switchEnd(x,y,PK(2),TP);
NEXT;
}
if(x<y){if(PK(2)){I z=PK(4)?TA(y+1):MN(n,y+1+PK(5));
mb(cur,x,y,z,TP);
}
else{I z=PK(4)?head(x-1):MX(0,x-1-PK(5));
mb(cur,z,x,y,TP);
}}
else{I z=PK(2)?TA(y+1):head(x-1);
if(z<=y||z>=x||!PK(4))z=y+1+PK(x-y-1);
mb(cur,y,z,x,TP);
}}
else{I i=PK(n);
I j=PK(3)?S::clamp(i+PK(51)-25,0,n-1):PK(n);
if(i>j)SW(i,j);
if(i==j)NEXT;
if(pinned&&cur.ct<=bg&&PK(5)){switchEnd(i,j,PK(2),TP);
NEXT;
}
I l=head(i),r=TA(j+1);
I MD=PK(2)?TA(i+1):head(j);
if(l<MD&&MD<r)mb(cur,l,MD,r,TP);
}}}}}
A selectCut=[&](U64 BT){I i=I((BT&65535)*n>>16);
I k=I(((BT>>16)&65535)*n>>16);
RET((BT>>56)>=85)&(GP[k+1].regret>GP[i+1].regret)?k:i;
};
U64 SM=0x61af29d813c710d5ULL;
A word=[&](){SM^=SM>>12;
SM^=SM<<25;
SM^=SM>>27;
RET SM*0x2545F4914F6CDD1DULL;
};
CB evolve=useBand&&!AN&&n>=100;
VC<rC>PL;
VI mateNext(n);
A markEdges=[&](C rC&c){FO(I i=1;i<n;++i)mateNext[c.p[i-1]]=c.p[i];
mateNext[c.p.BA]=-1;
};
A distinct=[&](C rC&c){I need=MX(3,n/12);
FO(I i=1;i<n;++i)if(mateNext[c.p[i-1]]!=c.p[i]&&!--need)RET true;
RET false;
};
A offer=[&](C rC&c){if(c.ct>bg)RET;
markEdges(c);
A it=PL.BE;
while(it!=PL.EN&&it->f>=c.f){if(!distinct(*it))RET;
++it;
}
it=PL.insert(it,c);
PL.erase(S::remove_if(it+1,PL.EN,[&](CR x){RET!distinct(x);}),PL.EN);
if(PL.ZS>8)PL.POB;
};
A partner=[&](C rC&champion)->I{markEdges(champion);
I id[8],CT=0;
FO(I i=0;i<I(PL.ZS);++i)if(distinct(PL[i]))id[CT++]=i;
RET CT?id[MN(dr(CT),dr(CT))]:-1;
};
CA guidedStart=start+MS(160);
FO(I run=0;TM<sa;++run){CB RDY=currents&&BC<=bg?run>0:TM>=guidedStart;
if(RDY){FO(I z=0;z<3&&TM<sa;++z)interleave(rb,2+z*3);
}
rC ca=(!currents||BC>bg)&&run%(RDY?9:4)==3?rt[dr(rt.ZS)]:rb;
rf(CP,0,n);
if(!AN&&RDY&&CC<=bg&&m&&(currents||run%3==1)){LR=.002*(qs+ca.g);
riskPrice=I(LR*16+.5);
rankLinks((CC>=.99*bg?3.:1.)*(qs+ca.g)*ib);
if(currents)FU{A UN=[&](I i,I j){I v=code[i*PT+j];
RET MX(0,(v>>12)*16-riskPrice*(v&4095));
};
I top=MN(2,lk[u].ZS-1),k=MN(2,incoming[u].ZS-1);
sale[u]=top<0?0:UN(u,lk[u][top])/2;
bid[u]=k<0?0:UN(incoming[u][k],u)/2;
}
rf(CP,0,n);
}
CB volley=m&&(m>=2*n||n>=250);
CI batch=(AN?62:volley?150:96)*n+420;
CD initialTemp=RDY&&((currents&&BC<=bg)||run%9!=3)?(currents&&run>=2?.06:run%3?.105:.164):(run%2?0.16:0.28);
FO(I phase=0;phase<100&&TM<sa;++phase){CD TP=initialTemp*S::pow(RDY?(currents?.115:.145):.032,phase/99.)/n*(RDY&&currents?.84:1.);
wallPrice=(currents&&RDY&&m>=2*n)?(.75)*TP:0.;
FO(I it=0;it<batch;++it){if((AN||nearFixed*12>=n)&&CC<=bg&&dr(4)){I i=dr(n),j;
if(RDY&&dr(2)&&!lk[CP[i]].EM){CR RW=lk[CP[i]];
j=ps[RW[dr(RW.ZS)]];
if(dr(2))++i;
else if(--j<0)NEXT;
if(i==n)NEXT;
}
else{j=dr(4)?i+dr(61)-30:dr(n);
if(j<0||j>=n)NEXT;
}
CR u=a[CP[i]];
CR v=a[CP[j]];
if(u.lt<=j+1&&u.gt>=j+1&&v.lt<=i+1&&v.gt>=i+1)swapFixed(ca,i,j,TP);
NEXT;
}
if(AN){if(RDY&&dr(2)){I i=dr(n);
if(dr(3)){A regret=[&](I j){I u=CP[j];
if(j+1==n||lk[u].EM)RET 0.;
CR x=arcs[u*n+lk[u][0]];
CR y=arcs[u*n+CP[j+1]];
RET x.gn-y.gn-.002*(qs+ca.g)*(x.rk-y.rk);
};
I k=dr(n);
if(regret(k)>regret(i))i=k;
}
if(CC<=bg&&!dr(3))completeArc(ca,i,TP);
else proposeLink(ca,i,TP,0);
}
else{I LN=1;
if(!dr(3))LN+=dr(8);
I gap=1+dr(MN(n-LN,!dr(3)?n:24));
I l=dr(n-LN-gap+1);
mb(ca,l,l+(dr(2)?LN:gap),l+LN+gap,TP);
}
NEXT;
}
if(RDY&&(it&8)){A BT=word();
I cut=selectCut(BT);
if(volley){I focus=-1;
if(currents&&CC<=bg){if(hole>=0&&(BT&31)&&ps[hole]+1<n)cut=ps[hole];
else hole=-1;
if(cut+1<n)focus=cut+1;
}
chase(ca,cut,TP,U(BT>>32),focus);
it+=2;
}
else if(CC<=bg&&it%3==0)completeArc(ca,cut,TP);
else proposeLink(ca,cut,TP,U(BT>>32));
NEXT;
}
CA BT=word();
CI ll=MX(1,I((BT&255)*24>>8)-15);
CI CT=MN(8,batch-it);
CI SP=n-ll-CT+1;
CI RA=(BT&0xff00)<0x5500?SP:MN(SP,25-CT);
CI gap=1+I(((BT>>16)&65535)*RA>>16);
CI l=I(((BT>>32)&65535)*(SP-gap+1)>>16);
I r=l+ll+gap;
if(BT>>63){FO(I k=0;k<CT;++k)mb(ca,l,l+ll,r+k,TP);
}
else{r+=CT-1;
FO(I k=0;k<CT;++k)mb(ca,l+k,r-ll,r,TP);
}
it+=CT-1;
}}
if(evolve){offer(ca);
offer(rb);
}}
CA finish=sa+MS(200);
CI sd=n+1;
VL OC(sd),IP(sd);
VI cross(sd*sd),leftSlack(n),rs(n);
VD join(sd*sd);
A polish=[&](){CR p=BP;
FI ps[p[i]]=i;
CD sc=MX(1e-12,qs+rb.g);
CD UN=sc/bg;
FI{CI u=p[i];
OC[i+1]=OC[i]+UO;
IP[i+1]=IP[i]+UP;
leftSlack[i]=i+1-UL;
rs[i]=UR-i-1;
FJ join[(i+1)*sd+j]=gn[u][p[j]]-0.002*sc*rk[u][p[j]];
}
std::fill(cross.BE,cross.EN,n);
FO(CR[u,v]:edges){I x=ps[u],y=ps[v];
FO(I cut=x+1;cut<=y;++cut){I&first=cross[cut*sd+x];
first=MN(first,y);
}}
FO(I cut=1;cut<n;++cut){I*RW=cross.data()+cut*sd;
FO(I x=cut-2;x>=0;--x)RW[x]=MN(RW[x],RW[x+1]);
}
ST Choice{I l,MD,r,end;
};
VC<Choice>choice(sd+1);
VD dp(sd+1);
FO(I l=0;l+1<n;++l){if((l&7)==0&&TM>=finish)RET false;
dp[l+1]=MX(dp[l+1],dp[l]);
I bRight=n;
CD*rowL=join.data()+l*sd;
FO(I MD=l+1;MD<n;++MD){CI lm=cross[MD*sd+l];
bRight=MN(bRight,rs[MD-1]);
if(!bRight)BRK;
CL bOut=OC[MD]-OC[l],bPin=IP[MD]-IP[l];
CD*rowM=join.data()+MD*sd;
CD partial=dp[l]-rowL[l]-rowM[MD];
I cLeft=n,cRight=n;
FO(I r=MD+1;r<=MN(lm,MD+bRight);++r){cLeft=MN(cLeft,leftSlack[r-1]);
cRight=MN(cRight,rs[r-1]);
CL cOut=OC[r]-OC[MD],cPin=IP[r]-IP[MD];
CL bc=cOut*bPin-bOut*cPin;
CD*rowR=join.data()+r*sd;
CD BS=partial-rowR[r]+rowR[l]-UN*bc;
if(cLeft>=MD-l&&BC+bc<=bg){CD va=BS+rowL[MD]+rowM[r];
if(va>dp[r+1]+1e-9){dp[r+1]=va;
choice[r+1]={l,MD,r,r};
}}
if(MD-l>6){if(cLeft<MD-l)BRK;
NEXT;
}
CI maxEnd=MN({lm,cross[r*sd+MD],MD+bRight,r+6,r+MD-l+cRight});
FO(I t=r+1;t<=maxEnd;++t){if(leftSlack[t-1]<r-l)BRK;
if(MD-l-(t-r)>cLeft)NEXT;
CL extra=(OC[t]-OC[r])*(bPin+cPin)-(IP[t]-IP[r])*(bOut+cOut);
if(BC+bc+extra>bg)NEXT;
CD*rowT=join.data()+t*sd;
CD va=BS+rowL[r]+rowM[t]+rowT[MD]-rowT[t]-UN*extra;
if(va>dp[t+1]+1e-9){dp[t+1]=va;
choice[t+1]={l,MD,r,t};
}}}}}
FO(I i=n;i<=n+1;++i)dp[i]=MX(dp[i],dp[i-1]);
if(dp[n+1]<=1e-9)RET false;
VI TL=p;
FO(I at=n+1;at>0;){if(dp[at]<=dp[at-1]){--at;
NEXT;
}
CA[l,MD,r,t]=choice[at];
A ds=TL.BE+l;
ds=std::copy(p.BE+r,p.BE+t,ds);
ds=std::copy(p.BE+MD,p.BE+r,ds);
std::copy(p.BE+l,p.BE+MD,ds);
at=l;
}
A improved=ev(TL);
if(improved.ct>bg||improved.f<=rb.f+1e-12)RET false;
rc(improved);
RET true;
};
while(BC<=bg&&TM<finish&&polish()){}
CB flow=n>=64&&m<=n&&(dense>8*n||!ac)&&!AN&&BC<bg*.98&&S::count_if(a.BE,a.EN,[&](C Agent&x){RET x.gt-x.lt<n*.65;})<=n/3;
VD jp;
if(og||flow){VI so(n),RK(n);
FI so[i]=i;
std::sort(so.BE,so.EN,[&](I u,I v){RET UO*a[v].IP<a[v].OC*UP;});
VL sumOut(n+1),sumPin(n+1);
FI{I u=so[i];
RK[u]=i;
sumOut[i+1]=sumOut[i]+UO;
sumPin[i+1]=sumPin[i]+UP;
}
A lift=[&](I u,I k){RET UP*(sumOut[k]-sumOut[RK[u]])-UO*(sumPin[k]-sumPin[RK[u]]);
};
jp.RD(n*n);
FU FV{CL LG=UO+a[v].OC,pr=UP+a[v].IP;
I k=S::lower_bound(so.BE,so.EN,LG,[&](I w,LL TT){RET a[w].OC*pr<TT*a[w].IP;})-so.BE;
CA extra=MX(0LL,UO*a[v].IP-a[v].OC*UP);
jp[u*n+v]=(lift(u,k)+lift(v,k)+extra)*ib;
}}
if(flow&&!og){CR p=BP;
rf(p,0,n);
VI lo(n),hi(n);
VL floor(n),shift(n*(n+1));
FU{lo[u]=UL-1;
hi[u]=UR;
PREV_V lo[u]=MX(lo[u],ps[v]+1);
NEXT_V hi[u]=MN(hi[u],ps[v]);
floor[u]=S::numeric_limits<LL>::max();
FO(I t=lo[u];t<=hi[u];++t){LL c=UP*GP[t].OC-UO*GP[t].IP;
shift[u*(n+1)+t]=c;
floor[u]=MN(floor[u],c);
}}
FI FO(I j=0;j<i;++j){LL c=S::numeric_limits<LL>::max();
I first=MX(lo[i],lo[j]),ls=MN(hi[i],hi[j]);
FO(I t=first;t<=ls;++t)c=MN(c,shift[i*(n+1)+t]+shift[j*(n+1)+t]);
DB v=first>ls?100./MX(1.,qs+rb.g):(c-floor[i]-floor[j])*ib;
jp[i*n+j]=jp[j*n+i]=v;
}}
VD PTL(n+1),RW(n+1),col(n+1);
A auction=[&](){CI k=n+1;
CD sc=MX(1.,qs+rb.g);
VD pr(k),PR(k*k);
FI FJ PR[i*k+j]=gn[i][j]-sc*(.002*rk[i][j]+4*jp[i*n+j]);
FO(I i=0;i<k;++i)PR[i*k+i]=-1e30;
VI ds(k),owner(k),cl(k),PA;
I bids=0;
FO(DB eps:{2.,.5,.125}){std::fill(owner.BE,owner.EN,-1);
FO(I i=0;i<k;++i){I x=i;
while(x>=0){if(++bids>100000)RET;
I t=-1;
DB hi=-1e60,lo=-1e60;
FO(I j=0;j<k;++j){DB VA=PR[x*k+j]-pr[j];
if(VA>hi)lo=hi,hi=VA,t=j;
else if(VA>lo)lo=VA;
}
pr[t]+=hi-lo+eps;
PTL[x]=hi;
ds[x]=t;
SW(x,owner[t]);
}}}
col=pr;
FO(I i=0;i<k;++i)RW[i]=PR[i*k+ds[i]]-pr[ds[i]];
if(!og)RET;
FO(;;){std::fill(cl.BE,cl.EN,-1);
I CT=0;
FO(I i=0;i<k;++i)if(cl[i]<0){FO(I j=i;cl[j]<0;j=ds[j])cl[j]=CT;
++CT;
}
if(CT==1)BRK;
I x=0,y=0;
DB bs=-1e90;
FO(I i=0;i<k;++i)FO(I j=0;j<i;++j)if(cl[i]!=cl[j]){DB VA=PR[i*k+ds[j]]+PR[j*k+ds[i]]-PR[i*k+ds[i]]-PR[j*k+ds[j]];
if(VA>bs)bs=VA,x=i,y=j;
}
SW(ds[x],ds[y]);
}
FO(I i=ds[n];i!=n;i=ds[i])PA.PB(i);
rc(ev(PA));
};
if(og||flow)auction();
CB canChain=flow&&n>=128&&m*8<=n;
if(flow){CA pairEnd=MN(dd-MS(useSeam?seamSlice:0),start+MS(canChain?890:og?3400:light?3330:3830));
constexpr I K=9,F=11;
ST Ring{I v[K],LN;
DB w,KY;
};
VC<Ring>loops[K+1];
CI k=n+1;
VI ds(k),AF(k),PA(n),id(k),deg(k);
VB us(k);
VC<ARR<I,F>>lists(k);
VD w(k*k),KY(k*k),dual(k);
I so[2*K],od[2*K];
rC walk=rb,ca;
FO(I sweep=0;TM<pairEnd;++sweep){if(sweep%20==0)walk=rb;
CR p=walk.p;
CD sc=MX(1.,qs+walk.g);
CD UN=sc*ib;
CD pn=dr(5)?dr(8)*(og?1.2:.26):0.;
CD factor=dr(4)?.25+.18*dr(5):0.;
CI SP=MN(n,16+dr(1<<(5+dr(4))));
CI L=dr(9)?dr(n-SP+1):dr(2)?0:n-SP,R=L+SP;
rf(p,0,n);
A arc=[&](I x,I y){RET!x||y==n?0.:gn[p[x-1]][p[y]]-.002*sc*rk[p[x-1]][p[y]];
};
A tax=[&](I x,I y){RET!x||y==n?0.:pn*sc*jp[p[x-1]*n+p[y]];
};
for(int x=L;x<=R;++x){I u=x?p[x-1]:n,v=x<n?p[x]:n;
DB pr=(RW[u]-col[v])*factor;
dual[x]=.5*(arc(x,x)-tax(x,x)-pr);
}
CD distance[]={.0,.02,.06,.15,.32};
CD slope=distance[dr(5)];
for(int x=L;x<=R;++x){DB d0=arc(x,x),t0=tax(x,x);
I zc=0;
for(int y=L;y<=R;++y){DB z=arc(x,y)-d0;
w[x*k+y]=z;
DB RK=z+t0-tax(x,y)+dual[x]-dual[y]-slope*S::abs(x-y);
if(x==y||x==y+1||(x&&y<n&&fb[p[x-1]*n+p[y]]))RK=-1e60;
KY[x*k+y]=RK;
if(RK>-55.)id[zc++]=y;
}
deg[x]=MN(F,zc);
PS(id.BE,id.BE+deg[x],id.BE+zc,[&](I a,I b){RET KY[x*k+a]>KY[x*k+b];});
S::copy_n(id.BE,deg[x],lists[x].BE);
}
CD warm=sweep%20<6?2.+dr(4)*2.:0.;
DB bs=-warm;
I updated=0;
A joinRings=[&](C Ring&a1,C Ring&b1){I LN=0;
DB sum=a1.w+b1.w;
if(sum<bs-40.)RET;
FO(C Ring*c:{&a1,&b1})FO(I i=0;i<c->LN;++i){I x=c->v[i],j=LN++;
while(j&&so[j-1]>x)so[j]=so[j-1],--j;
if(j&&so[j-1]==x)RET;
so[j]=x;
ds[x]=c->v[i+1==c->LN?0:i+1];
}
FO(I i=1;i<LN;++i)AF[so[i-1]]=so[i];
I x=so[0],PO=x;
LL cx=GP[x].OC,dc=0;
FO(I i=0;i<LN-1;++i){I l=ds[x];
if(l==so[LN-1])RET;
od[i]=l;
x=AF[l];
if(!og&&(a[p[l]].lt>PO+1||a[p[l]].gt<=PO))RET;
dc+=(cx-GP[l].OC)*(GP[x].IP-GP[l].IP);
cx+=GP[x].OC-GP[l].OC;
PO+=x-l;
}
if(walk.ct+dc>bg||sum-UN*dc<=bs+1e-7)RET;
PA=p;
A OC=PA.BE+so[0];
FO(I i=0;i<LN-1;++i)OC=std::copy(p.BE+od[i],p.BE+AF[od[i]],OC);
if(!og){FO(I i=so[0];i<so[LN-1];++i)if(a[PA[i]].lt>i+1||a[PA[i]].gt<=i)RET;
}
A cur=ev(PA);
DB real=(cur.f-walk.f)*sc;
if(real<=bs+1e-7||cur.ct>bg)RET;
EACH_UV if(ps[u]>=ps[v])RET;
bs=real;
updated=b1.LN?2:1;
ca=S::move(cur);
};
CI DP=5+dr(5);
CD slack=7.+dr(9)*3.;
I visits=0;
Ring t{};
FO(A&group:loops)group.CLR;
A extend=[&](A&&self,I LN,DB sr,DB RK)->void{I x=t.v[LN-1],y=t.v[0];
if(LN>=2){t.KY=RK+KY[x*k+y];
t.w=sr+w[x*k+y];
t.LN=LN;
if(t.KY>-slack&&t.w>-37.){loops[LN].PB(t);
if(LN&1)joinRings(t,Ring{});
}}
if(LN>=DP||LN>=K||++visits>32000)RET;
I cap=MN(deg[x],LN<3?F:LN<5?5:3);
FO(I j=0;j<cap;++j){I z=lists[x][j];
if(z<=y||us[z])NEXT;
DB add=RK+KY[x*k+z];
if(add<-slack)BRK;
t.v[LN]=z;
us[z]=1;
self(self,LN+1,sr+w[x*k+z],add);
us[z]=0;
}};
FO(I x=L;x<R;++x){t.v[0]=x;
extend(extend,1,0.,0.);
if(visits>32000||bs>5.)BRK;
}
I CT=15+dr(28);
FO(A&group:loops)if(I(group.ZS)>CT){NE(group.BE,group.BE+CT,group.EN,[](C Ring&u,C Ring&v){RET u.KY>v.KY;});
group.RD(CT);
}
FO(I i=2;i<=DP;++i)FO(I j=i;j<=DP;j+=2)FO(CR x:loops[i])FO(CR y:loops[j]){if(i==j&&x.v[0]>=y.v[0])NEXT;
if(x.KY+y.KY<bs-slack)NEXT;
joinRings(x,y);
}
if(updated&&ca.f>rb.f-35./sc){walk=S::move(ca);
rc(walk);
}}}
if(canChain){CA UT=MN(dd-MS(useSeam?seamSlice:0),start+MS(4300));
constexpr I F=18;
CI k=n+1;
CD sc=MX(1.,qs+rb.g),UN=sc*ib;
VC<float>MT(k*k),weight(k);
VC<ARR<I,F>>bs(4*k);
VI keys(k),PO(k);
FO(I u=0;u<k;++u)FO(I v=0;v<k;++v){DB g=u==n||v==n?0.:GU-.002*sc*RU;
MT[u*k+v]=g-RW[u]-col[v];
}
FO(I t=0;t<4;++t){FO(I x=0;x<k;++x){FO(I y=0;y<k;++y){I u=(t&1)?y:x,v=(t&1)?x:y;
DB fee=(t<2||u==n||v==n)?0.:4.*sc*jp[u*n+v];
weight[y]=u==v?-1e9:MT[u*k+v]-fee;
keys[y]=y;
}
PS(keys.BE,keys.BE+F,keys.EN,[&](I i,I j){RET weight[i]>weight[j];});
S::copy_n(keys.BE,F,bs[t*k+x].BE);
}}
ST Path{VI p;
DB sr;
LL ct;
I gap;
};
ST Step{I id,l,m,r,gap;
LL ct;
DB sr,KY;
BL operator<(C Step&s)C{RET KY>s.KY;
}};
VC<Path>FR,back;
VC<Step>NT;
VL OC(k),IP(k);
VC<float>LT(k);
VD mark(k*k);
VI seen(k*k,-1);
rC cU=rb;
I stale=0;
I cooldown=0,hops=0;
VC<S::pair<I,float>>locked;
VB masked(k*k);
FO(I turn=0;TM<UT;++turn){BL rev=turn&1;
I cap=3+dr(11),DP=8+dr(14),fan=6+dr(F-5);
DB delay=.86+.03*dr(6);
DB rent=dr(4)?1.:.45+dr(12)*.14;
A&p=cU.p;
A end=[&](CR p,I i){RET i==n?n:p[i];
};
A src=[&](CR p,I i){RET i?p[i-1]:n;
};
A EG=[&](I x,I y){RET rev?MT[y*k+x]:MT[x*k+y];
};
BL kick=og&&stale>=23;
if(!og)cU=rb;
else if(kick){if(cU.f<rb.f-75./sc||++hops==6)cU=rb,hops=0;
I take=1+dr(3);
FO(I i=0;i<take;++i){I cut=1+dr(n-1);
I id=src(p,cut)*k+end(p,cut);
if(masked[id])NEXT;
locked.PB({id,MT[id]});
masked[id]=1;
MT[id]-=42;
}
cooldown=9+dr(9);
stale=0;
}
DB BF=rb.f;
FR.RD(1);
FR[0]={p,0.,cU.ct,0};
LL frontRoot=cU.ct;
if(rev)S::reverse(FR[0].p.BE,FR[0].p.EN);
CR q=FR[0].p;
I RO=dr(k);
if(!locked.EM){I u=locked[dr(locked.ZS)].first;
RO=S::find(q.BE,q.EN,rev?u/k:u%k)-q.BE;
}
else FO(I i=0;i<4;++i){I z=dr(k);
if(EG(src(q,z),end(q,z))<EG(src(q,RO),end(q,RO)))RO=z;
}
FR[0].gap=RO;
DB peak=0.;
I origin=src(q,RO)*k+end(q,RO);
mark[origin]=-delay*EG(src(q,RO),end(q,RO));
seen[origin]=turn;
BL pivot=dr(5);
FO(I h=0;h<DP&&!FR.EM;++h){NT.CLR;
I offset=k*(rev+2*dr(2));
FO(I id=0;id<I(FR.ZS);++id){CR s=FR[id];
CR a1=s.p;
I x=s.gap,from=src(a1,x),to=end(a1,x);
FI{I v=a1[i];
PO[v]=i;
OC[i+1]=OC[i]+(rev?a[v].IP:a[v].OC);
IP[i+1]=IP[i]+(rev?a[v].OC:a[v].IP);
LT[i]=EG(src(a1,i),v);
}
PO[n]=n;
LT[n]=EG(a1[n-1],n);
FO(I b=0;b<fan;++b){I v=bs[offset+from][b],y=PO[v];
if(y==x)NEXT;
I MD=src(a1,y);
DB PF=s.sr+EG(from,v)-LT[x]-LT[y];
I cap2=fan+(pivot?fan:(fan+1)/2);
FO(I c=0;c<cap2+5;++c){I z;
if(c<fan)z=PO[bs[offset+MD][c]];
else if(c<cap2){I u=bs[offset+(rev?-k:k)+to][c-fan];
z=u==n?0:PO[u]+1;
}
else{I d=c-cap2;
z=d<2?x+2*d-1:y+2*d-5;
if(z<0||z>n)NEXT;
}
I w=end(a1,z);
if(z==x||z==y)NEXT;
I l,m,r,SL;
if(x<y&&y<z)l=x,m=y,r=z,SL=x+z-y;
else if(y<z&&z<x)l=y,m=z,r=x,SL=x;
else if(z<x&&x<y)l=z,m=x,r=y,SL=z;
else NEXT;
LL dc=(OC[r]-OC[m])*(IP[m]-IP[l])-(OC[m]-OC[l])*(IP[r]-IP[m]);
I ls=src(a1,z);
DB WK=EG(ls,to);
DB sr=PF+EG(MD,w)+WK-LT[z]-UN*dc;
I open=ls*k+to;
if(pivot){DB a1=EG(from,v),a2=EG(MD,w);
if(a1<WK){WK=a1;
open=from*k+v;
SL=x==l?l:x==m?r:l+r-m;
}
if(a2<WK){WK=a2;
open=MD*k+w;
SL=y==l?l:y==m?r:l+r-m;
}}
DB KY=sr-delay*WK-UN*(rent-1.)*(s.ct+dc-frontRoot);
LL ct=s.ct+dc;
if(ct<=bg&&sr>peak+1.e-6){A od=a1;
ROT(od.BE+l,od.BE+m,od.BE+r);
if(rev)S::reverse(od.BE,od.EN);
A TL=ev(od);
BL ok=TL.ct<=bg;
if(!og){FO(I u=0;u<n&&ok;++u)ok=UL<=ps[u]+1&&UR>ps[u];
EACH_UV if(ps[u]>=ps[v]){ok=false;
BRK;
}}
if(ok)peak=sr,rc(TL),cU=S::move(TL);
}
if((seen[open]==turn&&KY<=mark[open]+1.e-6)||(I(NT.ZS)==cap&&KY<=NT.FR().KY))NEXT;
seen[open]=turn;
mark[open]=KY;
if(I(NT.ZS)==cap){std::pop_heap(NT.BE,NT.EN);
NT.POB;
}
NT.PB({id,l,m,r,SL,ct,sr,KY});
PH(NT.BE,NT.EN);
}}}
back.RD(NT.ZS);
FO(I i=0;i<I(NT.ZS);++i){A&c=NT[i];
A&x=back[i];
x.p=FR[c.id].p;
x.sr=c.sr;
x.ct=c.ct;
x.gap=c.gap;
ROT(x.p.BE+c.l,x.p.BE+c.m,x.p.BE+c.r);
}
back.swap(FR);
if(peak>4.||TM>=UT)BRK;
}
if(BF<rb.f-1.e-12)stale=hops=0;
else if(!cooldown)++stale;
if(cooldown&&--cooldown==0){FO(A[id,v]:locked)MT[id]=v,masked[id]=0;
locked.CLR;
}}}
BL extendSeam=false;
if(useSeam&&useBand&&!AN&&n>200){I rich=0;
FO(I i=0;i<16*n;++i)rich+=arcs[i].gn>45;
extendSeam=rich>=4*n;
}
if(extendSeam)dd=bandEnd;
if(useSeam&&BC<=bg&&TM<dd){CI PT=n+1;
CD sc=MX(1.,qs+rb.g);
VC<float>VA(PT*PT,(rb.g-.002*sc*rb.e)/(n-1));
FU FV VA[u*PT+v]=GU-.002*sc*RU;
VC<float>sell(PT,-1.e6),buy(PT,-1.e6);
FO(I u=0;u<=n;++u)FO(I v=0;v<=n;++v)if(u!=v){if(u<n&&v<n&&(UL>=VY||UR+1<VX||fb[u*n+v]))NEXT;
sell[u]=MX(sell[u],VA[u*PT+v]);
buy[v]=MX(buy[v],VA[u*PT+v]);
}
FO(I u=0;u<=n;++u)FO(I v=0;v<=n;++v)VA[u*PT+v]-=.46f*(sell[u]+buy[v]);
A tip=[&](C VI&p,I j){RET j==n?n:p[j];
};
A src=[&](C VI&p,I j){RET j?p[j-1]:n;
};
A EG=[&](C VI&p,I j){RET VA[src(p,j)*PT+tip(p,j)];
};
ST State{VI p;
ARR<U short,500>place;
LL ct;
DB sr;
I SL,scar;
};
ST Branch{DB KY,sr;
LL ct;
I from,l,m,r,SL;
BL operator<(C Branch&x)C{RET KY>x.KY;
}};
ST Cut{LL OC,IP;
I u,v,FW,back;
DB LT;
};
VC<Cut>w(n+1);
VI TC(PT*PT,-1);
VD height(PT*PT);
VC<State>FR(53),ly(53);
VC<Branch>HP;
rC route=rb;
CA clean=VA;
I reset=0,plateau=0;
FO(I RN=0;TM<dd;++RN){if(!(RN%100)||route.f<rb.f-36./sc)route=rb;
if(RN%100==0||(reset&&reset<=RN)){VA=clean;
reset=0;
}
if(plateau>=7&&RN>=10){plateau=0;
reset=RN+21;
FO(I i=0;i<14;++i){I a=1+dr(n-1);
FO(I h=0;h<7;++h){I b=1+dr(n-1);
A fee=[&](I x){I u=src(route.p,x)*PT+tip(route.p,x);
RET 2*clean[u]-VA[u];
};
if(fee(b)<fee(a))a=b;
}
VA[src(route.p,a)*PT+tip(route.p,a)]-=8.f;
}}++plateau;
CI wd=28+dr(26),repeat=65+dr(63);
CD delay=1.-.005*dr(6);
I RO=1+dr(n-1);
FO(I i=0;i<3;++i){I j=1+dr(n-1);
if(EG(route.p,j)<EG(route.p,RO))RO=j;
}
I CT=1;
FR[0].p=route.p;
FR[0].ct=route.ct;
FR[0].sr=0.;
FR[0].SL=RO;
FR[0].scar=-1;
FI FR[0].place[route.p[i]]=i;
DB peak=1.e-6;
I original=src(route.p,RO)*PT+tip(route.p,RO);
TC[original]=RN;
height[original]=0.;
FO(I DP=0;DP<repeat&&CT&&TM<dd;++DP){HP.CLR;
DB cutoff=-1.e100;
CI freeSlot=DP%2;
FO(I id=0;id<CT;++id){CR s=FR[id];
CR p=s.p;
CI SL=s.SL,hole=s.scar;
DB dormant=hole<0?0.:MN(0.,DB(EG(p,hole)));
I L=MX(SL-26-dr(36),0);
I R=MN(SL+26+dr(36),n);
if(!freeSlot){if(dr(2))L=MX(0,L-108);
else R=MN(n,R+108);
}
CR ps=s.place;
LL sumO=0,sumP=0;
FO(I i=L;i<=R;++i){I u=src(p,i),v=tip(p,i);
w[i]={sumO,sumP,u*PT,v,n,n,VA[u*PT+v]};
if(i<R){sumO+=a[v].OC;
sumP+=a[v].IP;
w[i].back=i+1-VX;
w[i].FW=VY-i-1;
}}
A accept=[&](I l,I m,I r,I focus,I WK,DB KY,DB sr,LL dc){if(TC[WK]==RN&&height[WK]>=sr-1.e-6&&sr<=peak)RET;
TC[WK]=RN;
height[WK]=sr;
if(sr>peak){peak=sr;
A od=p;
ROT(od.BE+l,od.BE+m,od.BE+r);
plateau=0;
route=ev(od);
rc(route);
}
if((I)HP.ZS==wd){if(KY<=HP[0].KY)RET;
std::pop_heap(HP.BE,HP.EN);
HP.POB;
}
HP.PB({KY,sr,s.ct+dc,id,l,m,r,focus});
PH(HP.BE,HP.EN);
if((I)HP.ZS==wd)cutoff=HP[0].KY;
};
A slip=[&](I l,I r,I d){A&x=w[l];
A&y=w[l+d];
A&z=w[r];
A&a1=w[r+d];
CA bo=y.OC-x.OC,bp=y.IP-x.IP,fo=a1.OC-z.OC,fp=a1.IP-z.IP;
LL dc=(fo-bo)*(z.IP-x.IP)+(bp-fp)*(z.OC-x.OC);
if(s.ct+dc>bg)RET;
CD t0=VA[x.u+z.v],t1=VA[a1.u+y.v],t2=VA[z.u+x.v],t3=VA[y.u+a1.v];
DB sum=t0+t1+t2+t3;
DB first=MN(t0,t1),other=MN(t2,t3),LO=MN(first,other);
DB second=MN(MX(first,other),MN(MX(t0,t1),MX(t2,t3)));
DB sr=s.sr+sum-x.LT-y.LT-z.LT-a1.LT-dc*sc*ib;
if(hole!=l&&hole!=l+d&&hole!=r&&hole!=r+d)second=MN(dormant,second);
DB KY=sr-delay*LO+.04*(sum-4*LO)-0.5*MN(0.,second+20);
if(KY<=cutoff&&sr<=peak)RET;
I focus,WK;
if(t0==LO)focus=l,WK=x.u+z.v;
else if(t1==LO)focus=l+d,WK=a1.u+y.v;
else if(t2==LO)focus=r,WK=z.u+x.v;
else focus=r+d,WK=y.u+a1.v;
if(TC[WK]==RN&&height[WK]>=sr-1.e-6&&sr<=peak)RET;
FO(I i=0;i<d;++i){FO(I v:NT[p[l+i]])if(U(ps[v]-l-d)<U(r-l))RET;
FO(I v:prev[p[r+i]])if(U(ps[v]-l)<U(r-l))RET;
}
if(sr>peak){peak=sr;
A od=p;
std::swap_ranges(od.BE+l,od.BE+l+d,od.BE+r);
plateau=0;
route=ev(od);
rc(route);
}
if((I)HP.ZS==wd){if(KY<=HP[0].KY)RET;
std::pop_heap(HP.BE,HP.EN);
HP.POB;
}
TC[WK]=RN;
height[WK]=sr;
HP.PB({KY,sr,s.ct+dc,id,l,-d,r,focus});
PH(HP.BE,HP.EN);
if((I)HP.ZS==wd)cutoff=HP[0].KY;
};
if(across||!(RN%8)){U char events[502]={};
I lo=n,hi=0;
FO(I t=0;t<6;++t){I d=t/2+1,offset=t%2?d:0,i=SL-offset;
if(i<L||i+d>R)NEXT;
I from=L,to=R-d;
FO(I j=i;j<i+d;++j){from=MX(from,i-w[j].back);
to=MN(to,i+w[j].FW);
FO(I u:prev[p[j]])if(ps[u]<i)from=MX(from,ps[u]+1);
FO(I u:NT[p[j]])if(ps[u]>=i+d)to=MN(to,ps[u]-d);
}
if(from+d>=i&&i+d>=to)NEXT;
lo=MN(lo,from+offset);
hi=MX(hi,to+offset);
events[from+offset]|=1<<t;
events[to+offset+1]|=1<<t;
}
I ac=0;
FO(I j=lo;j<=hi;++j){ac^=events[j];
I distance=S::abs(SL-j);
if(distance<2)NEXT;
FO(I mk=ac;mk;mk&=mk-1){I t=__builtin_ctz(U(mk));
I d=t/2+1;
if(d>=distance)BRK;
I offset=t%2?d:0,b=j-offset;
BL ok=true;
if(j<SL){FO(I s=0;s<d;++s)if(w[b+s].FW<distance)ok=false;
if(ok)slip(b,SL-offset,d);
}
else{FO(I s=0;s<d;++s)if(w[b+s].back<distance)ok=false;
if(ok)slip(SL-offset,b,d);
}}}}
A expand=[&](I a0,I b0,I bound,BL reverse=false)__attribute__((always_inline)){I jump=b0-a0;
if(jump>12)bound=reverse?MX(bound,a0-12):MN(bound,b0+12);
I at=reverse?a0-1:b0+1;
if(reverse?at<bound:at>bound)RET;
CR x=w[a0];
CR y=w[b0];
CL do1=y.OC-x.OC,dp1=y.IP-x.IP;
CD xy=VA[x.u+y.v],BS=s.sr+xy-x.LT-y.LT;
CD UN=sc*ib;
DB pn=hole==a0||hole==b0?0.:dormant;
FO(;reverse?at>=bound:at<=bound;at+=reverse?-1:1){if(reverse?w[at].FW<jump:w[at-1].back<jump)BRK;
CR z=w[at];
LL dc=(z.OC-y.OC)*dp1-(z.IP-y.IP)*do1;
if(s.ct+dc>bg)NEXT;
CD yz=VA[y.u+z.v],zx=VA[z.u+x.v];
DB small=MN(yz,zx),large=MX(yz,zx);
DB LO=MN(xy,small);
DB sr=BS+yz+zx-z.LT-dc*UN;
DB second=MN(large,MX(xy,small));
if(hole!=at)second=MN(pn,second);
DB KY=sr-delay*LO+.04*(xy+yz+zx-3*LO)-0.5*MN(0.,second+20);
if(KY<=cutoff&&sr<=peak)NEXT;
I l=reverse?at:a0,m=reverse?a0:b0,r=reverse?b0:at;
I WK,focus;
if(reverse){if(zx==LO)WK=z.u+x.v,focus=l;
else if(xy==LO)WK=x.u+y.v,focus=r;
else WK=y.u+z.v,focus=l+r-m;
}
else{if(xy==LO)WK=x.u+y.v,focus=l;
else if(yz==LO)WK=y.u+z.v,focus=r;
else WK=z.u+x.v,focus=l+r-m;
}
accept(l,m,r,focus,WK,KY,sr,dc);
}};
BL us[501]={};
I lm=R,room=n;
FO(I m=SL+1;m<R;++m){room=MN(room,w[m-1].FW);
if(!room)BRK;
FO(I u:NT[p[m-1]]){us[ps[u]]=true;
lm=MN(lm,I(ps[u]));
}
if(lm<m)FO(lm=m;lm<R&&!us[lm];++lm){}
expand(SL,m,MN(lm,m+room));
}
U distance=R-SL;
FO(I l=SL-1;l>=L;--l){distance=MN(distance,U(w[l].FW));
FO(I u:NT[p[l]])distance=MN(distance,U(ps[u]-SL));
if(!distance)BRK;
expand(l,SL,SL+distance);
}
I free=n;
lm=L-1;
FO(I m=SL-1;m>L;--m){free=MN(free,w[m].back);
if(!free)BRK;
FO(I u:prev[p[m]]){us[ps[u]]=true;
lm=MX(lm,I(ps[u]));
}
if(lm>=m)FO(lm=m-1;lm>=L&&!us[lm];--lm){}
expand(m,SL,MX(lm+1,m-free),true);
}}
CT=HP.ZS;
FO(I i=0;i<(I)HP.ZS;++i){A&b=HP[i];
A&child=ly[i];
child.p=FR[b.from].p;
child.ct=b.ct;
child.sr=b.sr;
child.SL=b.SL;
child.place=FR[b.from].place;
if(b.m<0){FO(I i=0;i<-b.m;++i){SW(child.p[b.l+i],child.p[b.r+i]);
child.place[child.p[b.l+i]]=b.l+i;
child.place[child.p[b.r+i]]=b.r+i;
}}
else{ROT(child.p.BE+b.l,child.p.BE+b.m,child.p.BE+b.r);
FO(I i=b.l;i<b.r;++i)child.place[child.p[i]]=i;
}
I h=FR[b.from].scar;
if(h<0||h==b.l||h==b.r)h=-1;
else if(b.m>0){if(h==b.m)h=-1;
else if(b.l<h&&h<b.r)h+=h<b.m?b.r-b.m:b.l-b.m;
}
else{if(h==b.l-b.m||h==b.r-b.m)h=-1;
else if(b.l<h&&h<b.l-b.m)h+=b.r-b.l;
else if(b.r<h&&h<b.r-b.m)h+=b.l-b.r;
}
child.scar=h;
A remember=[&](I q){if(q!=b.SL&&(child.scar<0||EG(child.p,q)<EG(child.p,child.scar)))child.scar=q;
};
remember(b.l);
remember(b.r);
if(b.m<0){remember(b.l-b.m);
remember(b.r-b.m);
}
else remember(b.l+b.r-b.m);
if(EG(child.p,child.scar)<-20&&EG(child.p,child.scar)<EG(child.p,b.SL))SW(child.SL,child.scar);
}
ly.swap(FR);
if(peak>1.e-5&&DP>=3)BRK;
}}}
if(AN&&BC<=bg&&TM<bandEnd){A gateCycle=[&](rC BS,A UT,I wd,I DP,I fan,DB slack,DB pr,I shortest){CI sd=n+1;
CD sc=MX(1.,qs+BS.g),UN=sc/bg;
VD w(sd*sd);
VL O(sd),P(sd),PTL(sd);
VI LO(n),HI(n),RG(n,-1),domain;
A arc=[&](I i,I j){RET w[i*sd+j];
};
FU{FV w[u*sd+v]=GU-.002*sc*RU;
}
ST Patch{I lt,gt,BF,AF,hole,KY;
LL LG,rate;
DB FXD;
};
I cap=MN(7,wd);
VC<VC<Patch>>PL(n);
ST Choice{float sr=-1e30f;
I patch=-1;
};
VC<Choice>matrix(n*n);
VC<VC<I>>rows(n);
VI previous(n,-1),dirty(n),roots;
VI taboo(n,-1),expires(n,-1),moved;
I stalls=0;
FO(I step=0;step<84&&TM<UT;++step){CR p=BS.p;
FI{I u=p[i];
ps[u]=i;
O[i+1]=O[i]+UO;
P[i+1]=P[i]+UP;
PTL[u]=O[i]*UP-P[i+1]*UO;
}
FO(I u:p){LO[u]=UL-1;
HI[u]=UR-1;
PREV_V LO[u]=MX(LO[u],ps[v]+1);
NEXT_V HI[u]=MN(HI[u],ps[v]-1);
}
domain.CLR;
roots.CLR;
A member=[&](I l,I KY,I j){RET p[l+((KY>>(j*3))&7)];
};
FO(I l=0;l<n;){if(TM>=UT)RET;
if(a[p[l]].lt==a[p[l]].gt){++l;
NEXT;
}
I r=l;
while(r<n&&r-l<cap&&a[p[r]].lt!=a[p[r]].gt)++r;
BL changed=!std::equal(p.BE+l,p.BE+r,previous.BE+l);
FO(I i=l;i<r;++i){I u=p[i];
domain.PB(u);
dirty[u]=changed;
RG[u]=l;
if(changed)PL[u].CLR;
}
if(!changed){l=r+1;
NEXT;
}
I d=r-l,od[8],seen[8][8][8]={};
DB baseline=0;
LL original=0;
I prevNode=l?p[l-1]:n,nextNode=r<n?p[r]:n;
FO(I j=0;j<d;++j){od[j]=j;
I u=p[l+j];
baseline+=arc(j?p[l+j-1]:prevNode,u);
original+=(O[l+j]-O[l])*UP;
}
baseline+=arc(p[r-1],nextNode);
do{I KY=0,wrong=0,BF=prevNode;
LL sum=0,dc=-original;
DB va=-baseline;
FO(I j=0;j<d;++j){KY|=od[j]<<(3*j);
I u=p[l+od[j]];
if(LO[u]>l+j||HI[u]<l+j)++wrong;
va+=arc(BF,u);
BF=u;
dc+=sum*UP;
sum+=UO;
}
if(wrong>1)NEXT;
va+=arc(BF,nextNode)-UN*pr*dc;
LL LG=0,rate=0;
FO(I j=0;j<d;++j){I u=p[l+od[j]];
rate+=UP;
if(!wrong||LO[u]>l+j||HI[u]<l+j){I b=j?p[l+od[j-1]]:prevNode,e=j+1==d?nextNode:p[l+od[j+1]];
DB f=va-arc(b,u)-arc(u,e);
A&opts=PL[u];
I&known=seen[od[j]][j?od[j-1]:d][j+1==d?d:od[j+1]];
if(!known){opts.PB({l,r,b,e,l+j,KY,LG,rate,f});
known=I(opts.ZS);
}
else if(f>opts[known-1].FXD)opts[known-1]={l,r,b,e,l+j,KY,LG,rate,f};
}
LG+=UO;
}}
while(S::next_permutation(od,od+d));
l=r+1;
}
FO(I u:domain){if(TM>=UT)RET;
A&RW=rows[u];
RW.CLR;
A CH=matrix.data()+u*n;
FO(I v:domain){A&c=CH[v];
if(RG[u]==RG[v]||RG[v]>HI[u]||RG[v]+cap-1<LO[u]){c={};
NEXT;
}
if(dirty[u]||dirty[v]){c={};
LL dx=UO-a[v].OC,dy=UP-a[v].IP;
FO(I h=0;h<I(PL[v].ZS);++h){CR b=PL[v][h];
if(b.hole<LO[u]||b.hole>HI[u])NEXT;
LL dc=dy*(O[b.lt]+b.LG)-dx*(P[b.lt]+b.rate)-PTL[u]+PTL[v];
DB VA=b.FXD+arc(b.BF,u)+arc(u,b.AF)-pr*UN*dc;
if(VA>c.sr)c={float(VA),h};
}}
if(c.patch>=0)RW.PB(v);
}
I take=MN(fan,I(RW.ZS));
PS(RW.BE,RW.BE+take,RW.EN,[&](I i,I j){RET CH[i].sr>CH[j].sr;});
RW.RD(take);
if(take&&CH[RW[0]].sr>-slack)roots.PB(u);
}
I PA[9],ticks=0;
DB bs=-12;
rC KR;
VB us(n);
A close=[&](I k,DB MT){if(MT<bs-3.)RET;
A TL=p;
FO(I i=0;i<k;++i){I u=PA[i],v=PA[(i+1)%k];
CR b=PL[v][matrix[u*n+v].patch];
FO(I x=b.lt;x<b.gt;++x)TL[x]=x==b.hole?u:member(b.lt,b.KY,x-b.lt);
}
A c=ev(TL);
if(c.ct>bg||c.f<=BS.f+bs/sc+1e-12)RET;
if(c.f<=rb.f+1e-12){FO(I j=0;j<k;++j){I u=PA[j],v=PA[(j+1)%k];
if(expires[u]>=step&&taboo[u]==RG[v])RET;
}}
FI if(ps[i]+1<a[i].lt||ps[i]+1>a[i].gt)RET;
EACH_UV if(ps[u]>=ps[v])RET;
KR=c;
moved.assign(PA,PA+k);
bs=(c.f-BS.f)*sc;
};
BL timed=false;
A extend=[&](A&&self,I LN,DB MT)->void{if(!(++ticks&127)&&TM>=UT){timed=true;
RET;
}
I u=PA[LN-1];
A RW=matrix.data()+u*n;
if(LN>=shortest&&RW[PA[0]].patch>=0)close(LN,MT+RW[PA[0]].sr);
if(LN>=DP||LN>=7)RET;
FO(I v:rows[u]){if(us[RG[v]])NEXT;
DB TT=MT+RW[v].sr;
if(TT<-slack||timed)BRK;
us[RG[v]]=1;
PA[LN]=v;
self(self,LN+1,TT);
us[RG[v]]=0;
}};
FO(I u:roots){if(timed)BRK;
PA[0]=u;
us[RG[u]]=1;
extend(extend,1,0.);
us[RG[u]]=0;
}
if(KR.p.EM)BRK;
if(KR.f>rb.f+1e-12){rc(KR);
stalls=0;
}
else if(++stalls>=14||KR.f<rb.f-35./sc)BRK;
FO(I u:moved){taboo[u]=RG[u];
expires[u]=step+4;
}
previous=p;
BS=KR;
}};
CA ringStop=MN(bandEnd,TM+MS(200));
gateCycle(rb,ringStop,6,6,10,5.,1.,2);
}
if(useBand&&!extendSeam&&BC<=bg){using MK=U LL;
constexpr I D=37,beam=40;
ST State{MK rem;
I TA,from,PO;
LL OC,IP;
DB va;
};
VC<State>SG[D];
VI who(n),mark(n+1),SL(8192),us(8192);
VC<MK>ac(n+1),expired(n+1);
I epoch=0;
VI donor(n,-1);
FO(I turn=1;TM<bandEnd;++turn){CB rev=dr(2);
A p=BP;
if(rev)S::reverse(p.BE,p.EN);
CD sc=MX(1.,qs+rb.g),UN=.5*sc*ib;
CI k=MN(n,D-1);
I SP=MN(n,k+dr(k*(1<<dr(3))));
I L=dr(n-SP+1),R=L+SP;
A EG=[&](I i,I j){if(!i||j==n)RET 0.;
I u=p[i-1],v=p[j];
if(rev)SW(u,v);
RET GU-.002*sc*RU;
};
I b[D]={L};
b[k]=R;
I FC=1;
if(evolve&&dr(100)<70){I id=partner(rb);
if(id>=0){CR q=PL[id].p;
if(rev){donor[q.FR()]=-1;
FO(I i=1;i<n;++i)donor[q[i]]=q[i-1];
}
else{donor[q.BA]=-1;
FO(I i=1;i<n;++i)donor[q[i-1]]=q[i];
}
FO(I i=L;i<R;++i)ps[p[i]]=i;
VC<S::pair<DB,I>>CH;
FO(I x=L+1;x<R;++x){I v=donor[p[x-1]];
if(v<0)NEXT;
I y=ps[v];
if(y<=L||y>=R||p[y]!=v||x==y)NEXT;
DB va=EG(x,y)-.5*(EG(x,x)+EG(y,y))+.01*dr(600);
CH.EP(-va,x);
}
I CT=MN(13,I(CH.ZS));
PS(CH.BE,CH.BE+CT,CH.EN);
FO(I j=0;j<CT&&FC+2<k;++j){I x=CH[j].second,y=ps[donor[p[x-1]]];
FO(I z:{x,y})if(mark[z]!=turn)b[FC++]=z,mark[z]=turn;
if(!dr(3)){I z=dr(2)?x-1-dr(5):y+1+dr(5);
if(z>L&&z<R&&mark[z]!=turn)b[FC++]=z,mark[z]=turn;
}}}}
FO(I t=FC;t<k;++t){I x=-1;
FO(I c=0;c<4;++c){I y=1+L+dr(SP-1);
if(mark[y]!=turn&&(x<0||EG(y,y)<EG(x,x)))x=y;
}
if(x<0){do x=1+L+dr(SP-1);
while(mark[x]==turn);
}
mark[x]=turn;
b[t]=x;
}
std::sort(b+1,b+k);
I lo[D]={},hi[D],wd[D]={};
MK need[D]={};
LL OC[D]={},IP[D]={},po[D]={},pp[D]={};
FI ps[p[i]]=i;
FO(I x=0;x<k;++x){hi[x]=R;
wd[x]=b[x+1]-b[x];
FO(I i=b[x];i<b[x+1];++i){I u=p[i];
who[u]=x;
lo[x]=MX(lo[x],(rev?n-UR:UL-1)-i+b[x]);
hi[x]=MN(hi[x],(rev?n-UL:UR-1)-i+b[x]);
OC[x]+=UO;
IP[x]+=UP;
FO(I v:(rev?NT[u]:prev[u]))if(ps[v]>=L&&who[v]!=x)need[x]|=1ull<<who[v];
}
if(rev)SW(OC[x],IP[x]);
po[x+1]=po[x]+OC[x];
pp[x+1]=pp[x]+IP[x];
}
FO(I i=L;i<=R;++i)ac[i]=expired[i]=0;
FO(I x=0;x<k;++x){FO(MK r=need[x];r;r&=r-1){I y=__builtin_ctzll(r);
lo[x]=MX(lo[x],lo[y]+wd[y]);
}}
FO(I x=k-1;x>=0;--x){FO(MK r=need[x];r;r&=r-1){I y=__builtin_ctzll(r);
hi[y]=MN(hi[y],hi[x]-wd[y]);
}
ac[MX(L,lo[x])]|=1ull<<x;
if(hi[x]<R)expired[hi[x]+1]|=1ull<<x;
}
FO(I i=L+1;i<=R;++i){expired[i]|=expired[i-1];
ac[i]=(ac[i]|ac[i-1])&~expired[i];
}
DB s[D][D],BG[D][D];
MK allow[D]={};
FO(I i=0;i<=k;++i){I lt=i==k?L:b[i+1];
FO(I j=0;j<=k;++j){s[i][j]=EG(lt,b[j])-.5*EG(lt,lt)-.5*EG(b[j],b[j]);
if(s[i][j]>=-30.)allow[i]|=1ull<<j;
BG[i][j]=.1*MX(-60.,s[i][j]);
}}
SG[0]={{(1ull<<k)-1,k,0,L,0,0,0.}};
FO(I t=0;t<k;++t){A&q=SG[t+1];
q.CLR;
++epoch;
FO(I j=0;j<I(SG[t].ZS);++j){CR h=SG[t][j];
MK opt=h.rem&ac[h.PO];
if(k-t>8)opt&=allow[h.TA]|(-h.rem&h.rem);
FO(MK r=opt;r;r&=r-1){I x=__builtin_ctzll(r),at=h.PO+wd[x];
if((need[x]&h.rem)||(expired[at]&h.rem&~(1ull<<x)))NEXT;
DB v=h.va+s[h.TA][x]-UN*((h.OC-po[x])*IP[x]-(h.IP-pp[x])*OC[x]);
I first=__builtin_ctzll(h.rem);
if(t+1==k)v+=s[x][k]-BG[h.TA][x]-BG[x][k];
else if(x==first)v-=BG[h.TA][x];
else{I BF=63-__builtin_clzll(h.rem&((1ull<<x)-1));
I AF=__builtin_ctzll((h.rem|(1ull<<k))&(-2ull<<x));
v+=BG[x][first]+BG[BF][AF]-BG[h.TA][first]-BG[BF][x]-BG[x][AF];
}
MK KY=h.rem*56+x;
I id=(KY^(KY>>18)^(KY>>36))&8191;
if(us[id]!=epoch||q[SL[id]].TA!=x||q[SL[id]].rem!=(h.rem^(1ull<<x))){us[id]=epoch;
SL[id]=I(q.ZS);
q.EP();
}
else if(q[SL[id]].va>=v)NEXT;
q[SL[id]]={h.rem^(1ull<<x),x,j,at,h.OC+OC[x],h.IP+IP[x],v};
}}
if(I(q.ZS)>beam){NE(q.BE,q.BE+beam,q.EN,[](A&x,A&y){RET x.va>y.va;});
q.RD(beam);
}}
A&finals=SG[k];
I id=-1;
FO(I i=0;i<I(finals.ZS);++i)if(finals[i].va>1e-8&&(id<0||finals[i].va>finals[id].va))id=i;
if(id<0)NEXT;
A TL=p;
A dst=TL.BE+R;
FO(I i=k;i>0;--i){CR h=SG[i][id];
I x=h.TA;
dst=S::copy_backward(p.BE+b[x],p.BE+b[x+1],dst);
id=h.from;
}
if(rev)S::reverse(TL.BE,TL.EN);
rc(ev(TL));
}}
FO(I u:BP)COUT<<u+1<<' ';
COUT<<'\n';
RET 0;
}
if(n<=32&&!bs.EM){A lM=[&](C VI&od,LL&ct,DB&g,DB&e){VI PO;
measure(od,PO,ct,g,e);
if(ct>bg)RET false;
FU{if(PO[u]+1<UL||PO[u]+1>UR)RET false;
}
FU{NEXT_V if(PO[u]>=PO[v])RET false;
}
RET true;
};
VI cb=bs;
LL cc=0;
DB cg=0,cr=0;
if(lM(cb,cc,cg,cr)){DB cV=ob(cc,cg,cr);
FO(I pass=0;pass<4;++pass){DB pv=cV;
VI passBest=cb;
FO(I l=0;l<n;++l){FO(I MD=l+1;MD<n;++MD){FO(I r=MD+1;r<=n;++r){VI ca=cb;
ROT(ca.BE+l,ca.BE+MD,ca.BE+r);
LL candidateCost=0;
DB candidateGain=0,candidateRisk=0;
if(!lM(ca,candidateCost,candidateGain,candidateRisk))NEXT;
CD va=ob(candidateCost,candidateGain,candidateRisk);
if(va>pv+1e-12){pv=va;
passBest=S::move(ca);
}}}}
if(pv<=cV+1e-12)BRK;
cb=S::move(passBest);
cV=pv;
lM(cb,cc,cg,cr);
bs=cb;
}}}
FO(I u:bs)COUT<<u+1<<' ';
COUT<<'\n';
}
