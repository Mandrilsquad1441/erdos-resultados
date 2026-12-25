# Brute force (third, independent check) for Erdos #940 tails on small ranges.
# r-full test by trial-division factorisation of every n <= N; minimal number of summands by
# unbounded dynamic programming: best[0]=0, best[n]=1+min(best[n-a]) over r-full a<=n (a>=1).
# n is an exception iff best[n] > r.  Usage: python3 -I brute940.py r N
import sys
r=int(sys.argv[1]); N=int(sys.argv[2])
def rfull(n):
    if n==1: return True
    m=n; p=2
    while p*p<=m:
        if m%p==0:
            e=0
            while m%p==0: m//=p; e+=1
            if e<r: return False
        p+=1
    return m==1   # a leftover prime factor would have exponent 1 < r
A=[a for a in range(1,N+1) if rfull(a)]
INF=10**9
best=[INF]*(N+1); best[0]=0
for n in range(1,N+1):
    b=INF
    for a in A:
        if a>n: break
        v=best[n-a]
        if v<b: b=v
    best[n]=b+1
exc=[n for n in range(1,N+1) if best[n]>r]
sys.stderr.write("r=%d N=%d #r-full=%d exceptions=%d last=%d\n"%(r,N,len(A),len(exc),exc[-1] if exc else 0))
for n in exc: print(n)
