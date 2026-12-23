// Enumerate simple graphs up to isomorphism, retaining labelled extension counts.
// C++17. Run without arguments for orders 2 through 9.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;
using Mask = uint64_t;
constexpr int MAXN=9;
int pc(Mask x) { return __builtin_popcountll(x); }
int bit(int i,int j) { if(i>j) swap(i,j); return j*(j-1)/2+i; }
Mask edge(int i,int j) { return Mask(1)<<bit(i,j); }
struct Canon {
    int n,adj[MAXN]{},ord[MAXN]{};
    Mask best=~Mask(0);
    // Equitable refinement. Individualize one vertex in the first nonsingleton
    // colour class. Twin vertices lead to identical labelled adjacency strings.
    void go(int *cells,int nc) {
        while(nc<n){
            int out[MAXN],m=0;
            for(int j=0;j<nc;j++){
                if(!(cells[j]&(cells[j]-1))) {out[m++]=cells[j];continue;}
                pair<Mask,int> codes[MAXN]; int len=0;
                for(int a=cells[j];a;a&=a-1){
                    int i=__builtin_ctz(a); Mask key=0;
                    for(int c=0;c<nc;c++) key=(key<<4)+pc(adj[i]&cells[c]);
                    codes[len++]={key,i};
                }
                for(int t=1;t<len;t++){
                    auto item=codes[t];int r=t;
                    while(r && codes[r-1]>item){codes[r]=codes[r-1];--r;}
                    codes[r]=item;
                }
                for(int t=0;t<len;t++){
                    if(!t || codes[t].first!=codes[t-1].first) out[m++]=0;
                    out[m-1]|=1<<codes[t].second;
                }
            }
            if(m==nc)break;
            copy(out,out+m,cells);nc=m;
        }
        if(nc==n){
            Mask code=0;
            for(int j=0;j<n;j++){
                ord[j]=__builtin_ctz(cells[j]);
                for(int i=0;i<j;i++) if(adj[ord[j]]&cells[i]) code|=edge(i,j);
            }
            best=min(best,code);return;
        }
        int pos=0;while(pc(cells[pos])==1)pos++;
        int used=0;
        for(int a=cells[pos];a;a&=a-1){
            int i=__builtin_ctz(a);bool twin=false;
            for(int b=used;b;b&=b-1){
                int j=__builtin_ctz(b);
                if(!((adj[i]^adj[j])&~((1<<i)|(1<<j)))) {twin=true;break;}
            }
            if(twin)continue;
            used|=1<<i;
            int next[MAXN];
            copy(cells,cells+pos,next);next[pos]=1<<i;next[pos+1]=cells[pos]^(1<<i);
            copy(cells+pos+1,cells+nc,next+pos+2);go(next,nc+1);
        }
    }
    Mask operator()(Mask g,int size){
        n=size;int cells[MAXN]={ (1<<n)-1 };
        for(int j=1;j<n;j++)for(int i=0;i<j;i++)if(g&edge(i,j)) {
            adj[i]|=1<<j;adj[j]|=1<<i;
        }
        go(cells,1);return best;
    }
};
vector<Mask> extend(const vector<Mask>&prev,int n) {
    unordered_set<Mask> forms;
    for(Mask g:prev){
        int deg[MAXN]={};
        for(int j=1;j<n-1;j++)for(int i=0;i<j;i++) if(g&edge(i,j)){deg[i]++;deg[j]++;}
        for(int y=0;y<(1<<(n-1));y++){
            int mind=pc(y);bool ok=true;
            for(int i=0;i<n-1;i++) if(deg[i]+((y>>i)&1)<mind){ok=false;break;}
            if(ok) forms.insert(Canon{}(g|(Mask(y)<<bit(0,n-1)),n));
        }
    }
    vector<Mask> all(forms.begin(),forms.end());
    sort(all.begin(),all.end(),[](Mask a,Mask b){return pc(a)>pc(b)||(pc(a)==pc(b)&&a<b);});
    return all;
}
int main(int argc,char**argv){
    int limit=argc==2?stoi(argv[1]):MAXN;
    if(limit<2||limit>MAXN)return 2;
    vector<Mask> all={0};
    int census[]={1,1,2,4,11,34,156,1044,12346,274668};
    cout<<"n,k,l,deficit,classes,min_single,min_full,full_minimizers,model_classes,nonmodel_ties,model_min,model_max,example_mask\n";
    for(int n=2;n<=limit;n++){
        all=extend(all,n);int N=all.size(),B=n*(n-1)/2;
        cerr<<"n="<<n<<"  isomorphism classes="<<N<<endl;
        assert(N==census[n]);
        unordered_map<Mask,int> index;for(int i=0;i<N;i++)index[all[i]]=i;
        vector<vector<int>> plus(N);
        vector<Mask> cl(1<<n,0),stars(n,0);
        for(int j=1;j<n;j++)for(int i=0;i<j;i++){
            stars[i]|=edge(i,j);stars[j]|=edge(i,j);
            for(int x=0;x<(1<<n);x++) if((x>>j&1)&&(x>>i&1))cl[x]|=edge(i,j);
        }
        vector<array<int,MAXN+1>> mx(N);
        for(int i=0;i<N;i++){
            Mask g=all[i];
            for(int x=1;x<(1<<n);x++)mx[i][pc(x)]=max(mx[i][pc(x)],pc(g&cl[x]));
            for(int j=0;j<B;j++)if(!(g>>j&1))plus[i].push_back(index.at(Canon{}(g|(Mask(1)<<j),n)));
        }
        for(int k=1;k<=n;k++)for(int l=0;l<2*k;l++){
            int R=k*n-l;
            if(R>B)continue;
            vector<Mask> ways(N),mn(R+1,~Mask(0)),modelmin=mn,modelmax(R+1),ex(R+1);
            vector<int> num(R+1),addmin(R+1,B+1),ties(R+1),models(R+1),extra(R+1);
            for(int i=0;i<N;i++){
                int m=pc(all[i]),t=R-m;if(t<0)continue;
                bool ok=true;for(int j=2;j<=n;j++)if(mx[i][j]>k*j-l){ok=false;break;}
                if(!ok)continue;
                int add=0;Mask total=0;
                for(int j:plus[i]) if(ways[j]){add++;total+=ways[j];}
                if(t){
                    assert(total && total%t==0);ways[i]=total/t;
                }else ways[i]=1;
                num[t]++;addmin[t]=min(addmin[t],add);
                int q=(t+k-1)/k,s=n-q,u=k*q-t;
                bool model=false;
                if(s>=2 && mx[i][s]==k*s-l)for(int x=1;x<(1<<n);x++){
                    if(pc(x)!=s||pc(all[i]&cl[x])!=k*s-l)continue;
                    Mask rem=all[i]&~cl[x];
                    if(!rem){model=true;break;}
                    for(int v=0;v<n;v++)if(!(x>>v&1)&&pc(rem&stars[v]&cl[x|(1<<v)])==u)model=true;
                    if(model)break;
                }
                if(model){models[t]++;modelmin[t]=min(modelmin[t],ways[i]);modelmax[t]=max(modelmax[t],ways[i]);}
                if(ways[i]<mn[t]) {mn[t]=ways[i];ties[t]=extra[t]=0;ex[t]=all[i];}
                if(ways[i]==mn[t]){ties[t]++; if(!model)extra[t]++;}
            }
            for(int t=0;t<=R;t++){
                int s=n-(t+k-1)/k;
                int surplus=s>=2?max(0,s*(s-1)/2-k*s+l):0;
                assert(num[t]>0 && addmin[t]==B-(R-t)-surplus);
                if(models[t])assert(modelmin[t]==modelmax[t]);
                cout<<n<<','<<k<<','<<l<<','<<t<<','<<num[t]<<','<<addmin[t]<<','<<mn[t]<<','
                    <<ties[t]<<','<<models[t]<<','<<extra[t]<<','<<(models[t]?modelmin[t]:0)<<','
                    <<modelmax[t]<<','<<ex[t]<<'\n';
            }
        }
    }
}
