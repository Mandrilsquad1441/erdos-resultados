# Brute force for Erdos #681 exceptions (independent of the C code).
# literal mode: for each n, try every k>=1 with k^2 < n+k (beyond that lpf(n+k) <= n+k <= k^2),
# lpf by plain trial division over all integers d>=2.
import sys
def lpf(m):
    d=2
    while d*d<=m:
        if m%d==0: return d
        d+=1
    return m
def good_literal(n):
    k=1
    while k*k < n+k:
        m=n+k
        q=lpf(m)
        if q!=m and q>k*k: return True
        k+=1
    return False
N=int(sys.argv[1])
bad=[n for n in range(1,N+1) if not good_literal(n)]
print(len(bad)); print(' '.join(map(str,bad[:80])))
open(sys.argv[2],'w').write('\n'.join(map(str,bad))+'\n')
