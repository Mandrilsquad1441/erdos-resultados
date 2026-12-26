#!/usr/bin/env python3
# Literal brute force (no bitsets): for small cases list every integer <= N that is NOT a sum of distinct
# elements of P_k(D) (multiset), by enumerating all subsets of the elements <= N with itertools.
import sys, itertools
k=int(sys.argv[1]); D=[int(x) for x in sys.argv[2].split()]; N=int(sys.argv[3])
els=[]
for d in D:
    p=d**k
    while p<=N: els.append(p); p*=d
sums=set()
for r in range(len(els)+1):
    for c in itertools.combinations(range(len(els)),r):
        s=sum(els[i] for i in c)
        if s<=N: sums.add(s)
non=[n for n in range(N+1) if n not in sums]
print("D=%s k=%d N=%d elements=%d nonsums=%d largest=%d"%(",".join(map(str,D)),k,N,len(els),len(non),non[-1]))
