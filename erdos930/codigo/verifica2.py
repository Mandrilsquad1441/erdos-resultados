#!/usr/bin/env python3
# Segunda verificacion, por otro camino: paridad del exponente de cada primo (division por tentativa), sin isqrt.
import sys
from collections import Counter
def fac(n):
    c=Counter(); p=2
    while p*p<=n:
        while n%p==0: c[p]+=1; n//=p
        p+=1
    if n>1: c[n]+=1
    return c
n=0
for line in open(sys.argv[1]):
    v=list(map(int,line.split('#')[0].split()))
    if not v: continue
    r,d=v[0],v[1]; iv=[(v[i],v[i+1]) for i in range(2,len(v),2)]
    assert len(iv)==r and all(b-a+1>=d for a,b in iv) and iv[0][0]>=1 and all(iv[i][1]<iv[i+1][0] for i in range(r-1))
    c=Counter()
    for a,b in iv:
        for m in range(a,b+1): c+=fac(m)
    assert all(e%2==0 for e in c.values()), "exponente impar"
    n+=1; print("OK r=%d d=%d primos distintos=%d"%(r,d,len(c)))
print("verificados:",n)
