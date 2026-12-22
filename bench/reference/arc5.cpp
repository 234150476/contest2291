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
#define cc currentCost
#define st state
#define oq oldQuality
#define cH chosen
#define mb refMoveBlock
#define si side
#define cg currentGain
#define ob objective
#define rc refRecord
#define ex expanded
#define cr currentRisk
#define ec edgeCount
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
#define bd boundary
#define cn chain
#define op options
#define fb forbidden
#define dl delta
#define il initial
#define wd width
#define lm limit
#define us used
#define nl nextLayer
#define bs best
#define iD indegree
#define cv currentValue
#define ll leftLength
#define pm predecessorMask
#define qS qsum
#define bk blocks
#define pr price
#define dG deltaGain
#define qL quality
#define rf refresh
#define og openGraph
#define pO prefOut
#define lM legalMeasured
#define dm domain
#define dd deadline
#define mz maskSize
#define co cheapestOnly
#define pv passValue
#define bO bestOrder
#define dE deltaRisk
#define os outputSum
#define sa stopSA
#define ib invBudget
#define jp joinPrice
#define ur unreachable
#define pP prefPin
#define rw riskWeight
#define bG bestGain
#define rs rightSlack
#define ix indices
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
#define I int
#define S std
#define CA const auto
#define NOW Clock::now()
#define MS std::chrono::milliseconds
#define CIN std::cin
#define RET return
#define A auto
#define VD std::vector<double>
#define BL bool
#define NEXT continue
#define AS_DBL static_cast<double>
#define VI std::vector<int>
#define PB push_back
#define FOR_I for(int i=0;i<n;++i)
#define EMP empty
#define FR front
#define MX std::max
#define MN std::min
#define C const
#define RD resize
#define FOR_K for(int k=0;k<n;++k)
#define CD const double
#define U64 std::uint64_t
#define ARR std::array
#define U unsigned
#define FOR_V for(int v=0;v<n;++v)
#define VL std::vector<long long>
#define CI const int
#define AS_INT static_cast<int>
#define FOR_U for(int u=0;u<n;++u)
#define CLL const long long
#define CR const auto&
#define SZ size
#define BRK break
#define BEG begin
#define SORT std::sort
#define VB std::vector<unsigned char>
#define COUT std::cout
#define SL slot
#define TG target
#define CNT count
#define FOR_J for(int j=0;j<n;++j)
#define DEP depth
#define EP emplace_back
#define CB const bool
#define PT pitch
#define GP gaps
#define SW std::swap
#define ROT std::rotate
#define TMP temp
#define FW forward
#define COPY std::copy
#define FILL std::fill
ST Agent{DB q;
LL out,pin,pout;
I lt,gt;
};
ST Move{LL ct;
DB gn,rk;
};
#pragma GCC optimize("O3")
I main(){using Clock=S::chrono::steady_clock;
CA start=NOW;
CA stop=start+MS(2490);
S::ios::sync_with_stdio(false);
CIN.tie(nullptr);
I n;
LL il,bg;
if(!(CIN>>n>>il>>bg))RET 0;
S::vector<Agent>a(n);
DB qS=0;
for(A&x:a){CIN>>x.q>>x.out>>x.pin>>x.pout;
qS+=x.q;
}
S::vector<S::vector<DB>>gn(n,VD(n));
S::vector<S::vector<DB>>rk(n,VD(n));
A readMatrix=[](S::vector<S::vector<DB>>&matrix){S::string token;
for(A&row:matrix)for(DB&x:row){CIN>>token;
I va=0,divisor=1;
BL fractional=false;
for(char ch:token){if(ch=='.'){fractional=true;
NEXT;
}
va=10*va+(ch-'0');
if(fractional)divisor*=10;
}
x=AS_DBL(va)/divisor;
}};
readMatrix(gn);
readMatrix(rk);
I m;
CIN>>m;
S::vector<S::pair<I,I>>edges(m);
S::vector<S::vector<I>>next(n),prev(n);
VI iD(n);
for(A&[u,v]:edges){CIN>>u>>v;
--u;
--v;
next[u].PB(v);
prev[v].PB(u);
++iD[v];
}
for(A&x:a)CIN>>x.lt>>x.gt;
CA rawWindow=a;
S::queue<I>q;
FOR_I if(!iD[i])q.push(i);
VI topo;
VI deg=iD;
while(!q.EMP()){I u=q.FR();
q.pop();
topo.PB(u);
for(I v:next[u])if(--deg[v]==0)q.push(v);
}
for(I u:topo)for(I v:next[u])a[v].lt=MX(a[v].lt,a[u].lt+1);
for(I z=n-1;z>=0;--z){I u=topo[z];
for(I v:next[u])a[u].gt=MN(a[u].gt,a[v].gt-1);
}
A measure=[&](C VI&od,VI&ps,LL&ct,DB&g,DB&e){ps.RD(n);
FOR_K ps[od[k]]=k;
LL cx=il;
ct=0;
g=0;
e=0;
FOR_K{I u=od[k];
ct+=a[u].pin*cx+a[u].pout*a[u].out;
cx+=a[u].out;
if(k+1<n)g+=gn[u][od[k+1]],e+=rk[u][od[k+1]];
}};
A ob=[&](LL ct,DB g,DB e){DB qL=qS+g;
if(qS+100.0*(n-1)==0)RET-AS_DBL(ct)/bg-0.002*e;
if(qL<=0)RET-1e100-AS_DBL(ct)/bg-0.002*e;
RET std::log(qL)-AS_DBL(ct)/bg-0.002*e;
};
VI ps(n),bs;
CD riskScale=0.002*(qS+85*(n-1));
if(n<=22){DB bestValue=-1e100;
ST bS{U64 mk=0;
I ls=-1;
LL ct=0;
DB g=0;
DB e=0;
DB rank=-1e100;
ARR<U char,22>od{};
};
S::vector<U64>pm(n,0);
FOR_V{for(I u:prev[v])pm[v]|=(U64{1}<<u);
}
C U64 mz=U64{1}<<n;
VL os(mz,0);
for(U64 mk=1;mk<mz;++mk){C U64 bit=mk&(~mk+1);
CI u=AS_INT(__builtin_ctzll(bit));
os[mk]=os[mk^bit]+a[u].out;
}
VL rm(mz,bg+1);
rm.back()=0;
S::vector<U>eligible(n+1);
FOR_U for(I k=a[u].lt;k<=a[u].gt;++k)eligible[k]|=1u<<u;
for(I mk=I(mz)-2;mk>=0;--mk){CI place=1+__builtin_popcount(U(mk));
CLL ctx=il+os[mk];
for(U avail=eligible[place]&~U(mk);avail;avail&=avail-1){CI u=__builtin_ctz(avail);
if(pm[u]&~U64(mk))NEXT;
CR x=a[u];
LL ct=ctx*x.pin+x.out*x.pout+rm[mk|(1<<u)];
rm[mk]=MN(rm[mk],ct);
}}
CI beamLimit=n<=18?9000:6000;
C ARR<DB,9>rankRisk={0.0000,0.0010,0.0020,0.0035,0.0050,0.0100,0.0200,0.0350,0.0600};
for(DB rw:rankRisk){S::vector<bS>beam(1),ex;
for(I pos=0;pos<n;++pos){ex.clear();
ex.reserve(beam.SZ()*4);
for(C bS&st:beam){FOR_U{C U64 bit=U64{1}<<u;
if(st.mk&bit)NEXT;
CI place=pos+1;
if(place<a[u].lt||place>a[u].gt)NEXT;
if((pm[u]&~st.mk)!=0)NEXT;
CLL nextCost=st.ct+a[u].pin*(il+os[st.mk])+a[u].pout*a[u].out;
CLL lowerCost=nextCost+rm[st.mk|bit];
if(lowerCost>bg)NEXT;
bS ns=st;
ns.mk|=bit;
ns.ls=u;
ns.ct=nextCost;
if(st.ls>=0){ns.g+=gn[st.ls][u];
ns.e+=rk[st.ls][u];
}
ns.od[pos]=u;
CD qL=qS+ns.g;
CD qualityTerm=rw>=0.035?0.0:(qL>0?std::log(qL):-1e100);
CD costTerm=rw>=0.060?0.0:-AS_DBL(lowerCost)/bg;
ns.rank=qualityTerm+costTerm-rw*ns.e;
ex.PB(ns);
}}
if(ex.EMP())BRK;
if(AS_INT(ex.SZ())>beamLimit){S::nth_element(ex.BEG(),ex.BEG()+beamLimit,ex.end(),[](C bS&lhs,C bS&rhs){RET lhs.rank>rhs.rank;});
ex.RD(beamLimit);
}
SORT(ex.BEG(),ex.end(),[](C bS&lhs,C bS&rhs){RET lhs.rank>rhs.rank;});
beam.swap(ex);
}
for(C bS&st:beam){if(st.mk!=mz-1)NEXT;
VI od(n);
FOR_K od[k]=st.od[k];
CD va=ob(st.ct,st.g,st.e);
if(bs.EMP()||va>bestValue){bestValue=va;
bs=od;
}}}}
if(n>22){ST rC{VI p;
LL ct=0;
DB g=0,e=0,f=-1e100;
};
VB fb(n*n,0);
ST Arc{DB gn,rk;
};
S::vector<Arc>arcs(n*n);
FOR_U FOR_V arcs[u*n+v]={gn[u][v],rk[u][v]};
for(A[u,v]:edges)fb[v*n+u]=1;
if(m>=4*n){VB reach(n*n);
for(I i=n-1;i>=0;--i){I u=topo[i];
for(I v:next[u]){reach[u*n+v]=1;
for(I w=0;w<n;++w)if(reach[v*n+w]){reach[u*n+w]=1;
fb[u*n+w]=fb[w*n+u]=1;
}}}}
S::mt19937 refRng(2291);
A ev=[&](C VI&od){rC c;
c.p=od;
measure(od,ps,c.ct,c.g,c.e);
c.f=ob(c.ct,c.g,c.e);
RET c;
};
S::vector<rC>rt;
S::vector<S::vector<I>>refSeen;
VD costKey(n);
FOR_U costKey[u]=S::log1p(AS_DBL(a[u].out)/a[u].pin);
for(I aT=0;aT<48;++aT){VI deg=iD,od;
I ls=-1;
BL ok=true;
CD beta=0.5*(aT%12);
for(I pos=1;pos<=n;++pos){I cH=-1;
DB bestKey=1e100;
FOR_U{if(deg[u]||a[u].lt>pos||pos>a[u].gt)NEXT;
DB key=(a[u].gt-pos)+beta*costKey[u]+0.25*(refRng()*(1.0/4294967296.0));
if(ls>=0&&aT>0)key+=(aT%4)*(arcs[ls*n+u].rk-0.02*arcs[ls*n+u].gn);
if(key<bestKey)bestKey=key,cH=u;
}
if(cH<0){ok=false;
BRK;
}
od.PB(cH);
deg[cH]=-1;
for(I v:next[cH])--deg[v];
ls=cH;
}
if(!ok||S::find(refSeen.BEG(),refSeen.end(),od)!=refSeen.end())NEXT;
refSeen.PB(od);
rt.PB(ev(od));
}
if(rt.EMP()){VI deg=iD,od;
for(I pos=1;pos<=n;++pos){I cH=-1;
FOR_U{if(deg[u]||a[u].lt>pos||pos>a[u].gt)NEXT;
if(cH<0||a[u].gt<a[cH].gt)cH=u;
}
if(cH<0)BRK;
od.PB(cH);
deg[cH]=-1;
for(I v:next[cH])--deg[v];
}
if(AS_INT(od.SZ())!=n){for(I i=1;i<=n;++i)COUT<<i<<(i==n?'\n':' ');
RET 0;
}
rt.PB(ev(od));
}
SORT(rt.BEG(),rt.end(),[&](C rC&x,C rC&y){if((x.ct<=bg)!=(y.ct<=bg))RET x.ct<=bg;RET x.ct>bg?x.ct<y.ct:x.f>y.f;});
rC rb=rt.FR();
A rc=[&](C rC&ca){if(rb.ct>bg?ca.ct<rb.ct:(ca.ct<=bg&&ca.f>rb.f+1e-12)){rb=ca;
}};
A cheapestChains=[&](){FOR_U if(prev[u].SZ()>1||next[u].SZ()>1)RET;
ST Block{I head,tail;
LL out,pin;
};
A earlier=[](C Block&x,C Block&y){RET x.out*y.pin<y.out*x.pin;
};
S::vector<Block>bk;
for(I root=0;root<n;++root)if(prev[root].EMP()){CI first=AS_INT(bk.SZ());
for(I u=root;;u=next[u][0]){Block b{u,u,a[u].out,a[u].pin};
while(AS_INT(bk.SZ())>first&&earlier(b,bk.back())){CR before=bk.back();
b.head=before.head;
b.out+=before.out;
b.pin+=before.pin;
bk.pop_back();
}
bk.PB(b);
if(next[u].EMP())BRK;
}}
S::stable_sort(bk.BEG(),bk.end(),earlier);
VI od;
for(CR b:bk){for(I u=b.head;;u=next[u][0]){I pos=AS_INT(od.SZ())+1;
if(a[u].lt>pos||pos>a[u].gt)RET;
od.PB(u);
if(u==b.tail)BRK;
}}
rc(ev(od));
};
if(rb.ct>bg)cheapestChains();
A optimizeWindows=[&](){constexpr I maxWidth=14;
S::vector<S::vector<I>>ac(n+1);
VI SL(n),due(n+1);
I wd=0;
for(I pos=1;pos<=n;++pos){I occupied=0;
FOR_U{if(a[u].lt>pos||a[u].gt<pos)NEXT;
ac[pos].PB(u);
if(a[u].lt<pos)occupied|=1<<SL[u];
}
wd=MX(wd,AS_INT(ac[pos].SZ()));
if(wd>maxWidth)RET false;
for(I u:ac[pos]){if(a[u].lt==pos){SL[u]=__builtin_ctz(~static_cast<U>(occupied));
occupied|=1<<SL[u];
}
if(a[u].gt==pos)due[pos]|=1<<SL[u];
}}
ST State{I mk,ls,parent;
LL cx,ct;
DB va;
};
ST Trace{I ls,parent;
};
VI lookup(wd*(1<<wd),-1);
VI required(n);
S::vector<S::vector<Trace>>history(n+1);
CA dd=MN(stop,NOW+MS(600));
A solve=[&](DB qL,DB weight,BL co){S::vector<State>ly={{0,-1,-1,il,0,0.0}},nl;
for(I pos=1;pos<=n;++pos){if(NOW>=dd)RET rC{};
I available=0;
I bySlot[maxWidth];
for(I u:ac[pos]){available|=1<<SL[u];
bySlot[SL[u]]=u;
required[u]=0;
for(I v:prev[u])if(a[v].gt>=pos)required[u]|=1<<SL[v];
}
nl.clear();
for(I i=0;i<AS_INT(ly.SZ());++i){C State&s=ly[i];
CI forced=due[pos]&~s.mk;
if(forced&(forced-1))NEXT;
I op=forced?forced:(available&~s.mk);
while(op){CI bit=op&-op;
op^=bit;
CI k=__builtin_ctz(static_cast<U>(bit));
CI u=bySlot[k];
if(required[u]&~s.mk)NEXT;
CI mk=(s.mk|bit)&~due[pos];
CLL add=a[u].pin*s.cx+a[u].pout*a[u].out;
CLL ct=s.ct+add;
DB va=s.va;
if(!co){va-=weight*AS_DBL(add)/bg;
if(s.ls>=0)va+=gn[s.ls][u]/qL-0.002*rk[s.ls][u];
}
I&id=lookup[mk*wd+k];
if(id<0){id=AS_INT(nl.SZ());
nl.PB({mk,u,i,s.cx+a[u].out,ct,va});
}
else{State&old=nl[id];
if(co?ct<old.ct:va>old.va)old={mk,u,i,s.cx+a[u].out,ct,va};
}}}
history[pos].clear();
for(CR s:nl){lookup[s.mk*wd+SL[s.ls]]=-1;
history[pos].PB({s.ls,s.parent});
}
ly.swap(nl);
}
if(ly.EMP())RET rC{};
I bestId=0;
for(I i=1;i<AS_INT(ly.SZ());++i){if(co?ly[i].ct<ly[bestId].ct:ly[i].va>ly[bestId].va)bestId=i;
}
VI od(n);
for(I pos=n;pos>0;--pos){CR step=history[pos][bestId];
od[pos-1]=step.ls;
bestId=step.parent;
}
A re=ev(od);
rc(re);
RET re;
};
if(rb.ct>bg)solve(1.0,0.0,true);
DB TG=MX(1.0,qS+rb.g);
for(I pass=0;pass<5;++pass){A re=solve(TG,1.0,false);
if(re.p.EMP())RET false;
if(re.ct>bg){DB low=1.0,high=2.0;
for(I step=0;step<12;++step){re=solve(TG,high,false);
if(re.p.EMP())RET false;
if(re.ct<=bg)BRK;
low=high;
high*=2.0;
}
for(I step=0;step<8;++step){DB mid=(low+high)/2;
re=solve(TG,mid,false);
if(re.p.EMP())RET false;
if(re.ct<=bg)high=mid;
else low=mid;
}
RET false;
}
CD actual=qS+re.g;
if(actual==TG)RET true;
if(actual<=0.0)RET false;
TG=actual;
}
RET false;
};
if(optimizeWindows()){for(I u:rb.p)COUT<<u+1<<' ';
COUT<<'\n';
RET 0;
}
A repairPaths=[&](){if(m<n-20)RET;
VI mate(n,-1),seen(n,-1),child(n,-1);
A match=[&](A&&self,I u,I id)->BL{for(I v:next[u])if(seen[v]!=id){seen[v]=id;
if(mate[v]<0||self(self,mate[v],id)){mate[v]=u;
RET true;
}}
RET false;
};
for(I u:topo)match(match,u,u);
FOR_V if(mate[v]>=0)child[mate[v]]=v;
S::vector<S::vector<I>>paths;
VI unit,owner(n),index(n);
I CNT=1;
for(I root:topo)if(mate[root]<0){VI path;
for(I u=root;u>=0;u=child[u]){owner[u]=I(paths.SZ());
index[u]=I(path.SZ());
path.PB(u);
}
unit.PB(CNT);
if(CNT>2000000/(1+I(path.SZ())))RET;
CNT*=1+I(path.SZ());
paths.PB(S::move(path));
}
I w=I(paths.SZ());
VL ct(CNT,bg+1),ctx(CNT);
VI ls(CNT,-1),taken(w);
ct[0]=0;
ctx[0]=il;
CA until=MN(stop,NOW+MS(430));
for(I s=0;s<CNT-1;++s){if((s&2047)==0&&NOW>=until)RET;
if(ct[s]>bg)NEXT;
I pos=1;
for(I k=0;k<w;++k){taken[k]=s/unit[k]%(1+I(paths[k].SZ()));
pos+=taken[k];
}
for(I k=0;k<w;++k){if(taken[k]==I(paths[k].SZ()))NEXT;
I u=paths[k][taken[k]];
if(pos<a[u].lt||pos>a[u].gt)NEXT;
BL ok=true;
for(I v:prev[u])if(taken[owner[v]]<=index[v]){ok=false;
BRK;
}
if(!ok)NEXT;
I t=s+unit[k];
LL va=ct[s]+ctx[s]*a[u].pin+a[u].out*a[u].pout;
if(va<ct[t]){ct[t]=va;
ctx[t]=ctx[s]+a[u].out;
ls[t]=u;
}}}
if(ct.back()>bg)RET;
VI od(n);
I s=CNT-1;
for(I i=n-1;i>=0;--i){od[i]=ls[s];
s-=unit[owner[od[i]]];
}
rc(ev(od));
};
if(rb.ct>bg)repairPaths();
VB signal;
I traceKind=-1,traceCut=0;
A decode=[&](){if(n>500)RET;
I cnt[3][201]={};
DB hit[3][201]={},sum=0,sq=0;
A key=[&](I u,I v,I k){CR e=arcs[u*n+v];
RET I(k==0?e.gn:(k==1?0:e.gn)+100*(1-e.rk));
};
FOR_U FOR_V if(u!=v){A&x=a[u];
A&y=a[v];
I overlap=MN(x.gt+1,y.gt)-MX(x.lt+1,y.lt)+1;
I area=(x.gt-x.lt+1)*(y.gt-y.lt+1);
DB w=S::clamp(DB(n*overlap)/area,0.,8.);
sum+=w;
sq+=w*w;
for(I k=0;k<3;++k){I t=key(u,v,k);
++cnt[k][t];
hit[k][t]+=w;
}}
DB mean=sum/(n*(n-1)),var=sq/(n*(n-1))-mean*mean;
DB high=5.;
I kind=-1,cut=0;
for(I k=0;k<3;++k){I d=0;
DB s=0;
for(I t=200;t>0;--t){if(!cnt[k][t])NEXT;
d+=cnt[k][t];
s+=hit[k][t];
if(d>32*n)BRK;
if(d<n/2)NEXT;
DB z=(s-d*mean)/S::sqrt(d*MX(.01,var));
I gap=1;
while(gap<t&&!cnt[k][t-gap])++gap;
z*=1.+.025*MN(20,gap-1);
if(z>high)high=z,kind=k,cut=t;
}}
if(kind<0&&var<.01){I d=0;
for(I t=100;t>0&&d<=2*n;--t){d+=cnt[0][t];
if(d>=n-1&&d<=2*n){kind=0;
cut=t;
BRK;
}}}
if(kind<0)RET;
if(high>5&&high<3*S::sqrt(n))traceKind=kind;
traceCut=cut;
I pins=0;
for(A&x:a)pins+=x.lt==x.gt;
if(n>=280&&high>6&&high<3*S::sqrt(n)&&pins<=n/50)signal.assign(n*n,0);
S::vector<S::vector<I>>in(n),out(n),live(n);
FOR_U{for(I j=a[u].lt-1;j<a[u].gt;++j)live[j].PB(u);
FOR_V if(u!=v&&!fb[u*n+v]&&a[u].lt<a[v].gt&&a[u].gt+1>=a[v].lt&&key(u,v,kind)>=cut){out[u].PB(v);
in[v].PB(u);
if(!signal.EMP())signal[u*n+v]=1;
}}
I radius=0;
for(A&x:rawWindow)if(x.gt-x.lt<n-1)radius=MX(radius,(x.gt-x.lt+1)/2);
radius+=2+radius/25;
VI low(n),highPos(n);
FOR_U{A&x=rawWindow[u];
low[u]=a[u].lt-1;
highPos[u]=a[u].gt-1;
if(x.gt-x.lt<n-1){low[u]=MX(low[u],x.gt-radius-1);
highPos[u]=MN(highPos[u],x.lt+radius-1);
}}
using Mask=S::bitset<500>;
S::vector<Mask>prefix(n+1);
FOR_J prefix[j+1]=prefix[j],prefix[j+1].set(j);
A until=NOW+MS(105);
A solve=[&](A&&self,S::vector<Mask>d,I DEP)->BL{I ls=n*n+1;
VI beforeOf(n,-1),afterOf(n,-1);
for(I round=0;round<100;++round){if(NOW>=until)RET false;
Mask any,multi,fixed;
I total=0,branch=-1,few=n+1;
FOR_U{I k=d[u].CNT();
if(!k)RET false;
total+=k;
if(k==1){if((fixed&d[u]).any())RET false;
fixed|=d[u];
}
else if(k<few)branch=u,few=k;
multi|=any&d[u];
any|=d[u];
}
if(I(any.CNT())!=n)RET false;
if(total==n){VI p(n);
FOR_U p[d[u]._Find_first()]=u;
for(A[u,v]:edges)if(d[u]._Find_first()>=d[v]._Find_first())RET false;
A c=ev(p);
if(c.ct>bg)RET false;
rc(c);
RET true;
}
if(ls==total){if(DEP>=36||total>80*n)RET false;
for(I j=d[branch]._Find_first();j<n;j=d[branch]._Find_next(j)){if(NOW>=until)RET false;
A trial=d;
trial[branch].reset().set(j);
if(self(self,S::move(trial),DEP+1))RET true;
}
RET false;
}
ls=total;
FOR_U{if((d[u]&~multi).any()){d[u]&=~multi;
if(d[u].CNT()>1)RET false;
}
if(d[u].CNT()>1)d[u]&=~fixed;
}
for(I u:topo){I j=d[u]._Find_first();
if(j>=n)RET false;
for(I v:next[u])d[v]&=~prefix[j+1];
}
for(I i=n-1;i>=0;--i){I u=topo[i],j=a[u].gt-1;
while(j>=0&&!d[u][j])--j;
if(j<0)RET false;
for(I v:prev[u])d[v]&=prefix[j];
}
for(I u:topo){Mask before,after;
before.set(0);
after.set(n-1);
I pred=-1,succ=-1;
A add=[](I&id,I u){id=id==-1?u:-2;
};
for(I v:in[u])if(afterOf[v]<0||afterOf[v]==u){A t=d[v]<<1;
if((d[u]&t).any())add(pred,v),before|=t;
}
for(I v:out[u])if(beforeOf[v]<0||beforeOf[v]==u){A t=d[v]>>1;
if((d[u]&t).any())add(succ,v),after|=t;
}
d[u]&=before&after;
if(pred>=0&&!d[u][0]){d[pred]&=d[u]>>1;
if(afterOf[pred]<0)afterOf[pred]=u,ls=n*n+1;
}
if(succ>=0&&!d[u][n-1]){d[succ]&=d[u]<<1;
if(beforeOf[succ]<0)beforeOf[succ]=u,ls=n*n+1;
}}}
RET false;
};
I tails=0;
for(A&row:out)tails+=row.EMP();
for(I mode=0;mode<2&&tails<=1;++mode){S::vector<Mask>d(n);
FOR_U{d[u]=prefix[a[u].gt]&~prefix[a[u].lt-1];
if(!mode){if(low[u]>highPos[u]){d[u].reset();
BRK;
}
d[u]&=prefix[highPos[u]+1]&~prefix[low[u]];
}}
if(solve(solve,S::move(d),0))RET;
}};
decode();
A isStrong=[&](I u,I v){RET signal.EMP()?gn[u][v]>45:signal[u*n+v]!=0;
};
S::vector<S::pair<I,I>>sg;
I ac=0,dense=0;
for(I u=0;u<n&&dense<=8*n;++u){FOR_V dense+=isStrong(u,v);
BL has=false;
FOR_V if(isStrong(u,v)&&u!=v&&!fb[u*n+v]&&a[u].lt<a[v].gt&&a[u].gt+1>=a[v].lt){sg.EP(u,v);
has=true;
}
ac+=has;
}
I fixed=0,narrow=0;
for(CR v:a){fixed+=v.lt==v.gt;
narrow+=v.gt-v.lt<=2;
}
CB pinned=fixed||narrow>n/25;
CB sparseMode=(m||!signal.EMP()||(pinned&&rb.ct<=bg))&&ac*2>=n&&dense<=8*n;
CI PT=n+1;
VI code(PT*PT);
FOR_U FOR_V code[u*PT+v]=I(gn[u][v]*1000+.5)*4096+I(rk[u][v]*1000+.5);
ST Gap{LL out,pin;
I row,TG,lost,regret;
};
VI desired(n+1);
DB linkRisk=riskScale;
I riskPrice=I(linkRisk*16+.5);
S::vector<Gap>GP(n+1);
A rf=[&](C VI&p,I l,I r){I row=(l?p[l-1]:n)*PT;
LL out=GP[l].out,pin=GP[l].pin;
for(I i=l;i<=r;++i){I v=i<n?p[i]:n;
CI lost=code[row+v],aim=i&&i<n?desired[p[i-1]]:0;
CI regret=aim?((aim>>12)-(lost>>12))*16-riskPrice*((aim&4095)-(lost&4095)):0;
GP[i]={out,pin,row,v,lost,regret};
if(i<r){ps[v]=i;
out+=a[v].out;
pin+=a[v].pin;
row=v*PT;
}}};
if(rb.ct>bg){CA until=NOW+MS(45);
VI lo(n),hi(n);
while(rb.ct>bg&&NOW<until){A&p=rb.p;
rf(p,0,n);
FOR_I{I u=p[i];
lo[i]=a[u].lt-1;
hi[i]=a[u].gt-1;
for(I v:prev[u])lo[i]=MX(lo[i],ps[v]+1);
for(I v:next[u])hi[i]=MN(hi[i],ps[v]-1);
}
LL bestChange=0;
I l=-1,r=-1;
FOR_I{CR u=a[p[i]];
for(I j=i+1;j<=hi[i];++j)if(lo[j]<=i){CR v=a[p[j]];
LL dc=v.out*u.pin-u.out*v.pin+(v.out-u.out)*(GP[j].pin-GP[i+1].pin)+(u.pin-v.pin)*(GP[j].out-GP[i+1].out);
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
for(I i=0;i<8192;++i)logProb[i]=std::log((i+.5)/8192);
CD ib=1./bg;
A tryRotate=[&](rC&ca,I l,I mid,I r,Move change,DB cutoff)__attribute__((noinline)){CA[dC,dG,dE]=change;
CD oq=qS+ca.g;
CD nq=oq+dG;
CD pn=DB(dC)*ib+.002*dE;
for(I i=l;i<mid;++i){I u=ca.p[i];
if(i+1+r-mid>a[u].gt)RET;
if(mid-l<=r-mid)for(I v:next[u])if(ps[v]>=mid&&ps[v]<r)RET;
}
for(I j=mid;j<r;++j){I v=ca.p[j];
if(j+1-(mid-l)<a[v].lt)RET;
if(mid-l>r-mid)for(I u:prev[v])if(ps[u]>=l&&ps[u]<mid)RET;
}
CD dl=oq>0&&nq>0?std::log(nq/oq)-pn:ob(ca.ct+dC,ca.g+dG,ca.e+dE)-ca.f;
if(ca.ct<=bg&&dl<cutoff)RET;
ROT(ca.p.BEG()+l,ca.p.BEG()+mid,ca.p.BEG()+r);
rf(ca.p,l,r);
ca.ct+=dC;
ca.g+=dG;
ca.e+=dE;
ca.f=oq>0&&nq>0?ca.f+dl:ob(ca.ct,ca.g,ca.e);
rc(ca);
};
A mb=[&](rC&ca,I l,I mid,I r,DB TMP)__attribute__((always_inline)){CLL dC=(GP[r].out-GP[mid].out)*(GP[mid].pin-GP[l].pin)-(GP[mid].out-GP[l].out)*(GP[r].pin-GP[mid].pin);
if(ca.ct<=bg&&ca.ct+dC>bg)RET;
CR x=GP[l];
CR y=GP[mid];
CR z=GP[r];
CI more=code[x.row+y.TG]+code[y.row+z.TG]+code[z.row+x.TG];
CI less=x.lost+y.lost+z.lost;
CD dG=((more>>12)-(less>>12))*.001;
CD dE=((more&4095)-(less&4095))*.001;
CD oq=qS+ca.g;
CD pr=DB(dC)*ib;
CD pn=pr+0.002*dE;
CD cutoff=TMP*logProb[dr(8192)];
if(ca.ct>bg){if(-pr<cutoff*.04)RET;
}
else if(oq>0&&dG<(pn+cutoff)*oq)RET;
tryRotate(ca,l,mid,r,{dC,dG,dE},cutoff);
};
CI fanout=MN(16,n-1);
ST Picks{U short ids[16],CNT;
I SZ()C{RET CNT;
}
BL EMP()C{RET!CNT;
}
I operator[](I x)C{RET ids[x];
}};
S::vector<Picks>lk(n);
A rankLinks=[&](DB fee){VD merit(n);
FOR_U{VI row;
FOR_V if(u!=v&&!fb[u*n+v]&&a[u].lt<a[v].gt&&a[u].gt+1>=a[v].lt)row.PB(v);
for(I v:row){merit[v]=gn[u][v]-linkRisk*rk[u][v];
if(fee){CR x=GP[ps[u]+1],&y=GP[ps[v]];
LL d=y.out-x.out,b=y.pin-x.pin;
merit[v]-=fee*MX(0LL,MN(a[v].out*b-a[v].pin*d,a[u].pin*d-a[u].out*b));
}}
CI CNT=MN(fanout,AS_INT(row.SZ()));
S::partial_sort(row.BEG(),row.BEG()+CNT,row.end(),[&](I x,I y){RET merit[x]>merit[y];});
lk[u].CNT=CNT;
S::copy_n(row.BEG(),CNT,lk[u].ids);
if(CNT)desired[u]=code[u*PT+row[0]];
}};
rankLinks(0);
ST Cell{DB sr[2];
U char parent[2];
};
S::vector<Cell>table;
VI cl(n),index(n),need(n);
A interleave=[&](C rC&base,I wd){VI cn[2];
VL sums[2]={{0},{0}};
I si=refRng()&1,rm=0;
for(I u:base.p){if(!rm){rm=1+AS_INT(refRng()%wd);
si^=1;
}--rm;
cl[u]=si;
index[u]=AS_INT(cn[si].SZ())+1;
cn[si].PB(u);
sums[si].PB(sums[si].back()+a[u].out);
}
for(I u:base.p){need[u]=0;
for(I v:prev[u])if(cl[v]!=cl[u])need[u]=MX(need[u],index[v]);
}
CI rows=AS_INT(cn[0].SZ())+1;
CI cols=AS_INT(cn[1].SZ())+1;
table.RD(rows*cols);
CD sc=MX(1.0,qS+base.g);
CB repair=base.ct>bg;
A edge=[&](I u,I v){RET repair?0.0:gn[u][v]/sc-0.002*rk[u][v];
};
CD ur=-1e90;
for(I i=0;i<rows;++i){for(I j=0;j<cols;++j){Cell&ds=table[i*cols+j];
ds.sr[0]=ds.sr[1]=ur;
CI pos=i+j;
if(!pos)NEXT;
CLL sum=il+sums[0][i]+sums[1][j];
for(I k=0;k<2;++k){I CNT=k?j:i;
if(!CNT)NEXT;
I u=cn[k][CNT-1];
if(need[u]>pos-CNT||pos<a[u].lt||pos>a[u].gt)NEXT;
CD pr=DB(a[u].pin*(sum-a[u].out))/bg;
if(pos==1){ds.sr[k]=-pr;
ds.parent[k]=0;
NEXT;
}
I x=i-(k==0),y=j-(k==1);
C Cell&src=table[x*cols+y];
for(I ls=0;ls<2;++ls){if(src.sr[ls]==ur)NEXT;
CI v=cn[ls][(ls?y:x)-1];
CD sr=src.sr[ls]+edge(v,u)-pr;
if(sr>ds.sr[k]){ds.sr[k]=sr;
ds.parent[k]=static_cast<U char>(ls);
}}}}}
for(I end=0;end<2;++end){if(table.back().sr[end]==ur)NEXT;
I i=rows-1,j=cols-1,k=end;
VI od(n);
for(I t=n-1;t>=0;--t){I ls=table[i*cols+j].parent[k];
od[t]=k?cn[1][--j]:cn[0][--i];
k=ls;
}
rc(ev(od));
}};
CB og=m==0&&n>=128&&(dense>8*n||ac==0)&&rb.ct<bg*.94&&S::all_of(a.BEG(),a.end(),[&](C Agent&x){RET x.lt==1&&x.gt==n;});
CB swapMode=S::count_if(a.BEG(),a.end(),[&](C Agent&x){RET x.gt-x.lt<n/2;})>n/6;
CB anchors=S::count_if(a.BEG(),a.end(),[](C Agent&x){RET x.lt==x.gt;})>n/50;
A swapFixed=[&](rC&c,I l,I r,DB TMP,I chosenLength=0){if(l==n||l==r)RET;
if(l>r)SW(l,r);
CI cap=MN({r-l,n-r,10});
I len=1;
if(chosenLength)len=chosenLength;
else if(dr(2)){CD sc=.002*(qS+c.g);
A strength=[&](I at){I u=c.p[at-1],v=c.p[at];
RET gn[u][v]-sc*rk[u][v];
};
for(;len<cap;++len){if(MX(strength(l+len),strength(r+len))<.91*c.g/(n-1))BRK;
if(!dr(5))BRK;
}}
else if(!dr(3))len=1+dr(cap);
CI x=l+len,y=r+len;
CLL b=GP[x].out-GP[l].out,d=GP[y].out-GP[r].out;
CLL bp=GP[x].pin-GP[l].pin,dp=GP[y].pin-GP[r].pin;
CLL dc=d*bp-b*dp+(d-b)*(GP[r].pin-GP[x].pin)+(bp-dp)*(GP[r].out-GP[x].out);
if(c.ct+dc>bg)RET;
A edge=[&](I i,I j){RET code[GP[i].row+GP[j].TG];
};
I more=edge(l,r)+edge(x,y),less=GP[l].lost+GP[y].lost+GP[x].lost;
if(x==r)more+=edge(y,l);
else{more+=edge(y,x)+edge(r,l);
less+=GP[r].lost;
}
CD dg=((more>>12)-(less>>12))*.001;
CD de=((more&4095)-(less&4095))*.001;
CD q=qS+c.g,pn=dc*ib+.002*de;
CD lm=TMP*logProb[dr(8192)];
if(q<=0||dg<=-q||dg<q*(pn+lm))RET;
DB dl=S::log1p(dg/q)-pn;
if(dl<lm)RET;
for(I k=0;k<len;++k){I u=c.p[l+k],v=c.p[r+k];
if(r+k+1>a[u].gt||l+k+1<a[v].lt)RET;
for(I w:next[u])if(ps[w]>=x&&ps[w]<y)RET;
for(I w:prev[v])if(ps[w]>=l&&ps[w]<r)RET;
}
S::swap_ranges(c.p.BEG()+l,c.p.BEG()+x,c.p.BEG()+r);
rf(c.p,l,y);
c.ct+=dc;
c.g+=dg;
c.e+=de;
c.f+=dl;
rc(c);
};
A completeArc=[&](rC&c,I i,DB TMP){I u=c.p[i];
if(lk[u].EMP())RET;
CI j=ps[lk[u][dr(lk[u].SZ())]];
if(j==i+1)RET;
I lt=-1,split=0,gt=0;
DB bs=-1e100;
CD sc=qS+c.g;
CD riskPrice=.002*sc,costPrice=1000*sc*ib;
A tryCut=[&](I l,I m,I r){if(l>=m||m>=r)RET;
if(a[c.p[m-1]].gt<r||a[c.p[m]].lt>l+1)RET;
LL dc=(GP[r].out-GP[m].out)*(GP[m].pin-GP[l].pin)-(GP[m].out-GP[l].out)*(GP[r].pin-GP[m].pin);
if(c.ct+dc>bg)RET;
CR x=GP[l];
CR y=GP[m];
CR z=GP[r];
CI more=code[x.row+y.TG]+code[y.row+z.TG]+code[z.row+x.TG];
CI less=x.lost+y.lost+z.lost;
DB key=((more>>12)-(less>>12))-riskPrice*((more&4095)-(less&4095))-costPrice*dc;
if(key>bs)bs=key,lt=l,split=m,gt=r;
};
if(i<j){if(a[c.p[j]].lt<=i+2){for(I z=j+1;z<=MN(n,j+3);++z){if(a[c.p[z-1]].lt>z-(j-i-1))BRK;
tryCut(i+1,j,z);
}}
if(a[u].gt>=j){for(I z=i;z>=MX(0,i-2);--z){if(a[c.p[z]].gt<z+j-i)BRK;
tryCut(z,i+1,j);
}}}
else{for(I k=1;k<=MN(i-j,3);++k){tryCut(j,j+k,i+1);
if(i+1-k>j+3)tryCut(j,i+1-k,i+1);
}}
I v=c.p[j];
if(lt>=0)mb(c,lt,split,gt,TMP);
if(swapMode&&ps[u]==i&&ps[v]==j&&i+1<n&&a[v].lt<=i+2&&i+2<=a[v].gt&&a[c.p[i+1]].lt<=j+1&&j+1<=a[c.p[i+1]].gt)swapFixed(c,i+1,j,TMP);
};
A proposeLink=[&](rC&ca,I i,DB TMP,U bits){CR row=lk[ca.p[i]];
if(row.EMP())RET;
CI j=ps[row[anchors?dr(row.SZ()):I((bits&255)*row.SZ()>>8)]];
if(j==i+1)RET;
CI len=anchors?(dr(3)?1:2+dr(6)):MX(1,I(((bits>>8)&255)*18>>8)-10);
CB FW=anchors?dr(2):(bits&65536);
if(j>i){if(FW)mb(ca,i+1,j,MN(n,j+len),TMP);
else mb(ca,MX(0,i+1-len),i+1,j,TMP);
}
else{CI SZ=MN(len,i-j);
mb(ca,j,FW?j+SZ:i+1-SZ,i+1,TMP);
}};
A chase=[&](rC&c,I i,DB TMP,U bits){I u=c.p[i];
CR row=lk[u];
if(row.EMP())RET;
I pick=bits&255;
if(bits&(1u<<17))pick=pick*pick>>8;
I v=row[pick*row.SZ()>>8],x=i+1,y=ps[v];
if(bits&(1u<<18)){I w=row[((bits>>19)&255)*row.SZ()>>8],t=ps[w];
A profit=[&](I h,I TG){CI added=code[u*PT+h],lost=GP[TG].lost;
RET((added>>12)-(lost>>12))*16-riskPrice*((added&4095)-(lost&4095));
};
if(t!=x&&(x==y||profit(w,t)>profit(v,y)))y=t,v=w;
}
if(x==y)RET;
I k=2+I(((bits>>8)&255)*3>>8);
if(x<y){if(a[v].lt<=x+1){mb(c,x,y,y+1,TMP);
if(ps[v]!=y)RET;
if(y+k<=n)mb(c,x,y,y+k,TMP);
if(ps[v]!=y)RET;
}
if(a[u].gt>=y){mb(c,i,x,y,TMP);
if(ps[u]!=i)RET;
if(x>=k)mb(c,x-k,x,y,TMP);
if(ps[u]!=i)RET;
}}
else{mb(c,y,y+1,x,TMP);
if(ps[u]!=i)RET;
if(x-y>2)mb(c,y,x-1,x,TMP);
if(ps[u]!=i)RET;
if(y+k<x-1){mb(c,y,y+k,x,TMP);
if(ps[u]!=i)RET;
if(x-k!=y+k)mb(c,y,x-k,x,TMP);
if(ps[u]!=i)RET;
}}
if(swapMode&&x<n&&a[v].lt<=x+1&&x+1<=a[v].gt&&a[c.p[x]].lt<=y+1&&y+1<=a[c.p[x]].gt)swapFixed(c,x,y,TMP);
};
CI nearFixed=S::count_if(a.BEG(),a.end(),[](C Agent&x){RET x.gt-x.lt<=8;});
[&](){if(n<100||(!anchors&&nearFixed*12<n))RET;
CA until=NOW+MS(260);
using V=VI;
using D=VD;
S::vector<V>to(n),back(n),slots(n);
V fixed(n,-1);
if(traceKind<0)RET;
A support=[&](I u,I v){RET I(traceKind==0?gn[u][v]:(traceKind==1?0:gn[u][v])+100*(1-rk[u][v]))>=traceCut;
};
I CNT=0,holes=0;
FOR_U{if(a[u].lt==a[u].gt)fixed[a[u].lt-1]=u;
FOR_V if(u!=v&&support(u,v)&&!fb[u*n+v]&&a[u].lt<a[v].gt&&a[v].lt<=a[u].gt+1){to[u].PB(v);
back[v].PB(u);
if(++CNT>16*n)RET;
}}
FOR_U holes+=to[u].EMP()+back[u].EMP();
if(holes*20>n)RET;
I solved=0;
for(I j=1;j<n;++j){I u=rb.p[j-1],v=rb.p[j];
solved+=support(u,v);
}
if(rb.ct<=bg&&solved*100>=99*(n-1))RET;
I rad=0;
for(A&x:rawWindow)if(x.gt-x.lt<n-1)rad=MX(rad,(x.gt-x.lt+1)/2);
rad+=1+rad/30;
D prob(n*n),unit(n,1),f(n*n),b(n*n),prefix(n*n),prior(n*n,1);
FOR_U unit[u]=S::pow(DB(a[u].gt-a[u].lt+1),-0.6);
FOR_J FOR_U if(a[u].lt<=j+1&&j+1<=a[u].gt&&(fixed[j]<0||u==fixed[j])){slots[j].PB(u);
A&x=rawWindow[u];
if(x.gt-x.lt<n-1&&(x.gt-rad>j+1||x.lt+rad<j+1))prior[j*n+u]=.001;
if(x.gt-x.lt>=2&&((x.lt>1&&j+1==x.lt)||(x.gt<n&&j+1==x.gt)))prior[j*n+u]*=.02;
prob[j*n+u]=unit[u]*prior[j*n+u];
}
for(I iter=0;iter<64&&NOW<until;++iter){DB weak=.0001/(1+iter);
for(I rev=0;rev<2;++rev){CR graph=rev?to:back;
D&z=rev?b:f;
FOR_K{I j=rev?n-1-k:k,t=j*n,h=t+(rev?n:-n);
DB sum=0;
for(I u:slots[j]){DB x=weak;
if(k)for(I v:graph[u])x+=z[h+v];
sum+=z[t+u]=x*prob[t+u];
}
for(I u:slots[j])z[t+u]/=sum;
}}
V due(n+1),deg=iD,path;
for(A&u:a)++due[u.gt];
D mass(n);
FOR_J{I t=j*n;
DB sum=0;
for(I u:slots[j])sum+=f[t+u]=f[t+u]*b[t+u]/prob[t+u];
for(I u:slots[j])mass[u]+=f[t+u]/=sum;
COPY(mass.BEG(),mass.end(),prefix.BEG()+t);
if(I(path.SZ())!=j)NEXT;
I lm=n,x=-1,s=0;
for(I k=j+1;k<=n;++k)if((s+=due[k])==k-j){lm=k;
BRK;
}
DB high=-1;
for(I u:slots[j])if(!deg[u]&&a[u].gt<=lm){DB sr=f[t+u];
if(j&&iter%3){I v=path.back();
sr*=support(v,u)?20:1;
}
if(sr>high)high=sr,x=u;
}
if(x<0)NEXT;
path.PB(x);
--due[a[x].gt];
deg[x]=-1;
for(I v:next[x])--deg[v];
}
if(I(path.SZ())==n)rc(ev(path));
FOR_U unit[u]=S::clamp(unit[u]/S::sqrt(mass[u]+1e-8),1e-5,1e5);
FOR_J for(I u:slots[j]){DB likelihood=1;
for(I v:prev[u])likelihood*=prefix[(j-1)*n+v]/mass[v];
for(I v:next[u])likelihood*=1-prefix[j*n+v]/mass[v];
prob[j*n+u]=prior[j*n+u]*unit[u]*S::sqrt(MX(1e-10,likelihood))*S::pow(1./MX(.001,1-f[j*n+u]/mass[u]),0.65);
}}}();
CB useBand=anchors||(m>=n&&dense>8*n);
CB useSeam=!og&&n>=45;
CB across=anchors||pinned||nearFixed*12>=n;
CI seamSlice=anchors?800:sparseMode?760:1450;
CA bandEnd=start+MS(4320);
CA dd=bandEnd-MS(useBand?440:0);
CB light=n>=128&&(dense>8*n||!ac)&&!anchors&&m*2<=n&&rb.ct<bg*.98&&S::count_if(a.BEG(),a.end(),[&](C Agent&x){RET x.gt-x.lt<.65*n;})<=n/3;
CA sa=start+MS(og?210:light?1300:sparseMode?(anchors?2410:2920):anchors?2370:useSeam?1790:2870);
if(sparseMode){CI pairs=AS_INT(sg.SZ());
for(I i=0;i<pairs;++i){CA[u,v]=sg[i];
DB va=gn[u][v]-riskScale*rk[u][v];
if(va>70)sg.EP(u,v);
if(va>80)sg.EP(u,v);
if(va>85)sg.EP(u,v);
}
U st=16704889;
A pick=[&](I lm){st^=st<<13;
st^=st>>17;
st^=st<<5;
RET I((U64(st)*lm)>>32);
};
for(I run=0;NOW<sa;++run){rC cur=rb;
rf(cur.p,0,n);
A linked=[&](I b){RET b&&b<n&&isStrong(cur.p[b-1],cur.p[b]);
};
A head=[&](I b){while(linked(b))--b;
RET b;
};
A tail=[&](I b){while(linked(b))++b;
RET b;
};
A switchEnd=[&](I i,I j,BL backward,DB TMP){if(i==j)RET;
if(backward)--i,--j;
if(i<0||i==n||j<0||j==n)RET;
CR a1=a[cur.p[i]];
CR a2=a[cur.p[j]];
if(a1.lt>j+1||a1.gt<j+1||a2.lt>i+1||a2.gt<i+1)RET;
I len=1;
if(pick(5)){CI cap=MN(S::abs(i-j),backward?MN(i,j)+1:n-MX(i,j));
if(backward){while(len<cap&&(linked(i+1-len)||linked(j+1-len)))++len;
i-=len-1;
j-=len-1;
}
else{while(len<cap&&(linked(i+len)||linked(j+len)))++len;
}}
swapFixed(cur,i,j,1.3*TMP,len);
};
CD upper=run?(run%3==1?.12:run%3==2?.19:.24):.36;
for(I phase=0;phase<100&&NOW<sa;++phase){CD TMP=upper*S::pow((run?.021:.006)/upper,phase/99.)/n;
for(I it=0;it<(run?58:24)*n;++it){if(pick(4)){CA[u,v]=sg[pick(sg.SZ())];
CI x=ps[u]+1,y=ps[v];
if(x==y)NEXT;
if(pinned&&cur.ct<=bg&&pick(3)){switchEnd(x,y,pick(2),TMP);
NEXT;
}
if(x<y){if(pick(2)){I z=pick(4)?tail(y+1):MN(n,y+1+pick(5));
mb(cur,x,y,z,TMP);
}
else{I z=pick(4)?head(x-1):MX(0,x-1-pick(5));
mb(cur,z,x,y,TMP);
}}
else{I z=pick(2)?tail(y+1):head(x-1);
if(z<=y||z>=x||!pick(4))z=y+1+pick(x-y-1);
mb(cur,y,z,x,TMP);
}}
else{I i=pick(n);
I j=pick(3)?S::clamp(i+pick(51)-25,0,n-1):pick(n);
if(i>j)SW(i,j);
if(i==j)NEXT;
if(pinned&&cur.ct<=bg&&pick(5)){switchEnd(i,j,pick(2),TMP);
NEXT;
}
I l=head(i),r=tail(j+1);
I mid=pick(2)?tail(i+1):head(j);
if(l<mid&&mid<r)mb(cur,l,mid,r,TMP);
}}}}}
A selectCut=[&](U64 bits){I i=I((bits&65535)*n>>16);
I k=I(((bits>>16)&65535)*n>>16);
RET((bits>>56)>=85)&(GP[k+1].regret>GP[i+1].regret)?k:i;
};
U64 stream=0x61af29d813c710d5ULL;
A word=[&](){stream^=stream>>12;
stream^=stream<<25;
stream^=stream>>27;
RET stream*0x2545F4914F6CDD1DULL;
};
CB evolve=useBand&&!anchors&&n>=100;
S::vector<rC>pool;
VI mateNext(n);
A markEdges=[&](C rC&c){for(I i=1;i<n;++i)mateNext[c.p[i-1]]=c.p[i];
mateNext[c.p.back()]=-1;
};
A distinct=[&](C rC&c){I need=MX(3,n/12);
for(I i=1;i<n;++i)if(mateNext[c.p[i-1]]!=c.p[i]&&!--need)RET true;
RET false;
};
A offer=[&](C rC&c){if(c.ct>bg)RET;
markEdges(c);
A it=pool.BEG();
while(it!=pool.end()&&it->f>=c.f){if(!distinct(*it))RET;
++it;
}
it=pool.insert(it,c);
pool.erase(S::remove_if(it+1,pool.end(),[&](CR x){RET!distinct(x);}),pool.end());
if(pool.SZ()>8)pool.pop_back();
};
A partner=[&](C rC&champion)->I{markEdges(champion);
I id[8],CNT=0;
for(I i=0;i<I(pool.SZ());++i)if(distinct(pool[i]))id[CNT++]=i;
RET CNT?id[MN(dr(CNT),dr(CNT))]:-1;
};
CA guidedStart=start+MS(160);
for(I run=0;NOW<sa;++run){CB guided=NOW>=guidedStart;
if(guided){for(I z=0;z<3&&NOW<sa;++z)interleave(rb,2+z*3);
}
rC ca=run%(guided?9:4)==3?rt[dr(rt.SZ())]:rb;
rf(ca.p,0,n);
if(!anchors&&guided&&ca.ct<=bg&&m&&run%3==1){linkRisk=.002*(qS+ca.g);
riskPrice=I(linkRisk*16+.5);
rankLinks((ca.ct>=.99*bg?3.:1.)*(qS+ca.g)*ib);
rf(ca.p,0,n);
}
CB volley=m&&(m>=2*n||n>=250);
CI batch=(anchors?62:volley?150:96)*n+420;
CD initialTemp=guided&&run%9!=3?(run%3?0.105:0.164):(run%2?0.16:0.28);
for(I phase=0;phase<100&&NOW<sa;++phase){CD TMP=initialTemp*S::pow(guided?0.145:0.032,phase/99.0)/n;
for(I it=0;it<batch;++it){if((anchors||nearFixed*12>=n)&&ca.ct<=bg&&dr(4)){I i=dr(n),j;
if(guided&&dr(2)&&!lk[ca.p[i]].EMP()){CR row=lk[ca.p[i]];
j=ps[row[dr(row.SZ())]];
if(dr(2))++i;
else if(--j<0)NEXT;
if(i==n)NEXT;
}
else{j=dr(4)?i+dr(61)-30:dr(n);
if(j<0||j>=n)NEXT;
}
CR u=a[ca.p[i]];
CR v=a[ca.p[j]];
if(u.lt<=j+1&&u.gt>=j+1&&v.lt<=i+1&&v.gt>=i+1)swapFixed(ca,i,j,TMP);
NEXT;
}
if(anchors){if(guided&&dr(2)){I i=dr(n);
if(dr(3)){A regret=[&](I j){I u=ca.p[j];
if(j+1==n||lk[u].EMP())RET 0.;
CR x=arcs[u*n+lk[u][0]];
CR y=arcs[u*n+ca.p[j+1]];
RET x.gn-y.gn-.002*(qS+ca.g)*(x.rk-y.rk);
};
I k=dr(n);
if(regret(k)>regret(i))i=k;
}
if(ca.ct<=bg&&!dr(3))completeArc(ca,i,TMP);
else proposeLink(ca,i,TMP,0);
}
else{I len=1;
if(!dr(3))len+=dr(8);
I gap=1+dr(MN(n-len,!dr(3)?n:24));
I l=dr(n-len-gap+1);
mb(ca,l,l+(dr(2)?len:gap),l+len+gap,TMP);
}
NEXT;
}
if(guided&&(it&8)){A bits=word();
I cut=selectCut(bits);
if(volley){chase(ca,cut,TMP,U(bits>>32));
it+=2;
}
else if(ca.ct<=bg&&it%3==0)completeArc(ca,cut,TMP);
else proposeLink(ca,cut,TMP,U(bits>>32));
NEXT;
}
CA bits=word();
CI ll=MX(1,I((bits&255)*24>>8)-15);
CI CNT=MN(8,batch-it);
CI span=n-ll-CNT+1;
CI radius=(bits&0xff00)<0x5500?span:MN(span,25-CNT);
CI gap=1+I(((bits>>16)&65535)*radius>>16);
CI l=I(((bits>>32)&65535)*(span-gap+1)>>16);
I r=l+ll+gap;
if(bits>>63){for(I k=0;k<CNT;++k)mb(ca,l,l+ll,r+k,TMP);
}
else{r+=CNT-1;
for(I k=0;k<CNT;++k)mb(ca,l+k,r-ll,r,TMP);
}
it+=CNT-1;
}}
if(evolve){offer(ca);
offer(rb);
}}
CA finish=sa+MS(200);
CI sd=n+1;
VL out(sd),pin(sd);
VI cross(sd*sd),leftSlack(n),rs(n);
VD join(sd*sd);
A polish=[&](){CR p=rb.p;
FOR_I ps[p[i]]=i;
CD sc=MX(1e-12,qS+rb.g);
CD unit=sc/bg;
FOR_I{CI u=p[i];
out[i+1]=out[i]+a[u].out;
pin[i+1]=pin[i]+a[u].pin;
leftSlack[i]=i+1-a[u].lt;
rs[i]=a[u].gt-i-1;
FOR_J join[(i+1)*sd+j]=gn[u][p[j]]-0.002*sc*rk[u][p[j]];
}
FILL(cross.BEG(),cross.end(),n);
for(CR[u,v]:edges){I x=ps[u],y=ps[v];
for(I cut=x+1;cut<=y;++cut){I&first=cross[cut*sd+x];
first=MN(first,y);
}}
for(I cut=1;cut<n;++cut){I*row=cross.data()+cut*sd;
for(I x=cut-2;x>=0;--x)row[x]=MN(row[x],row[x+1]);
}
ST Choice{I l,mid,r,end;
};
S::vector<Choice>choice(sd+1);
VD dp(sd+1);
for(I l=0;l+1<n;++l){if((l&7)==0&&NOW>=finish)RET false;
dp[l+1]=MX(dp[l+1],dp[l]);
I bRight=n;
CD*rowL=join.data()+l*sd;
for(I mid=l+1;mid<n;++mid){CI lm=cross[mid*sd+l];
bRight=MN(bRight,rs[mid-1]);
if(!bRight)BRK;
CLL bOut=out[mid]-out[l],bPin=pin[mid]-pin[l];
CD*rowM=join.data()+mid*sd;
CD partial=dp[l]-rowL[l]-rowM[mid];
I cLeft=n,cRight=n;
for(I r=mid+1;r<=MN(lm,mid+bRight);++r){cLeft=MN(cLeft,leftSlack[r-1]);
cRight=MN(cRight,rs[r-1]);
CLL cOut=out[r]-out[mid],cPin=pin[r]-pin[mid];
CLL bc=cOut*bPin-bOut*cPin;
CD*rowR=join.data()+r*sd;
CD base=partial-rowR[r]+rowR[l]-unit*bc;
if(cLeft>=mid-l&&rb.ct+bc<=bg){CD va=base+rowL[mid]+rowM[r];
if(va>dp[r+1]+1e-9){dp[r+1]=va;
choice[r+1]={l,mid,r,r};
}}
if(mid-l>6){if(cLeft<mid-l)BRK;
NEXT;
}
CI maxEnd=MN({lm,cross[r*sd+mid],mid+bRight,r+6,r+mid-l+cRight});
for(I t=r+1;t<=maxEnd;++t){if(leftSlack[t-1]<r-l)BRK;
if(mid-l-(t-r)>cLeft)NEXT;
CLL extra=(out[t]-out[r])*(bPin+cPin)-(pin[t]-pin[r])*(bOut+cOut);
if(rb.ct+bc+extra>bg)NEXT;
CD*rowT=join.data()+t*sd;
CD va=base+rowL[r]+rowM[t]+rowT[mid]-rowT[t]-unit*extra;
if(va>dp[t+1]+1e-9){dp[t+1]=va;
choice[t+1]={l,mid,r,t};
}}}}}
for(I i=n;i<=n+1;++i)dp[i]=MX(dp[i],dp[i-1]);
if(dp[n+1]<=1e-9)RET false;
VI trial=p;
for(I at=n+1;at>0;){if(dp[at]<=dp[at-1]){--at;
NEXT;
}
CA[l,mid,r,t]=choice[at];
A ds=trial.BEG()+l;
ds=COPY(p.BEG()+r,p.BEG()+t,ds);
ds=COPY(p.BEG()+mid,p.BEG()+r,ds);
COPY(p.BEG()+l,p.BEG()+mid,ds);
at=l;
}
A improved=ev(trial);
if(improved.ct>bg||improved.f<=rb.f+1e-12)RET false;
rc(improved);
RET true;
};
while(rb.ct<=bg&&NOW<finish&&polish()){}
CA linkStop=MN(sa+MS(550),NOW+MS(350));
VI ec(sd*sd),leftRoom(sd*sd),rightRoom(sd*sd);
S::mt19937 linkRng(31991);
A relink=[&](DB distancePrice){CR p=rb.p;
CD sc=MX(1e-12,qS+rb.g);
FILL(ec.BEG(),ec.end(),0);
FOR_I{ps[p[i]]=i;
out[i+1]=out[i]+a[p[i]].out;
pin[i+1]=pin[i]+a[p[i]].pin;
I lo=n,hi=n;
for(I j=i;j<n;++j){lo=MN(lo,j+1-a[p[j]].lt);
hi=MN(hi,a[p[j]].gt-j-1);
leftRoom[i*sd+j+1]=lo;
rightRoom[i*sd+j+1]=hi;
}}
for(CR[u,v]:edges)++ec[(ps[u]+1)*sd+ps[v]+1];
for(I i=1;i<=n;++i){I sum=0;
for(I j=1;j<=n;++j){sum+=ec[i*sd+j];
ec[i*sd+j]=ec[(i-1)*sd+j]+sum;
}}
A depends=[&](I l,I m,I r,I t){RET ec[m*sd+t]-ec[m*sd+r]-ec[l*sd+t]+ec[l*sd+r]!=0;
};
A arc=[&](I x,I y){if(x==0||y==n)RET 0.0;
RET gn[p[x-1]][p[y]]-0.002*sc*rk[p[x-1]][p[y]];
};
constexpr I wd=10;
S::vector<S::vector<I>>op(sd);
VD merit(sd);
VI roots;
for(I x=0;x<=n;++x){roots.PB(x);
A&row=op[x];
for(I y=0;y<=n;++y){join[x*sd+y]=arc(x,y)-arc(y,y);
if(x==y||x==y+1)NEXT;
if(x&&y<n){CI u=p[x-1],v=p[y];
if(fb[u*n+v]||a[u].lt>=a[v].gt||a[u].gt+1<a[v].lt)NEXT;
}
merit[y]=arc(x,y)-0.35*arc(y,y)-distancePrice*S::abs(x-y);
row.PB(y);
}
I take=MN(wd,AS_INT(row.SZ()));
S::partial_sort(row.BEG(),row.BEG()+take,row.end(),[&](I u,I v){RET merit[u]>merit[v];});
row.RD(take);
}
S::shuffle(roots.BEG(),roots.end(),linkRng);
VI successor(sd),after(sd);
VB us(sd);
ARR<I,5>cuts;
DB bestDelta=1e-9;
VI bO;
A consider=[&](DB benefit){A so=cuts;
SORT(so.BEG(),so.end());
for(I k=0;k<4;++k)after[so[k]]=so[k+1];
I ds=so.FR(),x=ds;
LL cx=out[ds],dC=0;
ARR<I,4>starts;
for(I k=0;k<4;++k){CI l=successor[x];
if(l==so.back())RET;
CI r=after[l],shift=ds-l;
if(shift<-leftRoom[l*sd+r]||shift>rightRoom[l*sd+r])RET;
for(I j=0;j<k;++j)if(starts[j]>l&&depends(l,r,starts[j],after[starts[j]]))RET;
starts[k]=l;
dC+=(cx-out[l])*(pin[r]-pin[l]);
cx+=out[r]-out[l];
ds+=r-l;
x=r;
}
if(rb.ct+dC>bg)RET;
CD dl=benefit-sc*dC/bg;
if(dl<=bestDelta)RET;
bestDelta=dl;
bO=p;
A write=bO.BEG()+so.FR();
for(I l:starts)write=COPY(p.BEG()+l,p.BEG()+after[l],write);
};
A extend=[&](A&&self,I DEP,DB benefit)->void{CI x=cuts[DEP-1];
if(DEP==5){successor[x]=cuts[0];
DB total=benefit+join[x*sd+cuts[0]];
if(total>bestDelta)consider(total);
RET;
}
for(I y:op[x]){if(us[y])NEXT;
CD nextValue=benefit+join[x*sd+y];
if(nextValue<0)NEXT;
successor[x]=y;
cuts[DEP]=y;
us[y]=1;
self(self,DEP+1,nextValue);
us[y]=0;
}};
for(I root:roots){if(NOW>=linkStop)BRK;
cuts[0]=root;
us[root]=1;
extend(extend,1,0.0);
us[root]=0;
}
if(bO.EMP())RET false;
A re=ev(bO);
if(re.ct>bg||re.f<=rb.f+1e-12)RET false;
rc(re);
RET true;
};
for(I step=0,misses=0;misses<3&&rb.ct<=bg&&NOW<linkStop;++step){CD prices[]={0.0,0.45,2.0};
if(relink(prices[step%3]))misses=0;
else++misses;
}
CB flow=n>=64&&m<=n&&(dense>8*n||!ac)&&!anchors&&rb.ct<bg*.98&&S::count_if(a.BEG(),a.end(),[&](C Agent&x){RET x.gt-x.lt<n*.65;})<=n/3;
VD jp;
if(og||flow){VI so(n),rank(n);
FOR_I so[i]=i;
SORT(so.BEG(),so.end(),[&](I u,I v){RET a[u].out*a[v].pin<a[v].out*a[u].pin;});
VL sumOut(n+1),sumPin(n+1);
FOR_I{I u=so[i];
rank[u]=i;
sumOut[i+1]=sumOut[i]+a[u].out;
sumPin[i+1]=sumPin[i]+a[u].pin;
}
A lift=[&](I u,I k){RET a[u].pin*(sumOut[k]-sumOut[rank[u]])-a[u].out*(sumPin[k]-sumPin[rank[u]]);
};
jp.RD(n*n);
FOR_U FOR_V{CLL length=a[u].out+a[v].out,pr=a[u].pin+a[v].pin;
I k=S::lower_bound(so.BEG(),so.end(),length,[&](I w,LL total){RET a[w].out*pr<total*a[w].pin;})-so.BEG();
CA extra=MX(0LL,a[u].out*a[v].pin-a[v].out*a[u].pin);
jp[u*n+v]=(lift(u,k)+lift(v,k)+extra)*ib;
}}
if(flow&&!og){CR p=rb.p;
rf(p,0,n);
VI lo(n),hi(n);
VL floor(n),shift(n*(n+1));
FOR_U{lo[u]=a[u].lt-1;
hi[u]=a[u].gt;
for(I v:prev[u])lo[u]=MX(lo[u],ps[v]+1);
for(I v:next[u])hi[u]=MN(hi[u],ps[v]);
floor[u]=S::numeric_limits<LL>::max();
for(I t=lo[u];t<=hi[u];++t){LL c=a[u].pin*GP[t].out-a[u].out*GP[t].pin;
shift[u*(n+1)+t]=c;
floor[u]=MN(floor[u],c);
}}
FOR_I for(I j=0;j<i;++j){LL c=S::numeric_limits<LL>::max();
I first=MX(lo[i],lo[j]),ls=MN(hi[i],hi[j]);
for(I t=first;t<=ls;++t)c=MN(c,shift[i*(n+1)+t]+shift[j*(n+1)+t]);
DB v=first>ls?100./MX(1.,qS+rb.g):(c-floor[i]-floor[j])*ib;
jp[i*n+j]=jp[j*n+i]=v;
}}
VD potential(n+1),row(n+1),col(n+1);
A auction=[&](){CI k=n+1;
CD sc=MX(1.,qS+rb.g);
VD pr(k),profit(k*k);
FOR_I FOR_J profit[i*k+j]=gn[i][j]-sc*(.002*rk[i][j]+4*jp[i*n+j]);
for(I i=0;i<k;++i)profit[i*k+i]=-1e30;
VI ds(k),owner(k),cl(k),path;
I bids=0;
for(DB eps:{2.,.5,.125}){FILL(owner.BEG(),owner.end(),-1);
for(I i=0;i<k;++i){I x=i;
while(x>=0){if(++bids>100000)RET;
I t=-1;
DB hi=-1e60,lo=-1e60;
for(I j=0;j<k;++j){DB val=profit[x*k+j]-pr[j];
if(val>hi)lo=hi,hi=val,t=j;
else if(val>lo)lo=val;
}
pr[t]+=hi-lo+eps;
potential[x]=hi;
ds[x]=t;
SW(x,owner[t]);
}}}
col=pr;
for(I i=0;i<k;++i)row[i]=profit[i*k+ds[i]]-pr[ds[i]];
if(!og)RET;
for(;;){FILL(cl.BEG(),cl.end(),-1);
I CNT=0;
for(I i=0;i<k;++i)if(cl[i]<0){for(I j=i;cl[j]<0;j=ds[j])cl[j]=CNT;
++CNT;
}
if(CNT==1)BRK;
I x=0,y=0;
DB bs=-1e90;
for(I i=0;i<k;++i)for(I j=0;j<i;++j)if(cl[i]!=cl[j]){DB val=profit[i*k+ds[j]]+profit[j*k+ds[i]]-profit[i*k+ds[i]]-profit[j*k+ds[j]];
if(val>bs)bs=val,x=i,y=j;
}
SW(ds[x],ds[y]);
}
for(I i=ds[n];i!=n;i=ds[i])path.PB(i);
rc(ev(path));
};
if(og||flow)auction();
if(flow){CA pairEnd=MN(dd-MS(useSeam?seamSlice:0),start+MS(og?3400:light?3330:3830));
constexpr I K=9,F=11;
ST Ring{I v[K],len;
DB w,key;
};
S::vector<Ring>loops[K+1];
CI k=n+1;
VI ds(k),after(k),path(n),id(k),deg(k);
VB us(k);
S::vector<ARR<I,F>>lists(k);
VD w(k*k),key(k*k),dual(k);
I so[2*K],od[2*K];
rC walk=rb,ca;
for(I sweep=0;NOW<pairEnd;++sweep){if(sweep%20==0)walk=rb;
CR p=walk.p;
CD sc=MX(1.,qS+walk.g);
CD unit=sc*ib;
CD pn=dr(5)?dr(8)*(og?1.2:.26):0.;
CD factor=dr(4)?.25+.18*dr(5):0.;
CI span=MN(n,16+dr(1<<(5+dr(4))));
CI L=dr(9)?dr(n-span+1):dr(2)?0:n-span,R=L+span;
rf(p,0,n);
A arc=[&](I x,I y){RET!x||y==n?0.:gn[p[x-1]][p[y]]-.002*sc*rk[p[x-1]][p[y]];
};
A tax=[&](I x,I y){RET!x||y==n?0.:pn*sc*jp[p[x-1]*n+p[y]];
};
for(I x=L;x<=R;++x){I u=x?p[x-1]:n,v=x<n?p[x]:n;
DB pr=(row[u]-col[v])*factor;
dual[x]=.5*(arc(x,x)-tax(x,x)-pr);
}
CD distance[]={.0,.02,.06,.15,.32};
CD slope=distance[dr(5)];
for(I x=L;x<=R;++x){DB d0=arc(x,x),t0=tax(x,x);
I zc=0;
for(I y=L;y<=R;++y){DB z=arc(x,y)-d0;
w[x*k+y]=z;
DB rank=z+t0-tax(x,y)+dual[x]-dual[y]-slope*S::abs(x-y);
if(x==y||x==y+1||(x&&y<n&&fb[p[x-1]*n+p[y]]))rank=-1e60;
key[x*k+y]=rank;
if(rank>-55.)id[zc++]=y;
}
deg[x]=MN(F,zc);
S::partial_sort(id.BEG(),id.BEG()+deg[x],id.BEG()+zc,[&](I a,I b){RET key[x*k+a]>key[x*k+b];});
S::copy_n(id.BEG(),deg[x],lists[x].BEG());
}
CD warm=sweep%20<6?2.+dr(4)*2.:0.;
DB bs=-warm;
I updated=0;
A joinRings=[&](C Ring&a1,C Ring&b1){I len=0;
DB sum=a1.w+b1.w;
if(sum<bs-40.)RET;
for(C Ring*c:{&a1,&b1})for(I i=0;i<c->len;++i){I x=c->v[i],j=len++;
while(j&&so[j-1]>x)so[j]=so[j-1],--j;
if(j&&so[j-1]==x)RET;
so[j]=x;
ds[x]=c->v[i+1==c->len?0:i+1];
}
for(I i=1;i<len;++i)after[so[i-1]]=so[i];
I x=so[0],pos=x;
LL cx=GP[x].out,dc=0;
for(I i=0;i<len-1;++i){I l=ds[x];
if(l==so[len-1])RET;
od[i]=l;
x=after[l];
if(!og&&(a[p[l]].lt>pos+1||a[p[l]].gt<=pos))RET;
dc+=(cx-GP[l].out)*(GP[x].pin-GP[l].pin);
cx+=GP[x].out-GP[l].out;
pos+=x-l;
}
if(walk.ct+dc>bg||sum-unit*dc<=bs+1e-7)RET;
path=p;
A out=path.BEG()+so[0];
for(I i=0;i<len-1;++i)out=COPY(p.BEG()+od[i],p.BEG()+after[od[i]],out);
if(!og){for(I i=so[0];i<so[len-1];++i)if(a[path[i]].lt>i+1||a[path[i]].gt<=i)RET;
}
A cur=ev(path);
DB real=(cur.f-walk.f)*sc;
if(real<=bs+1e-7||cur.ct>bg)RET;
for(A[u,v]:edges)if(ps[u]>=ps[v])RET;
bs=real;
updated=b1.len?2:1;
ca=S::move(cur);
};
CI DEP=5+dr(5);
CD slack=7.+dr(9)*3.;
I visits=0;
Ring t{};
for(A&group:loops)group.clear();
A extend=[&](A&&self,I len,DB sr,DB rank)->void{I x=t.v[len-1],y=t.v[0];
if(len>=2){t.key=rank+key[x*k+y];
t.w=sr+w[x*k+y];
t.len=len;
if(t.key>-slack&&t.w>-37.){loops[len].PB(t);
if(len&1)joinRings(t,Ring{});
}}
if(len>=DEP||len>=K||++visits>32000)RET;
I cap=MN(deg[x],len<3?F:len<5?5:3);
for(I j=0;j<cap;++j){I z=lists[x][j];
if(z<=y||us[z])NEXT;
DB add=rank+key[x*k+z];
if(add<-slack)BRK;
t.v[len]=z;
us[z]=1;
self(self,len+1,sr+w[x*k+z],add);
us[z]=0;
}};
for(I x=L;x<R;++x){t.v[0]=x;
extend(extend,1,0.,0.);
if(visits>32000||bs>5.)BRK;
}
I CNT=15+dr(28);
for(A&group:loops)if(I(group.SZ())>CNT){S::nth_element(group.BEG(),group.BEG()+CNT,group.end(),[](C Ring&u,C Ring&v){RET u.key>v.key;});
group.RD(CNT);
}
for(I i=2;i<=DEP;++i)for(I j=i;j<=DEP;j+=2)for(CR x:loops[i])for(CR y:loops[j]){if(i==j&&x.v[0]>=y.v[0])NEXT;
if(x.key+y.key<bs-slack)NEXT;
joinRings(x,y);
}
if(updated&&ca.f>rb.f-35./sc){walk=S::move(ca);
rc(walk);
}}}
if(rb.ct<=bg){CA endAt=dd-MS(useSeam?seamSlice:0);
constexpr I DEP=9,wd=11;
U st=129733;
A pick=[&](I lm){st^=st<<13;
st^=st>>17;
st^=st<<5;
RET I((U64(st)*lm)>>32);
};
CI si=n+1;
VI pref(si*si),lo(si*si),hi(si*si);
VD arc(si*si),key(si);
VI root(si),ix(si),succ(si),gt(si),deg(si),us(si);
S::vector<ARR<I,wd>>op(si);
VL pO(si),pP(si);
VI proposal(n);
I cn[DEP],bd[DEP],od[DEP];
rC walk=rb;
for(I sweep=0;NOW<endAt;++sweep){if(sweep%32==0)walk=rb;
CR p=walk.p;
CD sc=MX(1.,qS+walk.g);
CI span=MN(n,sweep%10==0?n:12+pick(1<<(4+pick(5))));
CI L=pick(n-span+1),R=L+span;
FOR_I ps[p[i]]=i;
pO[L]=pP[L]=0;
for(I i=L;i<R;++i){pO[i+1]=pO[i]+a[p[i]].out;
pP[i+1]=pP[i]+a[p[i]].pin;
I aMin=n,bMin=n;
for(I j=i;j<R;++j){aMin=MN(aMin,j+1-a[p[j]].lt);
bMin=MN(bMin,a[p[j]].gt-j-1);
lo[i*si+j+1]=aMin;
hi[i*si+j+1]=bMin;
}}
for(I i=L;i<=R;++i)FILL(pref.BEG()+i*si+L,pref.BEG()+i*si+R+1,0);
for(I i=L;i<R;++i){for(I v:next[p[i]])if(ps[v]>=L&&ps[v]<R)++pref[(i+1)*si+ps[v]+1];
I sum=0;
for(I j=L+1;j<=R;++j){sum+=pref[(i+1)*si+j];
pref[(i+1)*si+j]=sum+pref[i*si+j];
}}
A edge=[&](I x,I y){if(x==0||y==n)RET 0.;
RET gn[p[x-1]][p[y]]-.002*sc*rk[p[x-1]][p[y]];
};
CD distance[]={0.,.3,1.3,3.,.08};
CD pr=distance[pick(5)];
CD weight=.08+.13*pick(8);
CD bias=flow&&!og?(pick(4)?sc*(.15+.35*pick(5)):0.):og&&pick(4)?8.5*sc*(1+pick(6))/3.5:0.;
A fee=[&](I x,I y){RET!bias||!x||y==n?0.:bias*jp[p[x-1]*n+p[y]];
};
CD dual=(og||flow)&&pick(4)?.35+pick(5)*.18:0.;
A credit=[&](I x){RET dual?dual*potential[x?p[x-1]:n]:0.;
};
for(I x=L;x<=R;++x){root[x]=x;
I CNT=0;
for(I y=L;y<=R;++y){DB va=edge(x,y),loss=edge(y,y);
arc[x*si+y]=va-loss;
if(x==y||x==y+1)NEXT;
if(x&&y<n){C Agent&u=a[p[x-1]];
C Agent&v=a[p[y]];
if(u.lt>=v.gt||u.gt+1<v.lt)NEXT;
if(fb[p[x-1]*n+p[y]])NEXT;
}
ix[CNT++]=y;
key[y]=va-fee(x,y)-weight*(loss-fee(y,y))-pr*S::abs(x-y)+credit(y);
}
deg[x]=MN(wd,CNT);
S::partial_sort(ix.BEG(),ix.BEG()+deg[x],ix.BEG()+CNT,[&](I a,I b){RET key[a]>key[b];});
S::copy_n(ix.BEG(),deg[x],op[x].BEG());
SW(root[x],root[L+pick(x-L+1)]);
}
CD heat=sweep%32<7?(sweep%3+1)*3.:0.;
DB bG=-heat;
BL found=false;
A close=[&](I len,DB va){for(I i=0;i<len;++i){I k=i;
while(k&&bd[k-1]>cn[i]){bd[k]=bd[k-1];
--k;
}
bd[k]=cn[i];
}
for(I i=1;i<len;++i)gt[bd[i-1]]=bd[i];
I ds=bd[0],x=ds;
LL cx=pO[x],dc=0;
for(I i=0;i<len-1;++i){I l=succ[x];
if(l==bd[len-1])RET;
I r=gt[l],shift=ds-l;
if(shift<-lo[l*si+r]||shift>hi[l*si+r])RET;
for(I j=0;j<i;++j)if(od[j]>l){I s=od[j],t=gt[s];
if(pref[r*si+t]-pref[r*si+s]!=pref[l*si+t]-pref[l*si+s])RET;
}
od[i]=l;
dc+=(cx-pO[l])*(pP[r]-pP[l]);
cx+=pO[r]-pO[l];
ds+=r-l;
x=r;
}
if(walk.ct+dc>bg)RET;
CD merit=va-sc*(DB(dc)/bg);
if(merit<=bG)RET;
bG=merit;
proposal=p;
A cursor=proposal.BEG()+bd[0];
for(I j=0;j<len-1;++j){I l=od[j];
cursor=COPY(p.BEG()+l,p.BEG()+gt[l],cursor);
}
found=true;
};
CD slack=1.+pick(10)*1.4;
CI maxDepth=sweep%4==0?9:7;
I visit=0,lm=36*span+400;
I branchCap=0;
A grow=[&](A&&self,I len,DB sr)->void{CI x=cn[len-1];
if(len>=3&&(len&1)){succ[x]=cn[0];
CD total=sr+arc[x*si+cn[0]];
if(total>bG-8.)close(len,total);
}
if(len==maxDepth||++visit>=branchCap)RET;
if(len>=3&&sr+credit(x)-credit(cn[0])<-slack*.65)RET;
I CNT=MN(deg[x],len<=2?wd:len<5?6:4);
for(I j=0;j<CNT&&visit<branchCap;++j){CI y=op[x][j];
if(us[y])NEXT;
CD updated=sr+arc[x*si+y];
if(updated+credit(y)-credit(cn[0])<-slack)NEXT;
us[y]=1;
cn[len]=succ[x]=y;
self(self,len+1,updated);
us[y]=0;
}};
for(I i=L;i<=R&&visit<lm;++i){I x=root[i];
branchCap=MN(lm,visit+(maxDepth==9?1300:420));
us[x]=1;
cn[0]=x;
grow(grow,1,0.);
us[x]=0;
if(bG>4.||((i-L)%16==0&&NOW>=endAt))BRK;
}
if(!found)NEXT;
A ca=ev(proposal);
if(ca.ct>bg||ca.f<walk.f-heat/sc)NEXT;
if(ca.f>rb.f-20./sc){walk=ca;
rc(ca);
}}}
if(useSeam&&rb.ct<=bg&&NOW<dd){CI PT=n+1;
CD sc=MX(1.,qS+rb.g);
S::vector<float>val(PT*PT,(rb.g-.002*sc*rb.e)/(n-1));
FOR_U FOR_V val[u*PT+v]=gn[u][v]-.002*sc*rk[u][v];
S::vector<float>sell(PT,-1.e6),buy(PT,-1.e6);
for(I u=0;u<=n;++u)for(I v=0;v<=n;++v)if(u!=v){if(u<n&&v<n&&(a[u].lt>=a[v].gt||a[u].gt+1<a[v].lt||fb[u*n+v]))NEXT;
sell[u]=MX(sell[u],val[u*PT+v]);
buy[v]=MX(buy[v],val[u*PT+v]);
}
for(I u=0;u<=n;++u)for(I v=0;v<=n;++v)val[u*PT+v]-=.46f*(sell[u]+buy[v]);
A tip=[&](C VI&p,I j){RET j==n?n:p[j];
};
A src=[&](C VI&p,I j){RET j?p[j-1]:n;
};
A edge=[&](C VI&p,I j){RET val[src(p,j)*PT+tip(p,j)];
};
ST State{VI p;
LL ct;
DB sr;
I SL;
};
ST Branch{DB key,sr;
LL ct;
I from,l,m,r,SL;
BL operator<(C Branch&x)C{RET key>x.key;
}};
ST Cut{LL out,pin;
I u,v,FW,back;
DB lost;
};
S::vector<Cut>w(n+1);
VI touched(PT*PT,-1);
VD height(PT*PT);
S::vector<State>FR,ly;
S::vector<Branch>heap;
for(I round=0;NOW<dd;++round){CI wd=4+dr(20),repeat=10+dr(12);
CD delay=1.-.005*dr(6);
I root=1+dr(n-1);
for(I i=0;i<6;++i){I j=1+dr(n-1);
if(edge(rb.p,j)<edge(rb.p,root))root=j;
}
CI span=MN(n,15+dr(16<<dr(4)));
I L=S::clamp(root-dr(span),0,n-span),R=L+span;
FR.RD(1);
FR[0]={rb.p,rb.ct,0.,root};
FOR_I ps[rb.p[i]]=i;
DB peak=1.e-6;
I original=src(rb.p,root)*PT+tip(rb.p,root);
touched[original]=round;
height[original]=0.;
for(I DEP=0;DEP<repeat&&!FR.EMP()&&NOW<dd;++DEP){heap.clear();
for(I id=0;id<(I)FR.SZ();++id){CR s=FR[id];
CR p=s.p;
I SL=s.SL;
LL sumO=0,sumP=0;
for(I i=L;i<=R;++i){if(i<R)ps[p[i]]=i;
I u=src(p,i),v=tip(p,i);
w[i]={sumO,sumP,u*PT,v,n,n,val[u*PT+v]};
if(i<R){sumO+=a[v].out;
sumP+=a[v].pin;
w[i].back=i+1-a[v].lt;
w[i].FW=a[v].gt-i-1;
}}
A trial=[&](I l,I m,I r){A&x=w[l];
A&y=w[m];
A&z=w[r];
CLL dc=(z.out-y.out)*(y.pin-x.pin)-(y.out-x.out)*(z.pin-y.pin);
if(s.ct+dc>bg)RET;
CD xy=val[x.u+y.v],yz=val[y.u+z.v],zx=val[z.u+x.v];
DB sr=s.sr+xy+yz+zx-x.lost-y.lost-z.lost-dc*sc*ib;
I weak=x.u+y.v,focus=l;
DB low=xy;
if(yz<low)low=yz,weak=y.u+z.v,focus=r;
if(zx<low)low=zx,weak=z.u+x.v,focus=l+r-m;
DB key=sr-delay*low+.04*(xy+yz+zx-3*low);
if((I)heap.SZ()==wd&&key<=heap[0].key&&sr<=peak)RET;
if(touched[weak]==round&&height[weak]>=sr-1.e-6&&sr<=peak)RET;
touched[weak]=round;
height[weak]=sr;
if(sr>peak){peak=sr;
A od=p;
ROT(od.BEG()+l,od.BEG()+m,od.BEG()+r);
rc(ev(od));
for(I x=l;x<r;++x)ps[p[x]]=x;
}
if((I)heap.SZ()==wd){if(key<=heap[0].key)RET;
S::pop_heap(heap.BEG(),heap.end());
heap.pop_back();
}
heap.PB({key,sr,s.ct+dc,id,l,m,r,focus});
S::push_heap(heap.BEG(),heap.end());
};
A slip=[&](I l,I r,I d){if(l>r)SW(l,r);
if(l<L||r+d>R||l+d>=r)RET;
A&x=w[l];
A&y=w[l+d];
A&z=w[r];
A&a1=w[r+d];
CA bo=y.out-x.out,bp=y.pin-x.pin,fo=a1.out-z.out,fp=a1.pin-z.pin;
LL dc=fo*bp-bo*fp+(fo-bo)*(z.pin-y.pin)+(bp-fp)*(z.out-y.out);
if(s.ct+dc>bg)RET;
I ids[4]={x.u+z.v,a1.u+y.v,z.u+x.v,y.u+a1.v};
I sites[4]={l,l+d,r,r+d};
DB sum=val[ids[0]],low=sum;
I k=0;
for(I h=1;h<4;++h){sum+=val[ids[h]];
if(val[ids[h]]<low)low=val[ids[h]],k=h;
}
CI focus=sites[k],weak=ids[k];
DB sr=s.sr+sum-x.lost-y.lost-z.lost-a1.lost-dc*sc*ib;
DB key=sr-delay*low+.04*(sum-4*low);
if((I)heap.SZ()==wd&&key<=heap[0].key&&sr<=peak)RET;
if(touched[weak]==round&&height[weak]>=sr-1.e-6&&sr<=peak)RET;
for(I i=0;i<d;++i){if(w[l+i].FW<r-l||w[r+i].back<r-l)RET;
for(I v:next[p[l+i]])if(ps[v]>=l+d&&ps[v]<r+d)RET;
for(I v:prev[p[r+i]])if(ps[v]>=l&&ps[v]<r)RET;
}
if(sr>peak){peak=sr;
A od=p;
S::swap_ranges(od.BEG()+l,od.BEG()+l+d,od.BEG()+r);
rc(ev(od));
for(I i=0;i<d;++i)ps[p[l+i]]=l+i,ps[p[r+i]]=r+i;
}
if((I)heap.SZ()==wd){if(key<=heap[0].key)RET;
S::pop_heap(heap.BEG(),heap.end());
heap.pop_back();
}
touched[weak]=round;
height[weak]=sr;
heap.PB({key,sr,s.ct+dc,id,l,-d,r,focus});
S::push_heap(heap.BEG(),heap.end());
};
if(across||!(round%8))for(I j=L;j<=R;++j)if(j!=SL){for(I d=1;d<=3;++d){slip(SL,j,d);
slip(SL-d,j-d,d);
}}
A expand=[&](I l,I m,I bound){for(I r=m+1;r<=bound&&w[r-1].back>=m-l;++r)trial(l,m,r);
};
BL us[501]={};
I lm=R,room=n;
for(I m=SL+1;m<R;++m){room=MN(room,w[m-1].FW);
if(!room)BRK;
for(I u:next[p[m-1]])if(ps[u]<R){us[ps[u]]=true;
lm=MN(lm,ps[u]);
}
if(lm<m)for(lm=m;lm<R&&!us[lm];++lm){}
expand(SL,m,MN(lm,m+room));
}
lm=R;
for(I l=SL-1;l>=L;--l){lm=MN(lm,SL+w[l].FW);
for(I u:next[p[l]])if(ps[u]>=SL)lm=MN(lm,ps[u]);
if(lm<=SL)BRK;
expand(l,SL,lm);
}
I free=n;
lm=L-1;
for(I m=SL-1;m>L;--m){free=MN(free,w[m].back);
if(!free)BRK;
for(I u:prev[p[m]])if(ps[u]>=L){us[ps[u]]=true;
lm=MX(lm,ps[u]);
}
if(lm>=m)for(lm=m-1;lm>=L&&!us[lm];--lm){}
for(I l=m-1;l>lm&&l>=m-free;--l){if(w[l].FW<SL-m)BRK;
trial(l,m,SL);
}}}
ly.RD(heap.SZ());
for(I i=0;i<(I)heap.SZ();++i){A&b=heap[i];
A&child=ly[i];
child={FR[b.from].p,b.ct,b.sr,b.SL};
if(b.m<0)S::swap_ranges(child.p.BEG()+b.l,child.p.BEG()+b.l-b.m,child.p.BEG()+b.r);
else ROT(child.p.BEG()+b.l,child.p.BEG()+b.m,child.p.BEG()+b.r);
}
ly.swap(FR);
if(peak>1.e-5&&DEP>=3)BRK;
}}}
if(anchors&&rb.ct<=bg&&NOW<bandEnd){A gateCycle=[&](rC base,A until,I wd,I DEP,I fan,DB slack,DB pr,I shortest){CI sd=n+1;
CD sc=MX(1.,qS+base.g),unit=sc/bg;
VD w(sd*sd);
VL O(sd),P(sd),potential(sd);
VI low(n),high(n),region(n,-1),dm;
A arc=[&](I i,I j){RET w[i*sd+j];
};
FOR_U{FOR_V w[u*sd+v]=gn[u][v]-.002*sc*rk[u][v];
}
ST Patch{I lt,gt,before,after,hole,key;
LL length,rate;
DB fixed;
};
I cap=MN(7,wd);
S::vector<S::vector<Patch>>pool(n);
ST Choice{float sr=-1e30f;
I patch=-1;
};
S::vector<Choice>matrix(n*n);
S::vector<S::vector<I>>rows(n);
VI previous(n,-1),dirty(n),roots;
VI taboo(n,-1),expires(n,-1),moved;
I stalls=0;
for(I step=0;step<84&&NOW<until;++step){CR p=base.p;
FOR_I{I u=p[i];
ps[u]=i;
O[i+1]=O[i]+a[u].out;
P[i+1]=P[i]+a[u].pin;
potential[u]=O[i]*a[u].pin-P[i+1]*a[u].out;
}
for(I u:p){low[u]=a[u].lt-1;
high[u]=a[u].gt-1;
for(I v:prev[u])low[u]=MX(low[u],ps[v]+1);
for(I v:next[u])high[u]=MN(high[u],ps[v]-1);
}
dm.clear();
roots.clear();
A member=[&](I l,I key,I j){RET p[l+((key>>(j*3))&7)];
};
for(I l=0;l<n;){if(NOW>=until)RET;
if(a[p[l]].lt==a[p[l]].gt){++l;
NEXT;
}
I r=l;
while(r<n&&r-l<cap&&a[p[r]].lt!=a[p[r]].gt)++r;
BL changed=!S::equal(p.BEG()+l,p.BEG()+r,previous.BEG()+l);
for(I i=l;i<r;++i){I u=p[i];
dm.PB(u);
dirty[u]=changed;
region[u]=l;
if(changed)pool[u].clear();
}
if(!changed){l=r+1;
NEXT;
}
I d=r-l,od[8],seen[8][8][8]={};
DB baseline=0;
LL original=0;
I prevNode=l?p[l-1]:n,nextNode=r<n?p[r]:n;
for(I j=0;j<d;++j){od[j]=j;
I u=p[l+j];
baseline+=arc(j?p[l+j-1]:prevNode,u);
original+=(O[l+j]-O[l])*a[u].pin;
}
baseline+=arc(p[r-1],nextNode);
do{I key=0,wrong=0,before=prevNode;
LL sum=0,dc=-original;
DB va=-baseline;
for(I j=0;j<d;++j){key|=od[j]<<(3*j);
I u=p[l+od[j]];
if(low[u]>l+j||high[u]<l+j)++wrong;
va+=arc(before,u);
before=u;
dc+=sum*a[u].pin;
sum+=a[u].out;
}
if(wrong>1)NEXT;
va+=arc(before,nextNode)-unit*pr*dc;
LL length=0,rate=0;
for(I j=0;j<d;++j){I u=p[l+od[j]];
rate+=a[u].pin;
if(!wrong||low[u]>l+j||high[u]<l+j){I b=j?p[l+od[j-1]]:prevNode,e=j+1==d?nextNode:p[l+od[j+1]];
DB f=va-arc(b,u)-arc(u,e);
A&opts=pool[u];
I&known=seen[od[j]][j?od[j-1]:d][j+1==d?d:od[j+1]];
if(!known){opts.PB({l,r,b,e,l+j,key,length,rate,f});
known=I(opts.SZ());
}
else if(f>opts[known-1].fixed)opts[known-1]={l,r,b,e,l+j,key,length,rate,f};
}
length+=a[u].out;
}}
while(S::next_permutation(od,od+d));
l=r+1;
}
for(I u:dm){if(NOW>=until)RET;
A&row=rows[u];
row.clear();
A choices=matrix.data()+u*n;
for(I v:dm){A&c=choices[v];
if(region[u]==region[v]||region[v]>high[u]||region[v]+cap-1<low[u]){c={};
NEXT;
}
if(dirty[u]||dirty[v]){c={};
LL dx=a[u].out-a[v].out,dy=a[u].pin-a[v].pin;
for(I h=0;h<I(pool[v].SZ());++h){CR b=pool[v][h];
if(b.hole<low[u]||b.hole>high[u])NEXT;
LL dc=dy*(O[b.lt]+b.length)-dx*(P[b.lt]+b.rate)-potential[u]+potential[v];
DB val=b.fixed+arc(b.before,u)+arc(u,b.after)-pr*unit*dc;
if(val>c.sr)c={float(val),h};
}}
if(c.patch>=0)row.PB(v);
}
I take=MN(fan,I(row.SZ()));
S::partial_sort(row.BEG(),row.BEG()+take,row.end(),[&](I i,I j){RET choices[i].sr>choices[j].sr;});
row.RD(take);
if(take&&choices[row[0]].sr>-slack)roots.PB(u);
}
I path[9],ticks=0;
DB bs=-12;
rC keeper;
VB us(n);
A close=[&](I k,DB merit){if(merit<bs-3.)RET;
A trial=p;
for(I i=0;i<k;++i){I u=path[i],v=path[(i+1)%k];
CR b=pool[v][matrix[u*n+v].patch];
for(I x=b.lt;x<b.gt;++x)trial[x]=x==b.hole?u:member(b.lt,b.key,x-b.lt);
}
A c=ev(trial);
if(c.ct>bg||c.f<=base.f+bs/sc+1e-12)RET;
if(c.f<=rb.f+1e-12){for(I j=0;j<k;++j){I u=path[j],v=path[(j+1)%k];
if(expires[u]>=step&&taboo[u]==region[v])RET;
}}
FOR_I if(ps[i]+1<a[i].lt||ps[i]+1>a[i].gt)RET;
for(A[u,v]:edges)if(ps[u]>=ps[v])RET;
keeper=c;
moved.assign(path,path+k);
bs=(c.f-base.f)*sc;
};
BL timed=false;
A extend=[&](A&&self,I len,DB merit)->void{if(!(++ticks&127)&&NOW>=until){timed=true;
RET;
}
I u=path[len-1];
A row=matrix.data()+u*n;
if(len>=shortest&&row[path[0]].patch>=0)close(len,merit+row[path[0]].sr);
if(len>=DEP||len>=7)RET;
for(I v:rows[u]){if(us[region[v]])NEXT;
DB total=merit+row[v].sr;
if(total<-slack||timed)BRK;
us[region[v]]=1;
path[len]=v;
self(self,len+1,total);
us[region[v]]=0;
}};
for(I u:roots){if(timed)BRK;
path[0]=u;
us[region[u]]=1;
extend(extend,1,0.);
us[region[u]]=0;
}
if(keeper.p.EMP())BRK;
if(keeper.f>rb.f+1e-12){rc(keeper);
stalls=0;
}
else if(++stalls>=14||keeper.f<rb.f-35./sc)BRK;
for(I u:moved){taboo[u]=region[u];
expires[u]=step+4;
}
previous=p;
base=keeper;
}};
CA ringStop=MN(bandEnd,NOW+MS(200));
gateCycle(rb,ringStop,6,6,10,5.,1.,2);
}
if(useBand&&rb.ct<=bg){using Mask=U LL;
constexpr I D=37,beam=40;
ST State{Mask rem;
I tail,from,pos;
LL out,pin;
DB va;
};
S::vector<State>stages[D];
VI who(n),mark(n+1),SL(8192),us(8192);
S::vector<Mask>ac(n+1),expired(n+1);
I epoch=0;
VI donor(n,-1);
for(I turn=1;NOW<bandEnd;++turn){CB rev=dr(2);
A p=rb.p;
if(rev)S::reverse(p.BEG(),p.end());
CD sc=MX(1.,qS+rb.g),unit=.5*sc*ib;
CI k=MN(n,D-1);
I span=MN(n,k+dr(k*(1<<dr(3))));
I L=dr(n-span+1),R=L+span;
A edge=[&](I i,I j){if(!i||j==n)RET 0.;
I u=p[i-1],v=p[j];
if(rev)SW(u,v);
RET gn[u][v]-.002*sc*rk[u][v];
};
I b[D]={L};
b[k]=R;
I firstCut=1;
if(evolve&&dr(100)<70){I id=partner(rb);
if(id>=0){CR q=pool[id].p;
if(rev){donor[q.FR()]=-1;
for(I i=1;i<n;++i)donor[q[i]]=q[i-1];
}
else{donor[q.back()]=-1;
for(I i=1;i<n;++i)donor[q[i-1]]=q[i];
}
for(I i=L;i<R;++i)ps[p[i]]=i;
S::vector<S::pair<DB,I>>choices;
for(I x=L+1;x<R;++x){I v=donor[p[x-1]];
if(v<0)NEXT;
I y=ps[v];
if(y<=L||y>=R||p[y]!=v||x==y)NEXT;
DB va=edge(x,y)-.5*(edge(x,x)+edge(y,y))+.01*dr(600);
choices.EP(-va,x);
}
I CNT=MN(13,I(choices.SZ()));
S::partial_sort(choices.BEG(),choices.BEG()+CNT,choices.end());
for(I j=0;j<CNT&&firstCut+2<k;++j){I x=choices[j].second,y=ps[donor[p[x-1]]];
for(I z:{x,y})if(mark[z]!=turn)b[firstCut++]=z,mark[z]=turn;
if(!dr(3)){I z=dr(2)?x-1-dr(5):y+1+dr(5);
if(z>L&&z<R&&mark[z]!=turn)b[firstCut++]=z,mark[z]=turn;
}}}}
for(I t=firstCut;t<k;++t){I x=-1;
for(I c=0;c<4;++c){I y=1+L+dr(span-1);
if(mark[y]!=turn&&(x<0||edge(y,y)<edge(x,x)))x=y;
}
if(x<0){do x=1+L+dr(span-1);
while(mark[x]==turn);
}
mark[x]=turn;
b[t]=x;
}
SORT(b+1,b+k);
I lo[D]={},hi[D],wd[D]={};
Mask need[D]={};
LL out[D]={},pin[D]={},po[D]={},pp[D]={};
FOR_I ps[p[i]]=i;
for(I x=0;x<k;++x){hi[x]=R;
wd[x]=b[x+1]-b[x];
for(I i=b[x];i<b[x+1];++i){I u=p[i];
who[u]=x;
lo[x]=MX(lo[x],(rev?n-a[u].gt:a[u].lt-1)-i+b[x]);
hi[x]=MN(hi[x],(rev?n-a[u].lt:a[u].gt-1)-i+b[x]);
out[x]+=a[u].out;
pin[x]+=a[u].pin;
for(I v:(rev?next[u]:prev[u]))if(ps[v]>=L&&who[v]!=x)need[x]|=1ull<<who[v];
}
if(rev)SW(out[x],pin[x]);
po[x+1]=po[x]+out[x];
pp[x+1]=pp[x]+pin[x];
}
for(I i=L;i<=R;++i)ac[i]=expired[i]=0;
for(I x=0;x<k;++x){for(Mask r=need[x];r;r&=r-1){I y=__builtin_ctzll(r);
lo[x]=MX(lo[x],lo[y]+wd[y]);
}}
for(I x=k-1;x>=0;--x){for(Mask r=need[x];r;r&=r-1){I y=__builtin_ctzll(r);
hi[y]=MN(hi[y],hi[x]-wd[y]);
}
ac[MX(L,lo[x])]|=1ull<<x;
if(hi[x]<R)expired[hi[x]+1]|=1ull<<x;
}
for(I i=L+1;i<=R;++i){expired[i]|=expired[i-1];
ac[i]=(ac[i]|ac[i-1])&~expired[i];
}
DB s[D][D],bridge[D][D];
Mask allow[D]={};
for(I i=0;i<=k;++i){I lt=i==k?L:b[i+1];
for(I j=0;j<=k;++j){s[i][j]=edge(lt,b[j])-.5*edge(lt,lt)-.5*edge(b[j],b[j]);
if(s[i][j]>=-30.)allow[i]|=1ull<<j;
bridge[i][j]=.1*MX(-60.,s[i][j]);
}}
stages[0]={{(1ull<<k)-1,k,0,L,0,0,0.}};
for(I t=0;t<k;++t){A&q=stages[t+1];
q.clear();
++epoch;
for(I j=0;j<I(stages[t].SZ());++j){CR h=stages[t][j];
Mask opt=h.rem&ac[h.pos];
if(k-t>8)opt&=allow[h.tail]|(-h.rem&h.rem);
for(Mask r=opt;r;r&=r-1){I x=__builtin_ctzll(r),at=h.pos+wd[x];
if((need[x]&h.rem)||(expired[at]&h.rem&~(1ull<<x)))NEXT;
DB v=h.va+s[h.tail][x]-unit*((h.out-po[x])*pin[x]-(h.pin-pp[x])*out[x]);
I first=__builtin_ctzll(h.rem);
if(t+1==k)v+=s[x][k]-bridge[h.tail][x]-bridge[x][k];
else if(x==first)v-=bridge[h.tail][x];
else{I before=63-__builtin_clzll(h.rem&((1ull<<x)-1));
I after=__builtin_ctzll((h.rem|(1ull<<k))&(-2ull<<x));
v+=bridge[x][first]+bridge[before][after]-bridge[h.tail][first]-bridge[before][x]-bridge[x][after];
}
Mask key=h.rem*56+x;
I id=(key^(key>>18)^(key>>36))&8191;
if(us[id]!=epoch||q[SL[id]].tail!=x||q[SL[id]].rem!=(h.rem^(1ull<<x))){us[id]=epoch;
SL[id]=I(q.SZ());
q.EP();
}
else if(q[SL[id]].va>=v)NEXT;
q[SL[id]]={h.rem^(1ull<<x),x,j,at,h.out+out[x],h.pin+pin[x],v};
}}
if(I(q.SZ())>beam){S::nth_element(q.BEG(),q.BEG()+beam,q.end(),[](A&x,A&y){RET x.va>y.va;});
q.RD(beam);
}}
A&finals=stages[k];
I id=-1;
for(I i=0;i<I(finals.SZ());++i)if(finals[i].va>1e-8&&(id<0||finals[i].va>finals[id].va))id=i;
if(id<0)NEXT;
A trial=p;
A dst=trial.BEG()+R;
for(I i=k;i>0;--i){CR h=stages[i][id];
I x=h.tail;
dst=S::copy_backward(p.BEG()+b[x],p.BEG()+b[x+1],dst);
id=h.from;
}
if(rev)S::reverse(trial.BEG(),trial.end());
rc(ev(trial));
}}
for(I u:rb.p)COUT<<u+1<<' ';
COUT<<'\n';
RET 0;
}
if(n<=32&&!bs.EMP()){A lM=[&](C VI&od,LL&ct,DB&g,DB&e){VI pos;
measure(od,pos,ct,g,e);
if(ct>bg)RET false;
FOR_U{if(pos[u]+1<a[u].lt||pos[u]+1>a[u].gt)RET false;
}
FOR_U{for(I v:next[u])if(pos[u]>=pos[v])RET false;
}
RET true;
};
VI cb=bs;
LL cc=0;
DB cg=0,cr=0;
if(lM(cb,cc,cg,cr)){DB cv=ob(cc,cg,cr);
for(I pass=0;pass<4;++pass){DB pv=cv;
VI passBest=cb;
for(I l=0;l<n;++l){for(I mid=l+1;mid<n;++mid){for(I r=mid+1;r<=n;++r){VI ca=cb;
ROT(ca.BEG()+l,ca.BEG()+mid,ca.BEG()+r);
LL candidateCost=0;
DB candidateGain=0,candidateRisk=0;
if(!lM(ca,candidateCost,candidateGain,candidateRisk))NEXT;
CD va=ob(candidateCost,candidateGain,candidateRisk);
if(va>pv+1e-12){pv=va;
passBest=S::move(ca);
}}}}
if(pv<=cv+1e-12)BRK;
cb=S::move(passBest);
cv=pv;
lM(cb,cc,cg,cr);
bs=cb;
}}}
for(I u:bs)COUT<<u+1<<' ';
COUT<<'\n';
}
