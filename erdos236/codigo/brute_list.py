# list all odd n <= N with f(n) >= T, using a numpy sieve and direct shifts (all odd n)
import sys, site; sys.path.append(site.getusersitepackages())
import numpy as np
from math import isqrt
N=int(sys.argv[1]); T=int(sys.argv[2])
s=np.ones(N+1,dtype=bool); s[:2]=False
for p in range(2,isqrt(N)+1):
    if s[p]: s[p*p::p]=False
n=np.arange(5,N+1,2,dtype=np.int64); f=np.zeros(n.shape,dtype=np.int32); k=0
while (1<<k)<N:
    m=n-(1<<k); ok=m>0; f[ok]+=s[m[ok]]; k+=1
for a,b in zip(n[f>=T],f[f>=T]): print("N",a,b)
