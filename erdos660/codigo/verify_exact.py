#!/usr/bin/env python3
"""Exact verifier for Erdos #660 constructions (unions of scaled I_h-orbits).
Single file, standard library only.  Arithmetic is exact in towers of real
quadratic fields over Q (Fractions).  For each construction it
 (1) builds the 120 matrices of the icosahedral group I_h exactly over Q(sqrt5),
 (2) forms the union of the orbits of the given exact base points,
 (3) counts distinct squared distances exactly,
 (4) checks affine rank 3 and convex position: for every point p it finds a
     rational vector c with c.p > c.q for all other points q (exact check).
Usage: python3 verify_exact.py [name ...]   (no argument = all constructions)"""
from fractions import Fraction as Fr
import sys
# ---------- exact real quadratic towers ----------
class QExt:
    __slots__=('u','v','K')
    def __init__(s,u,v,K): s.u=u; s.v=v; s.K=K
    def _c(s,o):
        """coerce o into s.K; returns None if o lives in a larger field."""
        if isinstance(o,QExt):
            if o.K is s.K: return o
            if depth(o.K)>depth(s.K): return None
        return s.K.elem(o)
    def __add__(s,o):
        c=s._c(o)
        if c is None: return o+s
        return QExt(s.u+c.u,s.v+c.v,s.K)
    __radd__=__add__
    def __neg__(s): return QExt(-s.u,-s.v,s.K)
    def __sub__(s,o):
        c=s._c(o)
        if c is None: return (-o)+s
        return QExt(s.u-c.u,s.v-c.v,s.K)
    def __rsub__(s,o): return (-s)+o
    def __mul__(s,o):
        c=s._c(o)
        if c is None: return o*s
        return QExt(s.u*c.u+s.v*c.v*s.K.r, s.u*c.v+s.v*c.u, s.K)
    __rmul__=__mul__
    def iszero(s): return iszero(s.u) and iszero(s.v)
    def sign(s):
        a=sgn(s.u); b=sgn(s.v)
        if b==0: return a
        if a==0: return b
        if a==b: return a
        d=sgn(s.u*s.u - s.v*s.v*s.K.r)
        return a if d>0 else (b if d<0 else 0)
    def key(s): return (key(s.u),key(s.v))
    def __float__(s): return float(s.u)+float(s.v)*float(s.K.r)**0.5
class Field:
    """K = F(sqrt r) with F = basef (None means Q), r > 0 in F, r not a square in F."""
    def __init__(s,basef,r,name):
        s.basef=basef; s.name=name; s.r=s.lift_base(r)
        assert sgn(s.r)>0
    def lift_base(s,x):
        if s.basef is None: return Fr(x)
        return s.basef.elem(x)
    def elem(s,x):
        if isinstance(x,QExt) and x.K is s: return x
        return QExt(s.lift_base(x), s.lift_base(0), s)
    def gen(s): return QExt(s.lift_base(0), s.lift_base(1), s)
def depth(K):
    d=0
    while K is not None: d+=1; K=K.basef
    return d
def sgn(x): return x.sign() if isinstance(x,QExt) else (x>0)-(x<0)
def iszero(x): return x.iszero() if isinstance(x,QExt) else x==0
def key(x): return x.key() if isinstance(x,QExt) else x
def is_rational_square(q):
    import math
    q=Fr(q)
    if q<0: return False
    n,d=q.numerator,q.denominator
    return math.isqrt(n)**2==n and math.isqrt(d)**2==d
def assert_nonsquare_in_Q5(r):
    """r = a + b*sqrt5 in Q(sqrt5).  If b == 0: r is a square in Q(sqrt5) iff r or 5r is a
    rational square (from (x+y sqrt5)^2 = x^2+5y^2 + 2xy sqrt5).  If b != 0: a square has
    norm a^2-5b^2 equal to a rational square, so a non-square norm proves r is not a square."""
    a,b=r.u,r.v
    if b==0: ok = (not is_rational_square(a)) and (not is_rational_square(5*a))
    else: ok = not is_rational_square(a*a-5*b*b)
    assert ok, 'radicand might be a square'
    return True
Q5=Field(None,5,'s5'); S5=Q5.gen()
PHI=(Q5.elem(1)+S5)*Fr(1,2)
# ---------- the group I_h over Q(sqrt5) ----------
def mmul(A,B): return [[A[i][0]*B[0][j]+A[i][1]*B[1][j]+A[i][2]*B[2][j] for j in range(3)] for i in range(3)]
def mkey(A): return tuple(key(x) for row in A for x in row)
def group_Ih():
    z=Q5.elem(0); o=Q5.elem(1); h=Fr(1,2); p=PHI; ip=PHI-1
    P=[[z,o,z],[z,z,o],[o,z,z]]            # cyclic permutation of coordinates
    S=[[-o,z,z],[z,o,z],[z,z,o]]           # sign change of x
    H=[[o*h,-p*h,ip*h],[p*h,ip*h,-o*h],[ip*h,o*h,p*h]]   # rotation of order 5 (det 1)
    I=[[o,z,z],[z,o,z],[z,z,o]]
    G={mkey(I):I}; fr=[I]
    while fr:
        nf=[]
        for A in fr:
            for g in (P,S,H):
                B=mmul(g,A); k=mkey(B)
                if k not in G: G[k]=B; nf.append(B)
        fr=nf
    return list(G.values())
def apply(A,v):
    return [A[i][0]*v[0]+A[i][1]*v[1]+A[i][2]*v[2] for i in range(3)]
def orbit(G,v):
    out={}
    for A in G:
        w=apply(A,v); k=tuple(key(x) for x in w)
        if k not in out: out[k]=w
    return list(out.values())
def dot(a,b): return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]
def sub(a,b): return [a[0]-b[0],a[1]-b[1],a[2]-b[2]]
def det3(a,b,c):
    return a[0]*(b[1]*c[2]-b[2]*c[1])-a[1]*(b[0]*c[2]-b[2]*c[0])+a[2]*(b[0]*c[1]-b[1]*c[0])
# ---------- checks ----------
def rank3(X):
    p0=X[0]
    for i in range(1,len(X)):
        for j in range(i+1,len(X)):
            u=sub(X[i],p0); v=sub(X[j],p0)
            for k in range(j+1,len(X)):
                if not iszero(det3(u,v,sub(X[k],p0))): return True
    return False
def _solve(A,b):
    n=len(b); M=[row[:]+[b[k]] for k,row in enumerate(A)]
    for c in range(n):
        piv=max(range(c,n),key=lambda r:abs(M[r][c]))
        if abs(M[piv][c])<1e-300: raise ZeroDivisionError
        M[c],M[piv]=M[piv],M[c]
        for r in range(n):
            if r!=c:
                f=M[r][c]/M[c][c]
                for k in range(c,n+1): M[r][k]-=f*M[c][k]
    return [M[r][n]/M[r][r] for r in range(n)]
def min_norm_point(P):
    """Wolfe's algorithm: point of minimum norm in the convex hull of the rows of P (floats)."""
    dotf=lambda a,b: a[0]*b[0]+a[1]*b[1]+a[2]*b[2]
    i0=min(range(len(P)),key=lambda k:dotf(P[k],P[k]))
    S=[i0]; lam=[1.0]; x=P[i0][:]
    for it in range(1000):
        g=[dotf(p,x) for p in P]; j=min(range(len(P)),key=lambda k:g[k])
        if dotf(x,x)-g[j]<=1e-13 or j in S: return x
        S.append(j); lam.append(0.0)
        while True:
            m=len(S); Q=[P[k] for k in S]
            A=[[dotf(Q[a],Q[b]) for b in range(m)]+[1.0] for a in range(m)]+[[1.0]*m+[0.0]]
            try: sol=_solve(A,[0.0]*m+[1.0])
            except ZeroDivisionError: return x
            mu=sol[:m]
            if all(t>1e-14 for t in mu):
                lam=mu; x=[sum(mu[a]*Q[a][t] for a in range(m)) for t in range(3)]; break
            th=min([lam[a]/(lam[a]-mu[a]) for a in range(m) if mu[a]<=1e-14 and lam[a]-mu[a]>0] or [0.0])
            lam=[lam[a]+th*(mu[a]-lam[a]) for a in range(m)]
            keep=[a for a in range(m) if lam[a]>1e-14]
            S=[S[a] for a in keep]; lam=[lam[a] for a in keep]; sm=sum(lam); lam=[t/sm for t in lam]
            x=[sum(lam[a]*P[S[a]][t] for a in range(len(S))) for t in range(3)]
    return x
def find_exposer(X,i):
    """float search (Wolfe min-norm point of the unit vectors (q-p)/|q-p|) for a direction c
    with c.(p-q) > 0 for all q != p; returns c rounded to rationals (checked exactly later)."""
    import math
    P=[[float(t) for t in x] for x in X]; p=P[i]
    U=[]
    for j,q in enumerate(P):
        if j==i: continue
        u=[q[0]-p[0],q[1]-p[1],q[2]-p[2]]; nu=math.sqrt(u[0]**2+u[1]**2+u[2]**2)
        U.append([u[0]/nu,u[1]/nu,u[2]/nu])
    m=min_norm_point(U)
    return [Fr(-t).limit_denominator(10**7) for t in m]
def convex_position(X):
    for i,p in enumerate(X):
        c=find_exposer(X,i)
        cp=dot(c,p)
        for j,q in enumerate(X):
            if j!=i and sgn(cp-dot(c,q))<=0:
                return False,i
    return True,None
def distinct_sq(X):
    D={}
    for i in range(len(X)):
        for j in range(i+1,len(X)):
            d=sub(X[i],X[j]); s=dot(d,d); D.setdefault(key(s),s)
    return D
LIST=False
def run(name,K,comps,expect=None):
    """comps: list of exact base points (3 coordinates each, coerced into field K)."""
    G=group_Ih(); assert len(G)==120
    GK=[[[K.elem(x) for x in row] for row in A] for A in G]
    X=[]; sizes=[]
    for b in comps:
        b=[K.elem(x) for x in b]
        O=orbit(GK,b); X+=O; sizes.append(len(O))
    keys=set(tuple(key(x) for x in p) for p in X)
    assert len(keys)==len(X), 'repeated points'
    D=distinct_sq(X)
    r3=rank3(X)
    cv,bad=convex_position(X)
    ok = r3 and cv and (expect is None or len(D)==expect)
    if LIST:
        vals=sorted(D.values(),key=float)
        print(f"  squared distances of {name} (floats, 15 digits): "+", ".join("%.15g"%float(v) for v in vals))
    print(f"{name}: n={len(X)} orbit sizes={sizes} distinct squared distances={len(D)} rank3={r3} convex_position={cv} {'OK' if ok else 'FAIL'}",flush=True)
    return len(X),len(D),ok
# ---------- fields used ----------
# r is not a square in Q(sqrt5) in each case: if r = x^2 then N(r) = N(x)^2 would be a
# rational square; N(3)=9 needs separate argument (a^2+5b^2=3, ab=0 impossible), N(2)=4 likewise.
for _r in (Q5.elem(3),Q5.elem(2),PHI+2): assert_nonsquare_in_Q5(_r)
K3=Field(Q5,3,'s3'); S3=K3.gen()
K2=Field(Q5,2,'s2'); S2=K2.gen()
KT=Field(Q5,PHI+2,'t')   ; T=KT.gen()      # t = sqrt(phi+2), N(phi+2)=5
def E(K,x): return K.elem(x)
def constructions():
    p=PHI; o=Q5.elem(1); z=Q5.elem(0)
    lam92=(3*S5-5)*Fr(1,2)
    C={}
    C['n92']=(Q5,[[z,o,3-p],[o,o,o],[z,lam92*p,lam92]],38)
    lam102=(S5-1)*S2*Fr(1,2)          # (sqrt5-1)/sqrt2
    C['n102']=(K2,[[E(K2,0),E(K2,1),E(K2,3-p)],[E(K2,0),lam102*p,lam102],[E(K2,0),E(K2,0),(S5-1)*S2]],46)
    C['n120']=(Q5,[[o,o,3*o]],47)
    C['n132']=(K3,[[E(K3,1),E(K3,1),E(K3,3)],[E(K3,0),S3*p,S3]],59)
    C['n140']=(KT,[[E(KT,1),E(KT,1),E(KT,3)],[T,T,T]],63)
    C['n150']=(K3,[[E(K3,1),E(K3,1),E(K3,3)],[E(K3,0),E(K3,0),2*S3]],68)
    lam180=(S5-1)*S2*Fr(1,2)
    C['n180']=(K2,[[E(K2,1),E(K2,1),E(K2,3)],[E(K2,0),lam180*(2+p),lam180]],85)
    return C
if __name__=='__main__':
    C=constructions()
    LIST='--list' in sys.argv
    names=[a for a in sys.argv[1:] if a!='--list'] or list(C)
    allok=True
    for nm in names:
        K,comps,exp=C[nm]
        n,s,ok=run(nm,K,comps,exp); allok&=ok
    print('ALL OK' if allok else 'SOME CHECK FAILED')
