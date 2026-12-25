#!/usr/bin/env python3
"""Compare the theorem's predictions with solver output on triangle-free graphs.
usage: thmcheck.py r all.g6 ramsey.g6
Theorem B : triangle-free, min degree >= r+1, m > (r-1) n            => Ramsey
Theorem C : triangle-free, (2r-2)-regular, r >= 3, r does not divide n => Ramsey
Counts the graphs covered by each statement and reports any that the solver did NOT list as Ramsey."""
import sys
def g6(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for c in s[1:]:
        v=ord(c)-63; bits+=[(v>>i)&1 for i in range(5,-1,-1)]
    deg=[0]*n; k=0; m=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: deg[i]+=1; deg[j]+=1; m+=1
            k+=1
    return n,m,deg
r=int(sys.argv[1]); ram=set(l.strip() for l in open(sys.argv[3])); tot=B=C=bad=0; other=0
for l in open(sys.argv[2]):
    s=l.strip(); n,m,deg=g6(s); tot+=1
    b = min(deg)>=r+1 and m>(r-1)*n
    c = r>=3 and all(d==2*r-2 for d in deg) and n%r!=0
    B+=b; C+=c
    if (b or c) and s not in ram: bad+=1; print("VIOLATION",s)
    if s in ram and not (b or c): other+=1
print(f"r={r} graphs={tot} ramsey={len(ram)} covered_by_B={B} covered_by_C={C} violations={bad} ramsey_not_covered={other}")
