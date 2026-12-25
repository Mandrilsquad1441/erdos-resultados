# Checker B (Python, literal definition of Formal Conjectures' balancedColoringThreshold).
# For each witness line "t n m a red_masks...": the red family is a 2-colouring of the t-subsets of [n].
# Checks, for EVERY X subset of [n] with |X| >= m and both colours b:
#    count_b(X) >= 1  and  count_b(X) * C(m,t) >= a * C(|X|,t)      (alpha = a / C(m,t))
# i.e. F^(t)(n, a/C(m,t)) <= m.  Also prints min over m-sets of the smaller colour class.
import sys
from math import comb
from itertools import combinations
def main(fn):
    ok_all=True
    for line in open(fn):
        p=line.split(); t,n,m,a=map(int,p[:4]); red=[int(x) for x in p[4:]]
        assert len(set(red))==len(red) and all(0<=r<(1<<n) and bin(r).count('1')==t for r in red)
        redset=set(red)
        ok=True; mins=None
        for k in range(m,n+1):
            tot=comb(k,t)
            for X in combinations(range(n),k):
                xm=sum(1<<i for i in X)
                r=sum(1 for T in combinations(X,t) if sum(1<<i for i in T) in redset)
                b=tot-r
                if min(r,b)<1 or r*comb(m,t)<a*tot or b*comb(m,t)<a*tot: ok=False
                if k==m: mins=min(r,b) if mins is None else min(mins,min(r,b))
        print(t,n,m,a,'min_m=',mins,'OK' if ok and mins==a else 'FAIL')
        ok_all &= ok and mins==a
    print('ALL OK' if ok_all else 'SOMETHING FAILED')
main(sys.argv[1])
