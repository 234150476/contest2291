#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Item { double q; int out; int pin, pout; int l, r; };
struct Candidate { vector<int> p; ll cost; double g, e, f; };
int main(){
    using Timer=chrono::steady_clock;
    auto stop=Timer::now()+chrono::milliseconds(2100);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; ll L0, B;
    if(!(cin >> n >> L0 >> B)) return 0;
    vector<Item> a(n);
    double Q = 0;
    for(int i=0;i<n;i++){ cin >> a[i].q >> a[i].out >> a[i].pin >> a[i].pout; Q += a[i].q; }
    vector<double> S((size_t)n*n), R((size_t)n*n);
    for(double &x:S) cin >> x;
    for(double &x:R) cin >> x;
    int m; cin >> m;
    vector<vector<int>> adj(n);
    vector<int> indeg0(n,0);
    vector<unsigned char> edge((size_t)n*n,0);
    for(int z=0;z<m;z++){
        int u,v; cin >> u >> v; --u; --v;
        adj[u].push_back(v); indeg0[v]++; edge[(size_t)u*n+v]=1;
    }
    for(int i=0;i<n;i++) cin >> a[i].l >> a[i].r;
    vector<int> d=indeg0, topo; topo.reserve(n); queue<int> qu;
    for(int i=0;i<n;i++) if(!d[i]) qu.push(i);
    while(!qu.empty()){
        int u=qu.front(); qu.pop(); topo.push_back(u);
        for(int v:adj[u]) if(--d[v]==0) qu.push(v);
    }
    if((int)topo.size()!=n){ for(int i=1;i<=n;i++) cout<<i<<(i==n?'\n':' '); return 0; }
    for(int u:topo) for(int v:adj[u]) a[v].l=max(a[v].l,a[u].l+1);
    for(int z=n-1;z>=0;z--){ int u=topo[z]; for(int v:adj[u]) a[u].r=min(a[u].r,a[v].r-1); }
    mt19937 rng(2291);
    auto rnd=[&](){ return rng()*(1.0/4294967296.0); };
    auto measure=[&](const vector<int>& p){
        Candidate c; c.p=p; c.cost=0; c.g=0; c.e=0;
        ll pref=0;
        for(int k=0;k<n;k++){
            int u=p[k];
            c.cost+=(ll)a[u].pin*(L0+pref)+(ll)a[u].pout*a[u].out;
            pref+=a[u].out;
            if(k+1<n){ int v=p[k+1]; c.g+=S[(size_t)u*n+v]; c.e+=R[(size_t)u*n+v]; }
        }
        double qg=Q+c.g;
        double upper=Q+100.0*(n-1);
        double qlog=(upper<=1e-12?0.0:(qg<=1e-12?-60.0:log(qg)));
        c.f=qlog-(double)c.cost/(double)B-0.002*c.e;
        return c;
    };
    vector<Candidate> starts;
    vector<vector<int>> seen;
    int attempts=48;
    for(int at=0;at<attempts;at++){
        vector<int> deg=indeg0, p; p.reserve(n); int prev=-1; bool ok=true;
        double beta=0.5*(at%12);
        for(int pos=1;pos<=n;pos++){
            int best=-1; double bestKey=1e100;
            for(int i=0;i<n;i++) if(deg[i]==0 && a[i].l<=pos && pos<=a[i].r){
                double ratio=(double)a[i].out/a[i].pin;
                double key=(a[i].r-pos)+beta*log1p(ratio)+0.25*rnd();
                if(prev>=0 && at>0) key+=(at%4)*(R[prev*n+i]-0.02*S[prev*n+i]);
                if(key<bestKey){ bestKey=key; best=i; }
            }
            if(best<0){ ok=false; break; }
            p.push_back(best); deg[best]=-1;
            for(int v:adj[best]) --deg[v];
            prev=best;
        }
        if(!ok) continue;
        bool duplicate=false;
        for(const auto &old:seen) if(old==p){ duplicate=true; break; }
        if(duplicate) continue;
        seen.push_back(p);
        starts.push_back(measure(p));
    }
    if(starts.empty()){
        vector<int> p=topo;
        for(int i=0;i<n;i++) if(a[p[i]].l>i+1 || a[p[i]].r<i+1){
            vector<int> cur; vector<int> deg=indeg0; bool ok=true;
            for(int pos=1;pos<=n;pos++){
                int best=-1;
                for(int u=0;u<n;u++) if(deg[u]==0 && a[u].l<=pos && pos<=a[u].r){best=u;break;}
                if(best<0){ok=false;break;} cur.push_back(best);deg[best]=-1;for(int v:adj[best])--deg[v];
            }
            if(ok) p=cur;
            break;
        }
        starts.push_back(measure(p));
    }
    sort(starts.begin(),starts.end(),[&](const Candidate& x,const Candidate& y){
        if((x.cost<=B)!=(y.cost<=B)) return x.cost<=B;
        return x.cost>B ? x.cost<y.cost : x.f>y.f;
    });
    Candidate best=starts.front();
    auto record=[&](const Candidate& c){
        if(best.cost>B ? c.cost<best.cost : (c.cost<=B && c.f>best.f+1e-12)) best=c;
    };
    if(n<=9){
        vector<int> p(n),pos(n);
        iota(p.begin(),p.end(),0);
        do {
            bool ok=true;
            for(int i=0;i<n;i++){
                int u=p[i]; pos[u]=i;
                if(i+1<a[u].l || i+1>a[u].r) {ok=false; break;}
            }
            if(!ok) continue;
            for(int u=0;u<n;u++) for(int v:adj[u]) if(pos[u]>=pos[v]) ok=false;
            if(ok) record(measure(p));
        } while(next_permutation(p.begin(),p.end()));
    }
    // Exchange two consecutive segments, preserving their internal order.
    auto moveBlock=[&](Candidate& c,int l,int mid,int r,double temp){
        auto& p=c.p;
        ll oa=0,ob=0,pa=0,pb=0;
        for(int i=l;i<mid;i++){
            int u=p[i]; if(i+1+r-mid>a[u].r) return;
            oa+=a[u].out; pa+=a[u].pin;
        }
        for(int j=mid;j<r;j++){
            int v=p[j]; if(j+1-(mid-l)<a[v].l) return;
            for(int i=l;i<mid;i++) if(edge[p[i]*n+v]) return;
            ob+=a[v].out; pb+=a[v].pin;
        }
        ll dc=ob*pa-oa*pb;
        if(c.cost<=B && c.cost+dc>B) return;
        auto change=[&](const vector<double>& w){
            auto val=[&](int x,int y){return w[p[x]*n+p[y]];};
            double z=val(r-1,l)-val(mid-1,mid);
            if(l) z+=val(l-1,mid)-val(l-1,l);
            if(r<n) z+=val(mid-1,r)-val(r-1,r);
            return z;
        };
        double dg=change(S),de=change(R);
        double delta=log(max(1e-24,Q+c.g+dg))-log(max(1e-24,Q+c.g))-double(dc)/B-.002*de;
        double accept=c.cost>B ? -double(dc)/B : delta;
        if(accept<0 && rnd()>=exp(accept/temp)) return;
        rotate(p.begin()+l,p.begin()+mid,p.begin()+r);
        c.cost+=dc; c.f+=delta; c.g+=dg; c.e+=de;
        record(c);
    };
    for(int run=0;n>9 && Timer::now()<stop;run++){
        Candidate c=run%4==3 ? starts[rng()%starts.size()] : best;
        int batch=10*n+200;
        for(int phase=0;phase<100 && Timer::now()<stop;phase++){
            double temp=(run%2?.12:.38)*pow(.002,phase/99.0)/n;
            for(int it=0;it<batch;it++){
                int k=1+(rng()%3==0 ? rng()%min(8,n-1) : 0);
                int gap=1+rng()%min(n-k,(rng()%3==0 ? n : 18));
                int l=rng()%(n-k-gap+1);
                moveBlock(c,l,l+((rng()&1)?k:gap),l+k+gap,temp);
            }
        }
    }
    for(int i=0;i<n;i++) cout<<best.p[i]+1<<(i+1==n?'\n':' ');
}
