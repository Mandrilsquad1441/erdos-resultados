#!/usr/bin/env python3
"""Brute force for Erdos #388: dictionary of ALL products of k>=4 consecutive positive
integers up to 10^E; prints every equality between blocks of different lengths >= 4."""
import sys
E=int(sys.argv[1]); N=10**E
d={}
k=4
while True:
    p=1
    for i in range(1,k+1): p*=i
    if p>N: break
    x=1
    while p<=N:
        d.setdefault(p,[]).append((x,k))
        p=p//x*(x+k); x+=1
    k+=1
out=[]
for p,l in d.items():
    if len(l)>1:
        for i in range(len(l)):
            for j in range(len(l)):
                (y,k2),(x,k1)=l[i],l[j]
                if k1>k2: out.append((p,k1,k2,x,y))
for p,k1,k2,x,y in sorted(out):
    print('HIT [%d..%d] = [%d..%d]  k1=%d k2=%d product=%d %s'%(x,x+k1-1,y,y+k2-1,k1,k2,p,'DISJOINT' if x+k1-1<y else 'overlap'))
print('blocks',sum(len(l) for l in d.values()),'kmax',k-1)
