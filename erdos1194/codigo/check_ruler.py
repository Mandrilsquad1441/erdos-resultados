#!/usr/bin/env python3
"""check_ruler.py -- from the definition: reads lines 'N=.. R=p/q ... ruler: m0 m1 ...' (output of rn) and checks
that the ruler has distinct differences, minimum 0, covers 1..N, and that max_{d<=N} (top(d)+1)/d equals p/q,
and that R is non-decreasing in N.  Usage: python3 -I check_ruler.py file"""
import sys,re
from fractions import Fraction as F
prev=None
for line in open(sys.argv[1]):
    m=re.match(r'N=(\d+) R=(\d+)/(\d+) .*ruler:(.*)',line)
    if not m: continue
    N=int(m.group(1)); R=F(int(m.group(2)),int(m.group(3))); B=sorted(map(int,m.group(4).split()))
    assert B[0]==0 and len(set(B))==len(B)
    top={}
    for i,a in enumerate(B):
        for b in B[:i]:
            d=a-b; assert d not in top, (N,'repeated difference',d); top[d]=a
    assert all(d in top for d in range(1,N+1)), (N,'not covered')
    s=max(F(top[d]+1,d) for d in range(1,N+1)); assert s==R,(N,s,R)
    assert prev is None or R>=prev; prev=R
    print(N,R,'=%.4f'%float(R),'marks',len(B),'ok')
