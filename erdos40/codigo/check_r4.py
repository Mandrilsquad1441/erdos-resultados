#!/usr/bin/env python3
"""Literal check of a witness file (one integer per line): strictly increasing, a_1>=0,
a_k <= k^2, and max_n r(n) over ORDERED pairs (a,b) in A^2 with a+b=n.
Reports the largest prefix length L with a_k<=k^2 for all k<=L and the max r of that prefix."""
import sys
from collections import Counter
A=[int(x) for x in open(sys.argv[1]) if x.strip()]
assert A[0]>=0 and all(A[i]<A[i+1] for i in range(len(A)-1))
L=0
while L<len(A) and A[L]<=(L+1)**2: L+=1
P=A[:L]
r=Counter(a+b for a in P for b in P)          # ordered pairs, including a=b
mx=max(r.values())
slack=min((k+1)**2-P[k] for k in range(L))
print(f"terms={len(A)} prefix_with_a_k<=k^2={L} max_ordered_r={mx} #n_with_r=max: {sum(1 for v in r.values() if v==mx)} min(k^2-a_k)={slack} a_L={P[-1]}")
