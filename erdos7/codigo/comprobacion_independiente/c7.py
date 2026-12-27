# Independent check (coordinator) of Theorem 1 for Erdos #7, M = 9 q^2 r.
# (1) the construction, counted from the definition over all of Z/M;
# (2) T(M) from the definition and the identity T + r + 4q + 7 = formula;
# (3) the "exclusive-range" density formula, to see that it does NOT give this value.
import sys
from fractions import Fraction
def primes(n): return [p for p in range(5, n+1) if all(p % d for d in range(2, int(p**.5)+1))]
def crt(parts):           # parts: list of (residue, modulus), coprime moduli
    x, m = 0, 1
    for c, n in parts:
        # solve x + m*k = c (mod n)
        k = ((c - x) * pow(m, -1, n)) % n; x += m*k; m *= n
    return x % m, m
def phi_pp(p, e): return 1 if e == 0 else (p-1)*p**(e-1)
def construction_uncovered(q, r):
    M = 9*q*q*r; cov = bytearray(M)
    Q2 = q*q
    cls = [  # list of components (c, n) per divisor
        [(0,3)], [(0,q)], [(0,r)], [(1,9)], [(1,Q2)], [(3,q),(1,r)], [((3+q)%Q2,Q2),(4,r)],
        [(2,3),(2,q)], [(2,3),(2,r)], [(2,3),((1+q)%Q2,Q2)], [(2,3),(3,q),(3,r)], [(2,3),(4,Q2),(1,r)],
        [(7,9),(2,q)], [(7,9),((1+q)%Q2,Q2)], [(7,9),(4,q),(1,r)], [(4,9),(2,r)] ]
    mods = set()
    for parts in cls:
        c, d = crt(parts); mods.add(d)
        n = len(range(c, M, d)); cov[c::d] = b'\x01'*n
    divs = {3**i * q**j * r**k for i in range(3) for j in range(3) for k in range(2)} - {1}
    assert mods == divs - {M}, (sorted(mods), sorted(divs))
    return M, M - sum(cov)
def T(q, r):
    M = 9*q*q*r; ph = phi_pp(3,2)*phi_pp(q,2)*phi_pp(r,1); t = ph
    for i in range(3):
        for j in range(3):
            for k in range(2):
                d = 3**i*q**j*r**k
                nprime = (i>0)+(j>0)+(k>0)
                if d == 1 or (nprime == 1 and (i+j+k) == 1): continue   # skip 1 and primes
                t -= ph // (phi_pp(3,i)*phi_pp(q,j)*phi_pp(r,k))
    return t
def formula(q, r): return 5*q*q*r - 9*q*q - 9*q*r - 9*r + 7*q + 7
def exclusive(q, r):
    M = 9*q*q*r; X = [Fraction(1,3)+Fraction(1,9), Fraction(1,q)+Fraction(1,q*q), Fraction(1,r)]
    b = {0:1, 1:-1, 2:0, 3:1}
    from itertools import combinations
    s = 0
    for h in range(4):
        for I in combinations(range(3), h):
            pr = Fraction(1)
            for i in I: pr *= X[i]
            s += b[h]*pr
    return M*s
lim = int(sys.argv[1]) if len(sys.argv) > 1 else 31
ok = bad = 0
for q in primes(lim):
    for r in primes(lim):
        if q == r: continue
        M, unc = construction_uncovered(q, r)
        u_up = unc - 1                     # class mod M on one uncovered unit
        f = formula(q, r); t = T(q, r)
        good = (u_up == f) and (t + r + 4*q + 7 == f) and (formula(q,r) - exclusive(q,r) == 3*q + 3)
        ok += good; bad += (not good)
        if not good: print('MISMATCH', q, r, M, u_up, f, t)
print(f'pairs q,r<= {lim}: ok={ok} bad={bad}')
