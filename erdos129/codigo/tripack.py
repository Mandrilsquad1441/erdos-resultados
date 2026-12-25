"""Finds D edge-disjoint triangles in K_n by backtracking and writes them to tri_n_D.txt.  usage: tripack.py n D"""
import sys
from itertools import combinations as comb
sys.setrecursionlimit(10000)
n,D=int(sys.argv[1]),int(sys.argv[2])
E={e:i for i,e in enumerate(comb(range(n),2))}; ne=len(E)
tri=[(sum(1<<E[e] for e in comb(t,2)),t) for t in comb(range(n),3)]
by=[[x for x in tri if x[0]>>i&1] for i in range(ne)]
def rec(cov,k,ch):
    if k==0: return ch
    if (ne-bin(cov).count('1'))<3*k: return None
    i=0
    while cov>>i&1: i+=1
    for m,t in by[i]:
        if not m&cov:
            r=rec(cov|m,k-1,ch+[t])
            if r: return r
    return rec(cov|1<<i,k,ch)
res=rec(0,D,[])
assert res
open('tri_%d_%d.txt'%(n,D),'w').write('\n'.join(' '.join(map(str,t)) for t in res)+'\n')
print('K_%d: %d edge-disjoint triangles found:'%(n,D),res)
