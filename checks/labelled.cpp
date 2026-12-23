// Independent bitmask census. Every labelled d-uniform family is generated.
// Uses no isomorphism reduction, block decomposition, or orientation algorithm.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;
int pc(unsigned x){return __builtin_popcount(x);}
int main(){
    cout<<"d,n,k,l,deficit,labelled_sparse,min_single,min_full,full_minimizers,models,model_min,model_max,nonmodel_ties\n";
    for(int d=2;d<=5;d++)for(int n=d+1;n<=7;n++){
        vector<unsigned> edges;
        for(unsigned a=1;a<(1u<<n);a++)if(pc(a)==d)edges.push_back(a);
        int b=edges.size();if(b>21)continue;
        unsigned end=1u<<b;
        vector<vector<unsigned>> inside(n+1);
        for(unsigned a=1;a<(1u<<n);a++)if(pc(a)>=d){
            unsigned z=0;for(int j=0;j<b;j++) if(!(edges[j]&~a))z|=1u<<j;
            inside[pc(a)].push_back(z);
        }
        vector<vector<unsigned char>> mx(n+1,vector<unsigned char>(end));
        vector<unsigned char> size(end);
        for(unsigned g=0;g<end;g++){
            size[g]=pc(g);
            for(int i=d;i<=n;i++)for(unsigned m:inside[i])if(pc(g&m)>mx[i][g])mx[i][g]=pc(g&m);
        }
        for(int k=1;k<=b;k++)for(int l=0;l<d*k;l++){
            int R=k*n-l;if(R>b)continue;
            const int inf=100000000;
            vector<int> w(end),a(R+1,b+1),low(R+1,inf),count(R+1),mod(R+1),mi(R+1,inf),
                ma(R+1),ties(R+1),non(R+1);
            for(int g=int(end)-1;g>=0;g--){
                int t=R-size[g];if(t<0)continue;
                bool ok=true;
                for(int i=d;i<n;i++)if(mx[i][g]>k*i-l){ok=false;break;}
                if(!ok)continue;
                count[t]++;
                int aug=0,sum=0;
                for(unsigned x=(end-1)^g;x;x&=x-1){
                    int h=g|(x&-x);sum+=w[h];aug+=bool(w[h]);
                }
                if(t){assert(sum>0 && sum%t==0);w[g]=sum/t;}else w[g]=1;
                a[t]=min(a[t],aug);
                int q=(t+k-1)/k,s=n-q,u=q*k-t;bool model=false;
                if(s>=d&&mx[s][g]==k*s-l){
                    for(unsigned root:inside[s]){
                        unsigned outside=g&~root;
                        if(pc(outside)!=u)continue;
                        if(!u){model=true;break;}
                        unsigned C=0;
                        for(unsigned x=root;x;x&=x-1)C|=edges[__builtin_ctz(x)];
                        unsigned vertices=0;
                        for(unsigned x=outside;x;x&=x-1)vertices|=edges[__builtin_ctz(x)];
                        if(pc(vertices&~C)==1){model=true;break;}
                    }
                }
                if(model){mod[t]++;mi[t]=min(mi[t],w[g]);ma[t]=max(ma[t],w[g]);}
                if(w[g]<low[t]){low[t]=w[g];ties[t]=non[t]=0;}
                if(w[g]==low[t]){ties[t]++;non[t]+=!model;}
            }
            for(int t=0;t<=R;t++){
                int s=n-(t+k-1)/k;
                int surplus=(s<d?0:max(0,pc(inside[s].front())-k*s+l));
                assert(a[t]==b-(R-t)-surplus);
                cout<<d<<','<<n<<','<<k<<','<<l<<','<<t<<','<<count[t]<<','<<a[t]<<','<<low[t]<<','
                    <<ties[t]<<','<<mod[t]<<','<<(mod[t]?mi[t]:0)<<','<<ma[t]<<','<<non[t]<<'\n';
            }
        }
    }
}
