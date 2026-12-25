#!/usr/bin/env python3
# Independent numerical cross-check (Decimal, 90 digits) from raw Cartesian coordinates.
# Does NOT use the product formula for the circumradius: R^2 = |AB|^2 |BC|^2 |CA|^2 / (4 * cross^2).
import itertools
from decimal import Decimal as D, getcontext
getcontext().prec = 90
def newton_root(fun, x0, it=200):
    x = D(x0)
    for _ in range(it):
        h = D(10) ** -40
        fx = fun(x); dfx = (fun(x + h) - fun(x - h)) / (2 * h)
        nx = x - fx / dfx
        if abs(nx - x) < D(10) ** -85: return nx
        x = nx
    return x
z = newton_root(lambda t: 3*t**3 - 34*t**2 + 148*t - 248, "4.377")
c = z.sqrt(); d = (z - 4).sqrt()
F = [(1,0,0),(D(77)/6,D(-29)/6,D(5)/8),(D(50)/3,-6,D(3)/4),(D(22)/3,D(-19)/6,D(1)/2),(5,D(-11)/6,D(1)/4)]
G = [(1,0,0),(D(-211)/6,D(27)/2,D(-15)/8),(32,D(-34)/3,D(7)/4),(D(65)/3,D(-49)/6,D(5)/4),(D(-28)/3,D(19)/6,D(-1)/2)]
ev = lambda q: D(q[0]) + D(q[1])*z + D(q[2])*z*z
u = [(c*ev(F[i]) + d*ev(G[i])) / 2 for i in range(5)]
def pt(uu, sign): s = uu.sqrt(); return (sign*s, sign/s)
def R2(A, B, C):
    ab = (A[0]-B[0])**2 + (A[1]-B[1])**2; bc = (B[0]-C[0])**2 + (B[1]-C[1])**2; ca = (C[0]-A[0])**2 + (C[1]-A[1])**2
    cr = (B[0]-A[0])*(C[1]-A[1]) - (B[1]-A[1])*(C[0]-A[0])
    return ab*bc*ca / (4*cr*cr)
def bisect(fun, lo, hi):
    lo, hi = D(lo), D(hi); flo = fun(lo)
    for _ in range(290):
        mid = (lo + hi) / 2; fm = fun(mid)
        if (fm < 0) == (flo < 0): lo, flo = mid, fm
        else: hi = mid
    return (lo + hi) / 2
# u5: R(points of index 3 (both), one point of index 5) = R(one point each of 2,3,4)
def e5(v): return R2(pt(u[3],1), pt(u[3],-1), pt(v,1)) - R2(pt(u[2],1), pt(u[3],1), pt(u[4],1))
u.append(bisect(e5, "0.0431", "0.0433"))
def e6(v): return R2(pt(u[0],1), pt(u[1],1), pt(v,1)) - R2(pt(u[2],1), pt(u[3],1), pt(u[3],-1))
u.append(bisect(e6, "0.0165", "0.01655"))
def e7(v): return R2(pt(u[4],1), pt(u[4],-1), pt(v,1)) - R2(pt(u[3],1), pt(u[5],1), pt(u[6],1))
u.append(bisect(e7, "0.04078", "0.04084"))
print("u =", [str(x)[:22] for x in u])
CONF = {10:[2,2,2,2,2], 11:[2,1,2,2,2,2], 12:[2,2,2,2,2,2], 13:[2,1,2,2,2,2,2], 14:[2,2,2,2,2,2,2], 15:[2,1,2,2,2,2,2,2], 16:[2,2,2,2,2,2,2,2]}
for n, mult in CONF.items():
    P = []
    for i, mu in enumerate(mult):
        P.append(pt(u[i], 1))
        if mu == 2: P.append(pt(u[i], -1))
    assert len(P) == n
    vals = sorted(R2(*t) for t in itertools.combinations(P, 3))
    cl = 1; gapmin = None; tie = D(0)
    for a, b in zip(vals, vals[1:]):
        r = (b - a) / b
        if r < D(10) ** -60: tie = max(tie, r)
        else:
            cl += 1; gapmin = r if gapmin is None else min(gapmin, r)
    mincross = min(abs((B[0]-A[0])*(C[1]-A[1]) - (B[1]-A[1])*(C[0]-A[0])) for A, B, C in itertools.combinations(P, 3))
    def det4(Q):
        M = [[q[0], q[1], q[0]**2 + q[1]**2, D(1)] for q in Q]
        # Laplace/Gauss elimination on a 4x4
        M = [row[:] for row in M]; det = D(1)
        for i in range(4):
            p = max(range(i, 4), key=lambda k: abs(M[k][i]))
            if M[p][i] == 0: return D(0)
            if p != i: M[i], M[p] = M[p], M[i]; det = -det
            det *= M[i][i]
            for k in range(i+1, 4):
                fct = M[k][i] / M[i][i]
                for j in range(i, 4): M[k][j] -= fct * M[i][j]
        return det
    mindet = min(abs(det4(Q)) for Q in itertools.combinations(P, 4))
    print("n=%2d: %3d triangles -> %2d distinct circumradii (largest relative spread inside a class %.1e, smallest relative gap between classes %.4f); min |collinearity det| %.4f; min |concyclicity det| %.4f"
          % (n, len(vals), cl, tie, gapmin, mincross, mindet))
