# brute_small.py: third, independent check (pure Python, literal definition).
# Lists ALL multisets (or sets, if distinct) of j primes whose k-th powers sum to <= B,
# by plain nested enumeration, and prints every value <= B with >= 2 representations.
# Usage: python3 -I brute_small.py j k B distinct
import sys
from collections import defaultdict
j,k,B,dist=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4])
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
P=[p for p in range(2,int(round(B**(1.0/k)))+3) if isprime(p) and p**k<=B]
cnt=defaultdict(list)
def rec(t,start,s,cur):
    if t==j:
        cnt[s].append(tuple(cur)); return
    for i in range(start,len(P)):
        v=s+P[i]**k
        if v>B: break
        cur.append(P[i]); rec(t+1,i+1 if dist else i,v,cur); cur.pop()
rec(0,0,0,[])
rep=sorted(v for v in cnt if len(cnt[v])>=2)
print("j=%d k=%d B=%d distinct=%d primes=%d tuples=%d repeated=%d"%(j,k,B,dist,len(P),sum(len(x) for x in cnt.values()),len(rep)))
for v in rep: print(v,len(cnt[v]),cnt[v])
