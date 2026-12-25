# Coordinator's check that every line of a #301 certificate is a genuine relation inside {1..N}:
# distinct integers, at least 3 of them, 1/min = sum of 1/b over the others (exact fractions).
import sys
from fractions import Fraction
for f,N in zip(sys.argv[1::2],sys.argv[2::2]):
    N=int(N); ok=bad=0; seen=set()
    for line in open(f):
        xs=[int(x) for x in line.split()]
        if not xs: continue
        R=tuple(sorted(xs))
        good = len(set(xs))==len(xs)>=3 and 1<=R[0] and R[-1]<=N and Fraction(1,R[0])==sum(Fraction(1,b) for b in R[1:])
        ok+=good; bad+= not good; seen.add(R)
    print(f"{f.split('/')[-1]} N={N}: genuine {ok}, bad {bad}, distinct {len(seen)}")
