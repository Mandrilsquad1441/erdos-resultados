"""Is there a family of r pairwise edge-disjoint subgraphs of K_N, each with tau >= 2 (no vertex on all its triangles)?
Every graph with tau >= 2 contains at most 4 triangles with no common vertex (T=abc and one triangle avoiding each of a,b,c),
so it contains a 'piece' = union of <= 4 triangles with empty common intersection.  We list all pieces with at most
maxe edges (maxe = C(N,2) - 6(r-1), the most one colour can have) and search exhaustively for r disjoint ones.
usage: pack.py N r [cap]"""
import sys
from itertools import combinations as comb
N,r=int(sys.argv[1]),int(sys.argv[2]); cap=int(sys.argv[3]) if len(sys.argv)>3 else 10**9
E={e:i for i,e in enumerate(comb(range(N),2))}; ne=len(E); maxe=min(cap,ne-6*(r-1))  # with a cap below ne-6(r-1) only a positive answer is conclusive
tri=[(sum(1<<E[e] for e in comb(t,2)),sum(1<<v for v in t),t) for t in comb(range(N),3)]
pieces=set()
def rec(start,em,common,k):
    if common==0: pieces.add(em); return
    if k==4: return
    for i in range(start,len(tri)):
        m,v,_=tri[i]; e2=em|m
        if bin(e2).count('1')<=maxe: rec(i+1,e2,common&v,k+1)
rec(0,0,(1<<N)-1,0)
# keep inclusion-minimal pieces
ps=sorted(pieces,key=lambda x:bin(x).count('1')); mini=[]
for p in ps:
    if not any(q&p==q for q in mini): mini.append(p)
from collections import Counter
print('N=%d r=%d: pieces with <= %d edges: %d, inclusion-minimal: %d, by size %s'%(N,r,maxe,len(ps),len(mini),dict(Counter(bin(p).count('1') for p in mini))))
size={p:bin(p).count('1') for p in mini}
byedge=[[p for p in mini if p>>i&1] for i in range(ne)]
nodes=0
def search(cov,skipped,k,chosen):
    global nodes; nodes+=1
    if k==0: return chosen
    used=bin(cov).count('1')
    if used+6*k>ne: return None        # cov includes skipped edges
    i=0
    while cov>>i&1: i+=1
    for p in byedge[i]:
        if not p&cov:
            res=search(cov|p,skipped,k-1,chosen+[p])
            if res: return res
    return search(cov|1<<i,skipped+1,k,chosen)   # leave edge i unused
res=search(0,0,r,[])
inv={i:e for e,i in E.items()}
if res:
    print('FOUND %d disjoint pieces (nodes %d):'%(r,nodes))
    for p in res: print(' ',[inv[i] for i in range(ne) if p>>i&1])
    with open('pack_%d_%d.txt'%(N,r),'w') as fh:
        for c,p in enumerate(res):
            for i in range(ne):
                if p>>i&1: fh.write('%d %d %d\n'%(c,inv[i][0],inv[i][1]))
else: print('NONE: no %d pairwise edge-disjoint graphs with tau>=2 in K_%d (exhaustive, nodes %d)'%(r,N,nodes))
