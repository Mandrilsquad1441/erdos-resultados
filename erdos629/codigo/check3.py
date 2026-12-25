#!/usr/bin/env python3
# Checker 3: direct statement about the graph, without the painting lemma.
# Searches for a proper list colouring of K_{M,N} (left lists = A-sets, right lists = B-sets) by exhaustive
# depth-first search with memoisation: choose a colour for each left vertex; U = set of colours used on the left;
# the right side can be completed iff no B-list is contained in U. Prints NOT COLOURABLE or a colouring.
import sys
sys.setrecursionlimit(10000)
def load(fn):
    L=[l.split() for l in open(fn) if l.strip()]
    q,a,b,M,N=map(int,L[0]); A=[sorted(map(int,l)) for l in L[1:1+M]]; B=[sorted(map(int,l)) for l in L[1+M:1+M+N]]
    assert len(L)==1+M+N and all(len(X)==a for X in A) and all(len(X)==b for X in B)
    return q,a,b,M,N,A,B
def colourable(q,A,B):
    am=[sum(1<<c for c in X) for X in A]; bm=[sum(1<<c for c in X) for X in B]
    dead=set()
    def ok(U):
        for y in bm:
            if y&U==y: return False
        return True
    def rec(i,U):
        # skip vertices whose list already meets U
        while i<len(am) and am[i]&U: i+=1
        if i==len(am): return U
        if (i,U) in dead: return None
        x=am[i]
        while x:
            c=x&-x; x^=c
            if ok(U|c):
                r=rec(i+1,U|c)
                if r is not None: return r
        dead.add((i,U)); return None
    return rec(0,0)
if __name__=='__main__':
    q,a,b,M,N,A,B=load(sys.argv[1])
    U=colourable(q,A,B)
    if U is None: print("%s: K_{%d,%d} with these lists is NOT COLOURABLE (exhaustive search)"%(sys.argv[1],M,N))
    else:
        print("%s: COLOURABLE, colours used on the left: %s"%(sys.argv[1],[c for c in range(q) if U>>c&1])); sys.exit(1)
    if '--neg' in sys.argv:
        br=0
        for i in range(M):
            if colourable(q,A[:i]+A[i+1:],B) is not None: br+=1
        for i in range(N):
            if colourable(q,A,B[:i]+B[i+1:]) is not None: br+=1
        print("  negative controls: %d of %d single-vertex deletions make the graph colourable"%(br,M+N))
