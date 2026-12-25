# vwit.py -- checks the realizations printed by w539: builds the integers a_i = prod p_t^{x_i[t]}
# and verifies, from the definition with math.gcd, that the quotients a_i/gcd(a_i,a_j) induce exactly
# the label pattern (same partition of ordered pairs, label 0 <-> quotient 1) and |Q(A)| = #labels.
import sys
from math import gcd
def primes(n):
    ps=[]; c=2
    while len(ps)<n:
        if all(c%p for p in ps if p*p<=c): ps.append(c)
        c+=1
    return ps
PR=primes(4096)
cnt=0; maxd=0; hist={}
lines=sys.stdin.read().split('\n')
it=iter(lines)
for line in it:
    if not line.startswith('P'): continue
    p=list(map(int,line.split()[1:])); k=p[0]; M=[p[1+i*k:1+(i+1)*k] for i in range(k)]
    x=list(map(int,next(it).split()[1:])); d=x[0]; X=[x[1+i*d:1+(i+1)*d] for i in range(k)]
    A=[]
    for i in range(k):
        a=1
        for t in range(d): a*=PR[t]**X[i][t]
        A.append(a)
    assert len(set(A))==k, "points not distinct"
    lab2q={}; q2lab={}
    for i in range(k):
        for j in range(k):
            qv=A[i]//gcd(A[i],A[j]); l=M[i][j]
            if l in lab2q: assert lab2q[l]==qv, "same label, different quotient"
            else: lab2q[l]=qv
            if qv in q2lab: assert q2lab[qv]==l, "same quotient, different label"
            else: q2lab[qv]=l
    assert lab2q[0]==1
    nl=max(max(r) for r in M)+1
    assert len(q2lab)==nl and len(lab2q)==nl
    cnt+=1; maxd=max(maxd,d); hist[nl]=hist.get(nl,0)+1
print("verified",cnt,"patterns; max primes used",maxd,"; by #quotients",dict(sorted(hist.items())))
