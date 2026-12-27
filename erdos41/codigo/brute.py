#!/usr/bin/env python3
# Literal brute force from the definition, for small cases.
# For c = p/q and window start X, compute by exhaustive enumeration of ALL B_3 subsets of {1..Ymax}
# the largest Y <= Ymax-1 such that some B_3 set A satisfies |A ∩ [1,N]|^3 q^3 >= p^3 N for every X <= N <= Y.
# No "a_1 = 1" normalisation, no deadlines: only the definition.
import sys
def is_b3(S):
    seen=set(); S=sorted(S); n=len(S)
    for i in range(n):
        for j in range(i,n):
            for k in range(j,n):
                s=S[i]+S[j]+S[k]
                if s in seen: return False
                seen.add(s)
    return True
def ystar(p,q,X,Ymax):
    best=[X-1]
    p3=p**3; q3=q**3
    def dense_upto(S):
        # largest Y (<=Ymax) with density condition on [X,Y] for the set S (elements beyond Y irrelevant)
        Y=X-1; cnt=0; S=sorted(S); idx=0
        for N in range(1,Ymax+1):
            while idx<len(S) and S[idx]<=N: idx+=1
            if N>=X:
                if idx**3*q3 >= p3*N: Y=N
                else: break
        return Y
    def rec(S,start):
        y=dense_upto(S)
        if y>best[0]: best[0]=y
        for x in range(start,Ymax+1):
            T=S+[x]
            if is_b3(T): rec(T,x+1)
    rec([],1)
    return best[0]
if __name__=="__main__":
    cases=[(5,4,2,70,64),(6,5,2,60,None),(13,10,5,40,12),(13,10,24,62,56),(7,5,12,40,None),(1,1,1,40,None),(5,4,5,60,None)]
    ok=True
    for p,q,X,Ymax,exp in cases:
        y=ystar(p,q,X,Ymax)
        print("c=%d/%d X=%d Ymax=%d : brute-force Y* = %s%s"%(p,q,X,Ymax,y if y<Ymax else ">=%d (search cap)"%Ymax, "" if exp is None else ("  expected %d %s"%(exp,"OK" if exp==y else "MISMATCH"))))
        if exp is not None and exp!=y: ok=False
    print("ALL OK" if ok else "FAIL")
