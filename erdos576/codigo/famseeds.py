# famseeds.py : family-C graphs (HaogeBob Prop. C) on ER_5 and on ER_5 minus k vertices
import sys, itertools
sys.path.insert(0, sys.argv[1])
from er import er, tri_free_vertices, famC
N0,E0=er(5)
def val(V,E):
    sub=sorted(V); idx={v:i for i,v in enumerate(sub)}
    EE={(idx[u],idx[v]) for u,v in E if u in idx and v in idx}
    S,_=tri_free_vertices(len(sub),EE)
    return 4*len(EE)+2*len(sub)+len(S), len(sub), EE, S
V=set(range(N0)); E=set(E0)
out=[]
for k in range(0,6):
    m,N,EE,S=val(V,E)
    n,F=famC(N,EE,set(S))
    assert len(F)==m
    fn=f'struct/famC_ER5m{k}_n{n}_m{m}.txt'
    with open(fn,'w') as f:
        f.write(f"{n} {m}\n")
        for u,v in F: f.write(f"{u} {v}\n")
    print(k, 'N',N,'e',len(EE),'|S|',len(S),'n',n,'m',m, fn)
    # greedy delete vertex maximizing value
    best=None
    for x in sorted(V):
        mm=val(V-{x},E)[0]
        if best is None or mm>best[0]: best=(mm,x)
    V=V-{best[1]}
