# Literal test of the definition on candidate lines "CAND k n e" read from stdin.
# For each candidate: compute C(n,k) exactly and test (n-i) | C(n,k) for all 0<=i<k.
# n is a solution iff exactly one i fails. (The label e is only informative.)
import sys
from math import comb
sols=set(); nc=0; relabel=0
for line in sys.stdin:
    if not line.startswith("CAND"): continue
    _,k,n,e=line.split(); k=int(k); n=int(n); e=int(e); nc+=1
    assert n>=2*k
    C=comb(n,k)
    fails=[]
    for i in range(k):
        if C%(n-i):
            fails.append(i)
            if len(fails)>=2: break
    if len(fails)==1:
        sols.add(n)
        if fails[0]!=e: relabel+=1
sols=sorted(sols)
print("literal: candidates=%d solutions=%d min=%s relabel=%d"%(nc,len(sols),sols[0] if sols else None,relabel))
for s in sols[:3]: print("  sol",s)
