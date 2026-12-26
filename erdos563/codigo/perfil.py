#!/usr/bin/env python3
# profile.py : reads graphs (blocks of n lines of 0/1, blank-line or '#'-line separated) and prints, for each,
# the profile p(m) = min over all m-subsets X of min(e(X), C(m,2)-e(X)), m = 2..n.  Pure brute force, stdlib only.
import sys
from itertools import combinations
def profile(rows):
    n=len(rows)
    assert all(len(r)==n for r in rows)
    A=[[int(c) for c in r] for r in rows]
    for i in range(n):
        assert A[i][i]==0
        for j in range(n): assert A[i][j]==A[j][i]
    adj=[sum(A[i][j]<<j for j in range(n)) for i in range(n)]
    out={}
    for m in range(2,n+1):
        C=m*(m-1)//2; best=None
        for X in combinations(range(n),m):
            mask=0
            for v in X: mask|=1<<v
            e=sum(bin(adj[v]&mask).count('1') for v in X)//2
            q=min(e,C-e)
            if best is None or q<best: best=q
        out[m]=best
    return out
def read(f):
    blocks=[];cur=[];name=''
    for line in open(f):
        s=line.strip()
        if s and set(s)<=set('01'): cur.append(s)
        else:
            if cur: blocks.append((name,cur)); cur=[]
            if s: name=s
    if cur: blocks.append((name,cur))
    return blocks
if __name__=='__main__':
    for name,rows in read(sys.argv[1]):
        p=profile(rows); n=len(rows)
        print(name); print('  n=%d edges=%d profile:'%(n,sum(r.count('1') for r in rows)//2),' '.join('q%d=%d'%(m,p[m]) for m in range(3,n+1)))
