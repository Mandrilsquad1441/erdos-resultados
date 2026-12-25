#!/usr/bin/env python3
# Checker 1 (stdlib only): literal loop over all 2^q red/blue paintings.
# File format: first line "q a b M N", then M lines (A-sets), then N lines (B-sets).
# (A,B) is an (a,b)-pair iff every painting has an all-blue A-set or an all-red B-set.
import sys
def load(fn):
    L=[l.split() for l in open(fn) if l.strip()]
    q,a,b,M,N=map(int,L[0]); A=[sorted(map(int,l)) for l in L[1:1+M]]; B=[sorted(map(int,l)) for l in L[1+M:1+M+N]]
    assert len(L)==1+M+N and len(A)==M and len(B)==N
    return q,a,b,M,N,A,B
def check(q,a,b,A,B):
    for X in A: assert len(X)==a and len(set(X))==a and all(0<=c<q for c in X)
    for X in B: assert len(X)==b and len(set(X))==b and all(0<=c<q for c in X)
    assert len(set(map(tuple,A)))==len(A) and len(set(map(tuple,B)))==len(B)
    am=[sum(1<<c for c in X) for X in A]; bm=[sum(1<<c for c in X) for X in B]
    bad=0; first=None
    for red in range(1<<q):
        ok=False
        for x in am:
            if x&red==0: ok=True;break
        if not ok:
            for y in bm:
                if y&red==y: ok=True;break
        if not ok:
            bad+=1
            if first is None: first=red
    return bad,first
if __name__=='__main__':
    q,a,b,M,N,A,B=load(sys.argv[1])
    bad,first=check(q,a,b,A,B)
    print("%s: q=%d (%d,%d)-pair type (%d,%d): uncovered paintings = %d -> %s"%(sys.argv[1],q,a,b,M,N,bad,"VALID" if bad==0 else "INVALID"))
    if bad==0 and '--neg' in sys.argv:
        # negative controls: deleting any single set must leave an uncovered painting (minimality), report count
        nmin=0
        for i in range(M):
            if check(q,a,b,A[:i]+A[i+1:],B)[0]>0: nmin+=1
        for i in range(N):
            if check(q,a,b,A,B[:i]+B[i+1:])[0]>0: nmin+=1
        print("  negative controls: %d of %d single deletions break the pair"%(nmin,M+N))
    sys.exit(0 if bad==0 else 1)
