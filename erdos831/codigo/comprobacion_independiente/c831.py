# Independent check of the Erdos #831 configurations (Claude Opus 5.5), written from the
# definitions in the write-up only. Standard library only.
#  (1) exact: every radius coincidence among the 30 base types is checked in Q[z,c,d]/(p, c^2-z, d^2-z+4)
#  (2) numeric (330 digits): Cartesian circumradii of every triple, for n = 10..16
#  (3) own bisection for u5, u6, u7 (sign change of the defining equation)
#  (4) general position: min |collinearity det|, min |concyclicity det| over all triples / 4-subsets
#  (5) negative control: perturb u0 by 1e-30 and recount
import sys, itertools
from fractions import Fraction as F
from decimal import Decimal as D, getcontext
getcontext().prec = 330
TOL = D('1e-100')

P = [F(-248), F(148), F(-34), F(3)]           # p(z) = 3z^3 - 34z^2 + 148z - 248
def p_eval(z): return ((P[3]*0 + D(3))*z - 34)*z*z + 148*z - 248 if False else D(3)*z**3 - 34*z**2 + 148*z - 248
lo, hi = D('4.37'), D('4.38'); assert p_eval(lo) * p_eval(hi) < 0
for _ in range(1200):
    mid = (lo + hi) / 2
    if p_eval(lo) * p_eval(mid) <= 0: hi = mid
    else: lo = mid
z = (lo + hi) / 2; c = z.sqrt(); d = (z - 4).sqrt()
FG = [  # (f_i, g_i) as coefficient lists [1, z, z^2], from the table in section 3.1
 ([F(1)], [F(1)]),
 ([F(77,6), F(-29,6), F(5,8)], [F(-211,6), F(27,2), F(-15,8)]),
 ([F(50,3), F(-6), F(3,4)], [F(32), F(-34,3), F(7,4)]),
 ([F(22,3), F(-19,6), F(1,2)], [F(65,3), F(-49,6), F(5,4)]),
 ([F(5), F(-11,6), F(1,4)], [F(-28,3), F(19,6), F(-1,2)]),
]
def pnum(co): return sum(D(x.numerator) / D(x.denominator) * z**k for k, x in enumerate(co))
U = [(c * pnum(f) + d * pnum(g)) / 2 for f, g in FG]
print('z =', str(z)[:42]); print('u0..u4 =', [str(u)[:16] for u in U])

# ---------- exact arithmetic in Q[z,c,d] ----------
def pmul(a, b):
    r = [F(0)] * (len(a) + len(b) - 1)
    for i, x in enumerate(a):
        for j, y in enumerate(b): r[i + j] += x * y
    while len(r) > 3:                       # z^3 = (34 z^2 - 148 z + 248)/3
        t = r.pop()
        k = len(r) - 3
        r[k + 2] += t * F(34, 3); r[k + 1] += t * F(-148, 3); r[k] += t * F(248, 3)
    return r + [F(0)] * (3 - len(r))
def padd(a, b): return [x + y for x, y in zip(a + [F(0)] * (3 - len(a)), b + [F(0)] * (3 - len(b)))]
ZERO = {(0, 0): [F(0)] * 3, (1, 0): [F(0)] * 3, (0, 1): [F(0)] * 3, (1, 1): [F(0)] * 3}
def eadd(x, y): return {k: padd(x[k], y[k]) for k in ZERO}
def eneg(x): return {k: [-t for t in x[k]] for k in ZERO}
def emul(x, y):
    r = {k: [F(0)] * 3 for k in ZERO}
    for (a1, b1), p1 in x.items():
        for (a2, b2), p2 in y.items():
            q = pmul(p1, p2)
            if a1 + a2 == 2: q = pmul(q, [F(0), F(1)])
            if b1 + b2 == 2: q = pmul(q, [F(-4), F(1)])
            k = ((a1 + a2) % 2, (b1 + b2) % 2); r[k] = padd(r[k], q)
    return r
def const(v): e = {k: [F(0)] * 3 for k in ZERO}; e[(0, 0)] = [F(v), F(0), F(0)]; return e
UE = []
for f, g in FG:
    e = {k: [F(0)] * 3 for k in ZERO}
    e[(1, 0)] = [x / 2 for x in f] + [F(0)] * (3 - len(f)); e[(0, 1)] = [x / 2 for x in g] + [F(0)] * (3 - len(g))
    UE.append(e)
def ND_exact(t):
    i, j, k = t; one = const(1)
    N = emul(emul(eadd(one, emul(UE[i], UE[j])), eadd(one, emul(UE[j], UE[k]))), eadd(one, emul(UE[k], UE[i])))
    return N, emul(emul(UE[i], UE[j]), UE[k])
def is_zero(e): return all(x == 0 for v in e.values() for x in v)

def R4(t, u):  # 4R^2 from the u-values of the triangle's pair indices (the hyperbola product formula)
    i, j, k = t
    return (1 + u[i] * u[j]) * (1 + u[j] * u[k]) * (1 + u[k] * u[i]) / (u[i] * u[j] * u[k])
def types(m, odd_drop=None):
    ts = list(itertools.combinations(range(m), 3)) + [(a, a, b) for a in range(m) for b in range(m) if a != b]
    if odd_drop is not None: ts = [t for t in ts if not (t[0] == t[1] == odd_drop)]
    return ts
def clusters(vals):
    s = sorted(vals, key=lambda kv: kv[1]); out = [[s[0]]]
    for kv in s[1:]:
        if abs(kv[1] - out[-1][-1][1]) <= TOL * abs(kv[1]): out[-1].append(kv)
        else: out.append([kv])
    gaps = [abs(out[i + 1][0][1] - out[i][-1][1]) / abs(out[i][-1][1]) for i in range(len(out) - 1)]
    return out, min(gaps)

# ---------- (1) base: numeric clusters, then exact proof of each within-cluster equality ----------
base = types(5); cl, gap = clusters([(t, R4(t, U)) for t in base])
nexact = 0
for grp in cl:
    for (t1, _), (t2, _) in zip(grp, grp[1:]):
        N1, D1 = ND_exact(t1); N2, D2 = ND_exact(t2)
        assert is_zero(eadd(emul(N1, D2), eneg(emul(N2, D1)))), (t1, t2)
        nexact += 1
print(f'(1) base: {len(base)} types, {len(cl)} radius classes, {nexact} coincidences proved exactly; min relative gap between classes {float(gap):.4g}')
print('    classes with >1 type:', [[ ''.join(map(str, t)) for t, _ in g] for g in cl if len(g) > 1])

# ---------- (3) own bisection for the extension parameters ----------
def bisect(fun, a, b, it=520):  # width ~1e-160, far above the 330-digit working precision
    fa, fb = fun(a), fun(b); assert fa * fb < 0, 'no sign change'
    for _ in range(it):
        mmid = (a + b) / 2; fm = fun(mmid)
        if fa * fm <= 0: b, fb = mmid, fm
        else: a, fa = mmid, fm
    assert fa * fb < 0 and b > a
    return a, b, fa, fb
def ext(tA, tB, idx, guess):
    def fun(x):
        uu = U + [x]; return R4(tA, uu) - R4(tB, uu)
    g = D(guess); a, b, fa, fb = bisect(fun, g * D('0.999'), g * D('1.001'))
    U.append((a + b) / 2)
    print(f'(3) u{idx}: 4R^2{tA} = 4R^2{tB}: sign change on an interval of width {float(b - a):.1e}; '
          f'F at the ends {float(fa):+.1e}, {float(fb):+.1e} (opposite signs, far above rounding); u{idx} = {str(U[-1])[:36]}')
    return U[-1]
claimed = {5: '0.04320835665409776670508652538645', 6: '0.01652103232640195524945630516468', 7: '0.04080574642872893980162615646306'}
ext((3, 3, 5), (2, 3, 4), 5, '0.0432083566'); ext((0, 1, 6), (2, 3, 3), 6, '0.0165210323'); ext((4, 4, 7), (3, 5, 6), 7, '0.0408057464')
for k, v in claimed.items(): assert abs(U[k] - D(v)) < D('1e-31'), k
print('    the write-up\'s u5, u6, u7 agree with my roots to all 32 printed digits')

# ---------- (2)+(4) every n: Cartesian radii of all triples, general position ----------
def points(m, drop_minus1=False):
    pts = []
    for i in range(m):
        s = U[i].sqrt(); pts.append((s, 1 / s, i, '+'))
        if not (drop_minus1 and i == 1): pts.append((-s, -1 / s, i, '-'))
    return pts
def cart(pts):
    vals, mincol = [], None
    for A, B, C in itertools.combinations(pts, 3):
        cr = (B[0] - A[0]) * (C[1] - A[1]) - (B[1] - A[1]) * (C[0] - A[0])
        mincol = abs(cr) if mincol is None else min(mincol, abs(cr))
        a2 = (B[0] - C[0]) ** 2 + (B[1] - C[1]) ** 2; b2 = (A[0] - C[0]) ** 2 + (A[1] - C[1]) ** 2; c2 = (A[0] - B[0]) ** 2 + (A[1] - B[1]) ** 2
        vals.append(((A[2], B[2], C[2]), a2 * b2 * c2 / cr ** 2))
    mincyc = None
    for Q in itertools.combinations(pts, 4):
        M = [[q[0] ** 2 + q[1] ** 2, q[0], q[1], D(1)] for q in Q]
        def det(M):
            if len(M) == 1: return M[0][0]
            return sum((-1) ** j * M[0][j] * det([r[:j] + r[j + 1:] for r in M[1:]]) for j in range(len(M)))
        v = abs(det(M)); mincyc = v if mincyc is None else min(mincyc, v)
    return vals, mincol, mincyc
EXP = {10: 23, 11: 37, 12: 42, 13: 62, 14: 68, 15: 95, 16: 102}
ok = True
for n in range(10, 17):
    m = (n + 1) // 2; pts = points(m, drop_minus1=(n % 2 == 1)); assert len(pts) == n
    vals, mincol, mincyc = cart(pts)
    cl, gap = clusters(vals)
    # the Cartesian count (no lemma used) must equal the count of type classes (hyperbola product formula)
    tcls = clusters([(t, R4(t, U)) for t in types(m, 1 if n % 2 else None)])[0]
    print(f'(2) n={n}: {len(vals)} triangles -> {len(cl)} distinct radii (claimed {EXP[n]}); types {len(types(m, 1 if n % 2 else None))} -> {len(tcls)} classes; '
          f'min rel gap {float(gap):.3g}; min|collinear det| {float(mincol):.3g}; min|concyclic det| {float(mincyc):.3g}')
    ok &= (len(cl) == EXP[n] == len(tcls)) and mincol > D('1e-3') and mincyc > D('1e-3') and gap > D('1e-3')
print('ALL CHECKS PASSED' if ok else 'SOME CHECK FAILED')

# ---------- (5) negative control ----------
U0 = U[0]; U[0] = U0 + D('1e-30')
vals, _, _ = cart(points(5)); print('(5) control: u0 + 1e-30 gives', len(clusters(vals)[0]), 'distinct radii for n=10 (expected 30, all coincidences broken)')
U[0] = U0
