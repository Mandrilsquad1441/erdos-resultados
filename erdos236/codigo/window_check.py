# Independent check of f(n) on windows: for every odd n in [lo,hi], f(n) = #{k>=0: n-2^k prime}
# computed with numpy sieves of the intervals [lo-2^k, hi-2^k] (primes up to sqrt(hi) by a plain sieve).
# usage: python3 window_check.py "lo:hi,lo:hi" TW  -> prints "W n f" for odd n in windows with f >= TW
import sys, site; sys.path.append(site.getusersitepackages())
import numpy as np
from math import isqrt
wins=[tuple(map(int,w.split(':'))) for w in sys.argv[1].split(',')]; TW=int(sys.argv[2])
hiall=max(h for l,h in wins); L=isqrt(hiall)+1
s=np.ones(L+1,dtype=bool); s[:2]=False
for p in range(2,isqrt(L)+1):
    if s[p]: s[p*p::p]=False
P=np.nonzero(s)[0]
def prime_flags(a,b):   # flags for integers in [a,b], a>=0
    n=b-a+1; fl=np.ones(n,dtype=bool)
    for x in range(a,min(b,1)+1): fl[x-a]=False      # 0,1 not prime
    for p in P:
        p=int(p)
        if p*p>b: break
        st=max(p*p,((a+p-1)//p)*p)
        if st<=b: fl[st-a::p]=False
    return fl
out=[]
for lo,hi in wins:
    if lo%2==0: lo+=1
    ns=np.arange(lo,hi+1,2,dtype=np.int64); f=np.zeros(ns.shape,dtype=np.int32)
    k=0
    while (1<<k) < hi:
        a=lo-(1<<k); b=hi-(1<<k)
        if b>=2:
            a2=max(a,0); fl=prime_flags(a2,b)
            m=ns-(1<<k); ok=m>=a2
            f[ok]+=fl[(m[ok]-a2)]
        k+=1
    for n,v in zip(ns[f>=TW],f[f>=TW]): out.append((int(n),int(v)))
for n,v in out: print("W",n,v)
