"""Check the published CSVs and independently compute small graph model counts."""
from collections import defaultdict
from csv import DictReader
from itertools import combinations
from math import comb
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
def rows(name):
    with (ROOT / 'data' / name).open(encoding='utf8') as f:
        for row in DictReader(f):
            yield tuple(map(int, row.values()))

def model(n,k,l,t):
    """Coefficient formula, counting final edge sets. Exponential in q, not in n^2."""
    q=(t+k-1)//k
    s=n-q
    u=k*q-t
    pairs=[(1<<i)|(1<<j) for i,j in combinations(range(q),2)]
    subs=range(1,1<<q)
    ans=0
    for h in range(1<<len(pairs)):
        H=[e for j,e in enumerate(pairs) if h>>j&1]
        used={a:sum(e&a==e for e in H) for a in subs}
        if any(used[a]>k*a.bit_count()-l for a in subs if a.bit_count()>=2):
            continue
        good=[j for j in range(1<<q)
              if all(used[a]+(a&j).bit_count()<=k*(a.bit_count()+1)-l for a in subs)]
        poly={(0,)*q:1}
        for c in range(s):
            nxt=defaultdict(int)
            for j in good:
                if c<u and not j&1:continue
                for r,v in poly.items():
                    b=tuple(x+((j>>i)&1) for i,x in enumerate(r))
                    if max(b)<=k and sum(b)<=k*q-len(H):nxt[b]+=v
            poly=nxt
        for r,v in poly.items():
            if sum(r)+len(H)!=k*q:continue
            if all(used[a]+sum(x for i,x in enumerate(r) if a>>i&1)<=k*a.bit_count() for a in subs):
                ans+=v
    return ans

def nine_vertex_demo():
    """Test every possible first edge and every unordered triple from scratch."""
    pairs=list(combinations(range(9),2))
    tests=[(sum(1<<j for j,(a,b) in enumerate(pairs) if (X>>a)&(X>>b)&1),
            2*X.bit_count()-3) for X in range(512) if X.bit_count()>=2]
    def sparse(g):
        return all((g&mask).bit_count()<=bound for mask,bound in tests)
    core={(0,1)}|{(v,w) for v in [0,1] for w in range(2,7)}
    for extra in [(0,7),(7,8)]:
        g=sum(1<<pairs.index(e) for e in core|{extra})
        assert g.bit_count()==12 and sparse(g)
        missing=[1<<j for j in range(36) if not g>>j&1]
        yield (sum(sparse(g|x) for x in missing),
               sum(sparse(g|x|y|z) for x,y,z in combinations(missing,3)))

def check():
    graph={}
    totalg=posg=hits=0
    for n,k,l,t,c,a,b,w,m,extra,lo,hi,ex in rows('graphs.csv'):
        graph[n,k,l,t]=(a,b)
        s=n-(t+k-1)//k
        assert a==comb(n,2)-(k*n-l-t)-(max(0,comb(s,2)-k*s+l) if s>=2 else 0)
        if m:assert b==lo==hi
        if t and s>=2 and comb(s,2)>k*s-l:
            totalg+=1
            assert m==w and extra==0
            if k>=2:posg+=1
            if (t+k-1)//k<=3:
                assert model(n,k,l,t)==b
                hits+=1
            if t<=k:assert b==comb(n-1-k+t,t)
            if (k,l)==(2,3) and t==3:assert b==n*comb(n-2,2)
            if (k,l)==(2,3) and t==4:assert b*4==s*s*(s-1)*(s+3)
    print('Graph parameter rows:',len(graph))
    print('Positive-surplus, positive-deficit rows:',totalg,'including k>=2:',posg)
    print('Independent polynomial checks:',hits)
    sizes=set()
    overlaps=hyp=posh=0
    for d,n,k,l,t,c,a,b,w,m,lo,hi,extra in rows('labelled.csv'):
        sizes.add((d,n))
        s=n-(t+k-1)//k
        assert a==comb(n,d)-(k*n-l-t)-(max(0,comb(s,d)-k*s+l) if s>=d else 0)
        if d==2:
            assert graph[n,k,l,t]==(a,b)
            overlaps+=1
        else:
            hyp+=1
            if t and s>=d and comb(s,d)>k*s-l:
                posh+=1
                assert m==w and lo==hi==b and extra==0
    print('Cross-checked labelled graph rows:',overlaps)
    print('Hypergraph rows:',hyp,'with positive surplus and deficit:',posh)
    print('Distinct labelled families examined:',sum(1<<comb(n,d) for d,n in sizes))
    print('n=9, k=2, l=3, t=3 or 4:',model(9,2,3,3),model(9,2,3,4))
    # Compare a single link to the core with an edge joining two outsiders.
    # The latter has two choices for which outsider takes two links.
    assert model(9,2,3,3)==189 and 2*7*comb(7,2)==294
    demo=list(nine_vertex_demo())
    assert demo==[(14,189),(14,294)]
    print('Direct enumeration of all triples in the example:',demo)
    print('All checks passed.')

if __name__=='__main__':
    check()
