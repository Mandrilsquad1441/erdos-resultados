"""Exact enclosure of M(a)^2 = max_{|z|=1} |prod(1-z^{a_i})|^2 for a given tuple.
With x = cos(theta): |1 - e^{i a theta}|^2 = 2 - 2 T_a(x)  (T_a Chebyshev).  g(x) = prod (2 - 2 T_{a_i}(x)).
Upper bound: Sturm sequence (exact rationals) shows hi - g(x) has no root in [-1,1] and hi - g(0) > 0.
Lower bound: g(x0) at an exact rational x0.  Standard library only."""
import sys
from fractions import Fraction as Fr
def cheb(k):
    t0,t1=[1],[0,1]
    if k==0: return t0
    for _ in range(k-1):
        t2=[0]*(len(t1)+1)
        for i,c in enumerate(t1): t2[i+1]+=2*c
        for i,c in enumerate(t0): t2[i]-=c
        t0,t1=t1,t2
    return t1
def mul(p,q):
    r=[0]*(len(p)+len(q)-1)
    for i,a in enumerate(p):
        if a:
            for j,b in enumerate(q): r[i+j]+=a*b
    return r
def g_poly(a):
    g=[1]
    for k in a:
        t=cheb(k); f=[-2*c for c in t]; f[0]+=2; g=mul(g,f)
    while len(g)>1 and g[-1]==0: g.pop()
    return g
def ev(p,x):
    s=0
    for c in reversed(p): s=s*x+c
    return s
def deriv(p): return [i*p[i] for i in range(1,len(p))] or [0]
def trim(p):
    while len(p)>1 and p[-1]==0: p.pop()
    return p
def prem(a,b):
    # remainder of a mod b over Q (Fractions)
    a=[Fr(c) for c in a]; b=[Fr(c) for c in b]
    while len(a)>=len(b) and any(a):
        c=a[-1]/b[-1]; sh=len(a)-len(b)
        for i,bc in enumerate(b): a[i+sh]-=c*bc
        a.pop()
        trim(a)
    return trim(a) if a else [Fr(0)]
def sturm_count(p,lo,hi):
    seq=[ [Fr(c) for c in p], [Fr(c) for c in deriv(p)] ]
    while True:
        r=prem(seq[-2],seq[-1]); r=[-c for c in r]
        if all(c==0 for c in r): break
        # normalise to keep numbers small
        m=max(abs(c) for c in r); r=[c/m for c in r]
        seq.append(r)
        if len(r)==1: break
    def var(x):
        vals=[ev(q,x) for q in seq]; vals=[v for v in vals if v!=0]
        return sum(1 for i in range(len(vals)-1) if (vals[i]>0)!=(vals[i+1]>0))
    return var(lo)-var(hi), seq
if __name__=="__main__":
    a=[int(t) for t in sys.argv[1].split(',')]
    hi=Fr(sys.argv[2]); x0=Fr(sys.argv[3])
    g=g_poly(a)
    p=[-c for c in g]; p[0]+=hi    # hi - g
    nroots,seq=sturm_count(p,Fr(-1),Fr(1))
    print("tuple",a,"deg g =",len(g)-1)
    print("hi - g(-1), hi - g(1), hi - g(0):",ev(p,Fr(-1)),ev(p,Fr(1)),ev(p,Fr(0)))
    print("Sturm: number of distinct roots of hi-g in (-1,1]:",nroots)
    print("hi - g(-1) != 0:",ev(p,Fr(-1))!=0)
    lo=ev(g,x0)
    print("lower bound g(x0) =",float(lo),"  hi =",float(hi), " lo < hi:",lo<hi)
    print("CERT_OK" if (nroots==0 and ev(p,Fr(-1))>0 and ev(p,Fr(0))>0 and lo<hi) else "CERT_FAIL")
