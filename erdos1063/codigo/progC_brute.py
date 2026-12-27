# Brute force straight from the definition (formal-conjectures erdos_1063.n):
# least m >= 2k such that exactly one i0 < k has (m - i0) not dividing C(m, k).
import sys
from math import comb
def nk(k):
    m=2*k
    while True:
        C=comb(m,k); bad=0
        for i in range(k):
            if C%(m-i):
                bad+=1
                if bad>1: break
        if bad==1: return m
        m+=1
K=int(sys.argv[1])
for k in range(2,K+1): print(k, nk(k), flush=True)
