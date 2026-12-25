# Literal brute force from the definition (control). usage: brute.py k n N -> counts of valid j-subsets of [1..N], j<=n
import sys
from itertools import combinations
k,n,N=map(int,sys.argv[1:4])
def valid(A):
    H={0}
    for a in A: H|={h+a for h in H}
    m=max(H)
    for x in H:
        d=1
        while x+(k-1)*d<=m:
            if all(x+j*d in H for j in range(1,k)): return False
            d+=1
    return True
out=[]
for j in range(1,n+1): out.append(sum(1 for A in combinations(range(1,N+1),j) if valid(A)))
print('P k=%d n=%d N=%d U:'%(k,n,N),*out)
