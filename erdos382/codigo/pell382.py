#!/usr/bin/env python3
# Erdos 382: the Pell family of bad intervals.
#   (1+sqrt2)^n = x_n + P_n sqrt2.
#   T_n = [x_n^2-1, x_n^2+1]            (3 consecutive integers, width 2)
#   I_n = T_n plus x_n^2 + 2(-1)^(n+1)  (4 consecutive integers, width 3)
# Program 1: uses the Pell identities and the factorisations of the Pell numbers P_m.
import sys, math, json
from math import gcd

MR_LIMIT = 3317044064679887385961981   # deterministic Miller-Rabin bound for bases 2..41 (Sorenson-Webster 2015)
BASES = (2,3,5,7,11,13,17,19,23,29,31,37,41)

def is_prime(n):
    if n < 2: return False
    for p in BASES:
        if n % p == 0: return n == p
    assert n < MR_LIMIT, "outside the proven deterministic range"
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in BASES:
        y = pow(a, d, n)
        if y in (1, n-1): continue
        for _ in range(s-1):
            y = y*y % n
            if y == n-1: break
        else:
            return False
    return True

def rho(n):
    # Pollard rho (Brent), deterministic sequence of constants
    if n % 2 == 0: return 2
    c = 1
    while True:
        y, r, q, g = 2, 1, 1, 1
        f = lambda v: (v*v + c) % n
        while g == 1:
            x = y
            for _ in range(r): y = f(y)
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(256, r-k)):
                    y = f(y); q = q*abs(x-y) % n
                g = gcd(q, n); k += 256
            r *= 2
        if g == n:
            g = 1
            while g == 1:
                ys = f(ys); g = gcd(abs(x-ys), n)
        if g != n: return g
        c += 1

def factor(n, out=None):
    if out is None: out = {}
    if n == 1: return out
    for p in (2,3,5,7,11,13,17,19,23,29,31,37,41,43,47):
        while n % p == 0:
            out[p] = out.get(p,0)+1; n //= p
    if n == 1: return out
    if is_prime(n):
        out[n] = out.get(n,0)+1; return out
    d = rho(n)
    factor(d, out); factor(n//d, out)
    return out

def pell(N):
    P = [0,1]; X = [1,1]
    for n in range(2, N+1):
        P.append(2*P[-1]+P[-2]); X.append(2*X[-1]+X[-2])
    return P, X

def main():
    N0 = int(sys.argv[1]) if len(sys.argv) > 1 else 30
    M = 2*N0+2
    P, X = pell(max(M, 2000)+2)
    # identities, n <= 2000
    for n in range(1, 2001):
        s = 1 if n % 2 == 0 else -1
        assert X[n]**2 - 2*P[n]**2 == s
        assert P[n+1]*P[n-1] - P[n]**2 == s
        assert X[n+1]*X[n-1] - X[n]**2 == -2*s
        assert P[2*n] == 2*P[n]*X[n] if 2*n <= len(P)-1 else True
        if n >= 2:
            lo = X[n]**2 - 1
            assert lo*(lo+1)*(lo+2) == 4*X[n]**2*P[n]**2*P[n-1]*P[n+1]
            ex = X[n]**2 - 2*s
            if 2*n+2 <= len(P)-1:
                assert lo*(lo+1)*(lo+2)*ex == X[n]**2*P[n]**2*P[2*n-2]*P[2*n+2]
    for a in range(1, 201):
        for b in range(1, 201):
            assert gcd(P[a], P[b]) == P[gcd(a, b)]
    print("identities (i)-(iv), product formulas for n<=2000 and gcd(P_a,P_b)=P_gcd(a,b) for a,b<=200: OK")
    fac = {m: factor(P[m]) for m in range(1, M+1)}
    for m in range(1, M+1):
        v = 1
        for p, e in fac[m].items(): v *= p**e
        assert v == P[m]
    g = {m: (max(fac[m]) if fac[m] else 1) for m in range(1, M+1)}
    G = {n: g[2*n] for n in range(1, N0+2)}
    rows = []
    rec = 0
    for n in range(2, N0+1):
        s = 1 if n % 2 == 0 else -1
        lo = X[n]**2 - 1
        critT = G[n] > max(g[n-1], g[n+1])
        critI = G[n] > max(G[n-1], G[n+1])
        # exact decision from the factorisations: exponent of the top prime in the product
        prodT = {}
        for f, mult in ((fac[2*n], 2), (fac[n-1], 1), (fac[n+1], 1)):
            for p, e in f.items(): prodT[p] = prodT.get(p, 0) + mult*e
        prodT[2] = prodT.get(2, 0)  # 4 x^2 P^2 P P = P_{2n}^2 P_{n-1} P_{n+1}
        topT = max(prodT); badT = prodT[topT] >= 2
        prodI = {}
        for f, mult in ((fac[2*n], 2), (fac[2*n-2], 1), (fac[2*n+2], 1)):
            for p, e in f.items(): prodI[p] = prodI.get(p, 0) + mult*e
        # x^2 P^2 P_{2n-2} P_{2n+2} = P_{2n}^2 P_{2n-2} P_{2n+2} / 4
        prodI[2] -= 2
        topI = max(prodI); badI = prodI[topI] >= 2
        assert (not critT) or badT
        assert (not critI) or badI
        is_rec = G[n] > rec
        rec = max(rec, G[n])
        rows.append(dict(n=n, x=X[n], u=lo if s == -1 else lo-1, lowT=lo, G=G[n], record=is_rec,
                         critT=critT, badT=badT, topT=topT, critI=critI, badI=badI, topI=topI,
                         extra=X[n]**2 - 2*s))
    # record statement of Theorem A: every record n has T_n or T_{n+1} bad
    for r in rows:
        if r['record'] and r['n'] < N0:
            nxt = [q for q in rows if q['n'] == r['n']+1][0]
            assert r['badT'] or nxt['badT'], r['n']
    print("n  G(n)=P+(P_2n)  record  T_n bad  I_n bad   [u,v] of T_n")
    for r in rows:
        print(r['n'], r['G'], int(r['record']), int(r['badT']), int(r['badI']), r['lowT'], r['lowT']+2)
    print("bad T_n for n =", [r['n'] for r in rows if r['badT']])
    print("bad I_n for n =", [r['n'] for r in rows if r['badI']])
    print("criterion T misses (bad but criterion false):", [r['n'] for r in rows if r['badT'] and not r['critT']])
    print("criterion I misses (bad but criterion false):", [r['n'] for r in rows if r['badI'] and not r['critI']])
    json.dump(dict(N0=N0, rows=rows, pell_factorisations={str(m): {str(p): e for p, e in fac[m].items()} for m in fac}),
              open('pell382_N%d.json' % N0, 'w'), indent=0)

main()
