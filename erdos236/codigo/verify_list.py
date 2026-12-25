# Independent recheck of reported values: f(n) = #{k>=0 : n-2^k prime} recomputed
# (1) for every listed n with a deterministic Miller-Rabin (bases 2..13, valid below 3.4e12) written here;
# (2) for every listed n with f >= TW2 by literal trial division (numpy, all primes <= 10^6).
import sys, site; sys.path.append(site.getusersitepackages())
import numpy as np
from math import isqrt
def mr(n):
    if n<2: return False
    for p in (2,3,5,7,11,13):
        if n%p==0: return n==p
    d=n-1; s=0
    while d%2==0: d//=2; s+=1
    for a in (2,3,5,7,11,13):
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
L=10**6+100
sv=np.ones(L+1,dtype=bool); sv[:2]=False
for p in range(2,isqrt(L)+1):
    if sv[p]: sv[p*p::p]=False
P=np.nonzero(sv)[0].astype(np.int64)
def td(m):
    if m<2: return False
    r=isqrt(m); Q=P[P<=r]
    return not np.any(m % Q == 0) if len(Q) else True
fn=sys.argv[1]; TW2=int(sys.argv[2])
rows=[(int(l.split()[1]),int(l.split()[2])) for l in open(fn) if l.startswith('N ')]
bad=0; ntd=0
for n,f in rows:
    assert n < 3474749660383
    g=sum(mr(n-(1<<k)) for k in range(n.bit_length()) if (1<<k)<n)
    if g!=f: bad+=1; print("MR-MISMATCH",n,f,g)
    if f>=TW2:
        h=[k for k in range(n.bit_length()) if (1<<k)<n and td(n-(1<<k))]
        ntd+=1
        if len(h)!=f: bad+=1; print("TD-MISMATCH",n,f,len(h))
        else: print("TD",n,f,"k=",",".join(map(str,h)))
print("ROWS",len(rows),"TRIALDIV",ntd,"MISMATCHES",bad)
