#!/usr/bin/env python3
# Empirical proportions of {n <= N : h(n) <= p} by literal big-integer gcds (sanity check only).
import sys
from math import gcd
N=int(sys.argv[1]) if len(sys.argv)>1 else 20000
cnt={3:0,5:0,7:0,11:0,13:0}
for n in range(1,N+1):
    G=(1<<n)-1; h=None
    for m in (3,5,7,11,13):
        for i in range(3,m+1):
            if G==1: break
            G=gcd(G,pow(i,n)-1)
        if G==1:
            for mm in cnt:
                if mm>=m: cnt[mm]+=1
            break
print("N=%d"%N,"  ".join("#{h<=%d}/N=%.5f"%(m,cnt[m]/N) for m in sorted(cnt)))
