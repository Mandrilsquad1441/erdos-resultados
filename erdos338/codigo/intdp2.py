# intdp2.py: integer-level check, no residue reasoning.  A = E u {m*q+s : q>=1, s in S}.
# g(n) = least number of elements of A (repetition allowed) with sum n;
# r(n) = least number of DISTINCT elements of A with sum n  (0/1 knapsack, exact).
# Reports max g and max r on [N0,N], the last n<=N with g(n)>maxg or r(n)>maxr
# (so the behaviour is stable from there on, within the range), and the residues where
# max r is attained.
import sys
def run(m,S,E,N,N0):
    A=sorted(set(list(E)+[m*q+s for s in S for q in range(1,N//m+2) if m*q+s<=N]))
    INF=10**6
    g=[INF]*(N+1); g[0]=0
    for n in range(1,N+1):
        b=INF
        for a in A:
            if a>n: break
            if g[n-a]<b: b=g[n-a]
        g[n]=b+1 if b<INF else INF
    r=[INF]*(N+1); r[0]=0
    for a in A:
        for n in range(N,a-1,-1):
            v=r[n-a]+1
            if v<r[n]: r[n]=v
    G=max(g[N0:]); R=max(r[N0:])
    lastg=max([n for n in range(1,N+1) if g[n]>G] or [0]); lastr=max([n for n in range(1,N+1) if r[n]>R] or [0])
    res=sorted(set(n%m for n in range(N0,N+1) if r[n]==R))
    # per-residue stability: r(n) depends only on n mod m on [N0,N]?
    stable=all(len(set(r[n] for n in range(N0+i,N+1,m)))==1 and len(set(g[n] for n in range(N0+i,N+1,m)))==1 for i in range(m))
    return G,R,lastg,lastr,res,stable
if __name__=="__main__":
    m=int(sys.argv[1]); S=[int(x) for x in sys.argv[2].split(',')]; E=[int(x) for x in sys.argv[3].split(',')]
    N=int(sys.argv[4]); N0=int(sys.argv[5])
    G,R,lg,lr,res,st=run(m,S,E,N,N0)
    print("m=%d S=%s E=%s n in [%d,%d]: max ordinary=%d, max restricted=%d; last n with ordinary>%d: %d; last n with restricted>%d: %d; residues attaining %d: %s; periodic on range: %s"%(m,S,E,N0,N,G,R,G,lg,R,lr,R,res,st))
