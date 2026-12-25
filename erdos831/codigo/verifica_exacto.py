#!/usr/bin/env python3
# Erdős #831: exact certificate for h(10)<=23, h(11)<=37, h(12)<=42, h(13)<=62, h(14)<=68, h(15)<=95, h(16)<=102.
# Standard library only (fractions, decimal). No floating-point decisions.
#
# Points lie on the hyperbola xy=1: for each index i, the two points (s_i, 1/s_i) and (-s_i, -1/s_i), u_i = s_i^2.
# For three points with parameter magnitudes s_a, s_b, s_c (an index may repeat once: the two points of a pair),
#     4R^2 = (u_a u_b + 1)(u_a u_c + 1)(u_b u_c + 1) / (u_a u_b u_c).
# Base field: z = the root in (4.37, 4.38) of p(z) = 3z^3 - 34z^2 + 148z - 248;  c = sqrt(z), d = sqrt(z-4);
#     u_i = (c*f_i(z) + d*g_i(z))/2 for i = 0..4 (f_i, g_i below);  1/u_i = (c*f_i - d*g_i)/2 (checked exactly).
# Extensions: u5 is a root in a certified interval of 4R^2(3,3,5) = 4R^2(2,3,4);
#             u6 is a root in a certified interval of 4R^2(0,1,6) = 4R^2(2,3,3);
#             u7 is a root in a certified interval of 4R^2(4,4,7) = 4R^2(3,5,6)   (intermediate value theorem).
import sys, itertools
from fractions import Fraction as Fr
from math import isqrt
from decimal import Decimal, getcontext

# ---------- cubic field F = Q[z]/(p) ----------
P = (Fr(-248), Fr(148), Fr(-34), Fr(3))           # coefficients of p, ascending
def f_red(c):
    c = list(c)
    while len(c) > 3:
        top = c.pop()                              # coefficient of z^k, k=len(c)
        k = len(c)
        # z^k = z^(k-3) * z^3, z^3 = -(P0 + P1 z + P2 z^2)/P3
        for i in range(3):
            c[k-3+i] -= top * P[i] / P[3]
    while len(c) < 3: c.append(Fr(0))
    return tuple(c)
def f_add(a,b): return tuple(x+y for x,y in zip(a,b))
def f_sub(a,b): return tuple(x-y for x,y in zip(a,b))
def f_mul(a,b):
    r=[Fr(0)]*5
    for i in range(3):
        for j in range(3): r[i+j]+=a[i]*b[j]
    return f_red(r)
def f_const(q): return (Fr(q),Fr(0),Fr(0))
Z  = (Fr(0),Fr(1),Fr(0))
Z4 = f_sub(Z, f_const(4))
F0, F1 = f_const(0), f_const(1)
# ---------- L = F[c,d]/(c^2 - z, d^2 - (z-4)); element (A,B,C,D) = A + B c + C d + D cd ----------
def l_add(x,y): return tuple(f_add(a,b) for a,b in zip(x,y))
def l_mul(x,y):
    A1,B1,C1,D1 = x; A2,B2,C2,D2 = y
    ZZ4 = f_mul(Z,Z4)
    A = f_add(f_add(f_mul(A1,A2), f_mul(f_mul(B1,B2),Z)), f_add(f_mul(f_mul(C1,C2),Z4), f_mul(f_mul(D1,D2),ZZ4)))
    B = f_add(f_add(f_mul(A1,B2), f_mul(B1,A2)), f_mul(f_add(f_mul(C1,D2), f_mul(D1,C2)), Z4))
    C = f_add(f_add(f_mul(A1,C2), f_mul(C1,A2)), f_mul(f_add(f_mul(B1,D2), f_mul(D1,B2)), Z))
    D = f_add(f_add(f_mul(A1,D2), f_mul(D1,A2)), f_add(f_mul(B1,C2), f_mul(C1,B2)))
    return (A,B,C,D)
L1 = (F1,F0,F0,F0)
def l_key(x): return tuple(tuple(a) for a in x)

def fq(*v): return tuple(Fr(t) for t in v)
f = [fq(1,0,0), fq(Fr(77,6),Fr(-29,6),Fr(5,8)), fq(Fr(50,3),-6,Fr(3,4)), fq(Fr(22,3),Fr(-19,6),Fr(1,2)), fq(5,Fr(-11,6),Fr(1,4))]
g = [fq(1,0,0), fq(Fr(-211,6),Fr(27,2),Fr(-15,8)), fq(32,Fr(-34,3),Fr(7,4)), fq(Fr(65,3),Fr(-49,6),Fr(5,4)), fq(Fr(-28,3),Fr(19,6),Fr(-1,2))]
if "--control" in sys.argv:   # negative control: perturb one coefficient of f_1 by 10^-12; the checker must fail
    f[1] = (f[1][0], f[1][1], f[1][2] + Fr(1, 10**12))
    print("NEGATIVE CONTROL: f_1 perturbed by 1e-12")
half = Fr(1,2)
U  = [ (F0, tuple(half*t for t in f[i]), tuple(half*t for t in g[i]), F0) for i in range(5)]
UB = [ (F0, tuple(half*t for t in f[i]), tuple(-half*t for t in g[i]), F0) for i in range(5)]
ok = True
def check(cond, msg):
    global ok
    if not cond: ok=False; print("FAIL:", msg)
for i in range(5):
    check(l_key(l_mul(U[i],UB[i])) == l_key(L1), "u_%d * ubar_%d != 1"%(i,i))
print("exact: u_i * (c f_i - d g_i)/2 = 1 for i=0..4:", ok)

# ---------- rigorous intervals ----------
class Iv:
    __slots__=("lo","hi")
    def __init__(s,lo,hi=None): s.lo=Fr(lo); s.hi=Fr(lo) if hi is None else Fr(hi); assert s.lo<=s.hi
    def __add__(s,o): o=o if isinstance(o,Iv) else Iv(o); return Iv(s.lo+o.lo,s.hi+o.hi)
    __radd__=__add__
    def __sub__(s,o): o=o if isinstance(o,Iv) else Iv(o); return Iv(s.lo-o.hi,s.hi-o.lo)
    def __rsub__(s,o): return Iv(o)-s
    def __mul__(s,o):
        o=o if isinstance(o,Iv) else Iv(o); p=[s.lo*o.lo,s.lo*o.hi,s.hi*o.lo,s.hi*o.hi]; return Iv(min(p),max(p))
    __rmul__=__mul__
    def __truediv__(s,o):
        o=o if isinstance(o,Iv) else Iv(o); assert o.lo>0 or o.hi<0, "division by interval containing 0"
        return s*Iv(1/o.hi,1/o.lo)
    def pos(s): return s.lo>0
    def neg(s): return s.hi<0
    def disjoint(s,o): return s.hi<o.lo or o.hi<s.lo
    def mid(s): return (s.lo+s.hi)/2
def peval(c,x): return c[0]+c[1]*x+c[2]*x*x
def p_of(x): return P[0]+P[1]*x+P[2]*x*x+P[3]*x*x*x
# z: bisection on rationals inside (4.37,4.38)
lo,hi=Fr(437,100),Fr(438,100)
check(p_of(lo)<0<p_of(hi), "sign change of p on (4.37,4.38)")
for _ in range(200):
    mid=(lo+hi)/2
    if p_of(mid)<0: lo=mid
    else: hi=mid
zI=Iv(lo,hi)
check(zI.lo>4, "z>4")
def sqrt_iv(I, k=10**70):
    l=Fr(isqrt(int(I.lo*k*k)),k); h=Fr(isqrt(int(I.hi*k*k)+1)+1,k)
    assert l*l<=I.lo and h*h>=I.hi; return Iv(l,h)
cI=sqrt_iv(zI); dI=sqrt_iv(zI-4)
def l_iv(x):
    A,B,C,D=x; return peval(A,zI)+peval(B,zI)*cI+peval(C,zI)*dI+peval(D,zI)*cI*dI
uI=[l_iv(U[i]) for i in range(5)]
for i in range(5):
    check(uI[i].pos(), "u_%d>0"%i)
    check((uI[i]*l_iv(UB[i])-1).lo<=0<= (uI[i]*l_iv(UB[i])-1).hi, "interval consistency")

def R4_iv(u,t):
    a,b,cc=t
    return (u[a]*u[b]+1)*(u[a]*u[cc]+1)*(u[b]*u[cc]+1)/(u[a]*u[b]*u[cc])
def R4_exact(t):
    a,b,cc=t
    N=l_mul(l_mul(l_add(l_mul(U[a],U[b]),L1), l_add(l_mul(U[a],U[cc]),L1)), l_add(l_mul(U[b],U[cc]),L1))
    return l_mul(N, l_mul(l_mul(UB[a],UB[b]),UB[cc]))

# ---------- extensions by the intermediate value theorem ----------
def ivt_root(eq_new, eq_old, idx, guess_lo, guess_hi, steps=120):
    # unknown u_idx; g(v) = 4R^2(eq_new)(v) - 4R^2(eq_old)(v)
    def gI(v):
        u=list(uI)+[None]*(idx+1-len(uI)); u[idx]=Iv(v)
        return R4_iv(u,eq_new)-R4_iv(u,eq_old)
    a,b=Fr(guess_lo),Fr(guess_hi); ga,gb=gI(a),gI(b)
    check((ga.pos() and gb.neg()) or (ga.neg() and gb.pos()), "IVT sign change for u_%d"%idx)
    sa=ga.pos()
    for _ in range(steps):
        m=(a+b)/2; gm=gI(m)
        if gm.pos()==sa and (gm.pos() or gm.neg()): a=m
        elif (gm.pos() or gm.neg()): b=m
        else: break
    ga,gb=gI(a),gI(b)
    check((ga.pos() and gb.neg()) or (ga.neg() and gb.pos()), "final IVT bracket for u_%d"%idx)
    return Iv(a,b)
import math
u5I=ivt_root((3,3,5),(2,3,4),5, Fr(math.exp(-3.1418)).limit_denominator(10**8), Fr(math.exp(-3.1416)).limit_denominator(10**8))
uI.append(u5I)
u6I=ivt_root((0,1,6),(2,3,3),6, Fr(math.exp(-4.1032)).limit_denominator(10**8), Fr(math.exp(-4.1030)).limit_denominator(10**8))
uI.append(u6I)
u7I=ivt_root((4,4,7),(3,5,6),7, Fr(math.exp(-3.1990)).limit_denominator(10**8), Fr(math.exp(-3.1988)).limit_denominator(10**8))
uI.append(u7I)
getcontext().prec=50
def dec(q): return str(Decimal(q.numerator)/Decimal(q.denominator))[:34]
for nm,I in (("u5",u5I),("u6",u6I),("u7",u7I)):
    print("%s in [%s, %s]  width %.1e"%(nm,dec(I.lo),dec(I.hi),float(I.hi-I.lo)))

# ---------- the five configurations ----------
CONF = {10:[2,2,2,2,2], 11:[2,1,2,2,2,2], 12:[2,2,2,2,2,2], 13:[2,1,2,2,2,2,2], 14:[2,2,2,2,2,2,2], 15:[2,1,2,2,2,2,2,2], 16:[2,2,2,2,2,2,2,2]}
IMPOSED = {5:((3,3,5),(2,3,4)), 6:((0,1,6),(2,3,3)), 7:((4,4,7),(3,5,6))}
exact_cache={}
results={}
for n,mult in CONF.items():
    m=len(mult); idx=range(m)
    check(sum(mult)==n, "point count")
    types=[t for t in itertools.combinations_with_replacement(idx,3) if all(t.count(i)<=mult[i] for i in t)]
    ntri=sum((8 if len(set(t))==3 else 2) if all(mult[i]==2 for i in set(t)) else
             (lambda t: (2**sum(1 for i in set(t) if mult[i]==2 and t.count(i)==1)))(t) for t in types)
    check(ntri==n*(n-1)*(n-2)//6, "triangle count n=%d"%n)
    # union-find of proven equalities
    par={t:t for t in types}
    def fd(t):
        while par[t]!=t: t=par[t]
        return t
    base=[t for t in types if max(t)<=4]
    for t in base:
        if t not in exact_cache: exact_cache[t]=l_key(R4_exact(t))
    bykey={}
    for t in base: bykey.setdefault(exact_cache[t],[]).append(t)
    for k,ts in bykey.items():
        for t in ts[1:]: par[fd(t)]=fd(ts[0])
    for j,(t1,t2) in IMPOSED.items():
        if j<m and t1 in par and t2 in par: par[fd(t1)]=fd(t2)
    classes={}
    for t in types: classes.setdefault(fd(t),[]).append(t)
    # intervals: every class must be separated from every other class
    ivs={t:R4_iv(uI,t) for t in types}
    reps=list(classes.keys())
    for i in range(len(reps)):
        for j in range(i+1,len(reps)):
            check(ivs[reps[i]].disjoint(ivs[reps[j]]), "classes %s,%s not separated (n=%d)"%(reps[i],reps[j],n))
    # general position: distinct points, no four concyclic (product of the four parameters != 1)
    for i in idx:
        for j in idx:
            if i<j: check(uI[i].disjoint(uI[j]), "u_%d,u_%d distinct"%(i,j))
    mn=None
    for q in itertools.combinations_with_replacement(idx,4):
        if any(q.count(i)>mult[i] for i in q): continue
        pr=uI[q[0]]*uI[q[1]]*uI[q[2]]*uI[q[3]]
        check(pr.hi<1 or pr.lo>1, "four points concyclic? %s"%(q,))
        dist=min(abs(pr.lo-1),abs(pr.hi-1)); mn=dist if mn is None else min(mn,dist)
    results[n]=(len(classes),len(types),mn,classes)
    print("n=%2d: %3d triangles, %2d types, %2d distinct circumradii; min |u_a u_b u_c u_d - 1| = %.4f"%(n,ntri,len(types),len(classes),float(mn)))
if "-v" in sys.argv:
    for n in CONF:
        print("n=%d classes with more than one type:"%n)
        for r,ts in results[n][3].items():
            if len(ts)>1: print("   ", " ".join("".join(map(str,t)) for t in ts), "  4R^2 ~ %.12f"%float(R4_iv(uI,ts[0]).mid()))
print("ALL CHECKS PASSED" if ok else "SOME CHECK FAILED")
sys.exit(0 if ok else 1)
