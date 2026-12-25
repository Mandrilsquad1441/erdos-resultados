# Independent check of the Erdős–Szekeres tree count N_s(alpha) for small s.
# Success test by literal enumeration of subsets (exact rationals); recursion N(h) = 1 if h+'R'
# contains an alpha-poor set of size >= s, else N(hR)+N(hB).
from fractions import Fraction as Fr
import sys
from functools import lru_cache
def has_poor(c, s, al):
    t=len(c)
    for mask in range(1,1<<t):
        n=bin(mask).count('1')
        if n<s: continue
        X=[i for i in range(t) if mask>>i&1]
        red=blue=0
        for a_ in range(n):
            later=n-1-a_
            if c[X[a_]]=='R': red+=later
            else: blue+=later
        thr=al*Fr(n*(n-1),2)
        if red<=thr or blue<=thr: return True
    return False
def N(h,s,al):
    if has_poor(h+'R',s,al): return 1
    return N(h+'R',s,al)+N(h+'B',s,al)
for al in [Fr(0),Fr(1,100),Fr(1,16),Fr(1,9),Fr(1,4),Fr(2,5),Fr(9,20)]:
    print(al, [N('',s,al) for s in range(2,int(sys.argv[1])+1)], flush=True)
