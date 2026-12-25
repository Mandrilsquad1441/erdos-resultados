# delvertex.py in.txt out.txt : delete a minimum-degree vertex and relabel 0..n-2
import sys
tok=open(sys.argv[1]).read().split(); n,m=int(tok[0]),int(tok[1])
E=[(int(tok[2+2*k]),int(tok[3+2*k])) for k in range(m)]
deg=[0]*n
for u,v in E: deg[u]+=1; deg[v]+=1
x=min(range(n),key=lambda i:deg[i])
rel=lambda i: i if i<x else i-1
F=[(rel(u),rel(v)) for u,v in E if x not in (u,v)]
with open(sys.argv[2],'w') as f:
    f.write(f"{n-1} {len(F)}\n")
    for u,v in F: f.write(f"{u} {v}\n")
