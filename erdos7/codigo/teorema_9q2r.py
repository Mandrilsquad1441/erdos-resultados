#!/usr/bin/env python3
"""Checks for Theorem 1 (u(9 q^2 r)), independent of the search programs.
(1) Polynomial identity: T(9q^2r) + r + 4q + 7 == 5q^2 r - 9q^2 - 9qr - 9r + 7q + 7, where
    T = phi(M) - sum over composite d | M of phi(M)/phi(d), checked as polynomials (on a grid of
    integer points large enough to determine them) and for every pair of primes used below.
(2) The explicit construction of section 4 (upper bound): builds one residue class for EVERY divisor
    d > 1 of M = 9 q^2 r, counts the uncovered residues of Z/M by the definition, and compares with
    the formula, for all distinct primes 5 <= q, r <= LIMIT.
Usage: python3 -I teorema_9q2r.py LIMIT"""
import sys
def isprime(n):
    if n < 2: return False
    i = 2
    while i * i <= n:
        if n % i == 0: return False
        i += 1
    return True
def T_formula(q, r):
    # sizes phi(M)/phi(d) for the 14 composite divisors, written out
    phi = 6 * q * (q - 1) * (r - 1)
    sizes = [q*(q-1)*(r-1),   # 9
             6*(r-1),         # q^2
             3*q*(r-1),       # 3q
             3*q*(q-1),       # 3r
             6*q,             # qr
             q*(r-1),         # 9q
             q*(q-1),         # 9r
             3*(r-1),         # 3q^2
             6,               # q^2 r
             3*q,             # 3qr
             (r-1),           # 9q^2
             q,               # 9qr
             3,               # 3q^2 r
             1]               # 9q^2 r
    return phi - sum(sizes)
def closed(q, r): return 5*q*q*r - 9*q*q - 9*q*r - 9*r + 7*q + 7
def phi_n(n):
    res, m, p = n, n, 2
    while p * p <= m:
        if m % p == 0:
            while m % p == 0: m //= p
            res -= res // p
        p += 1
    if m > 1: res -= res // m
    return res
# (1) identity on a 6x3 grid (degree <= 3 in q, <= 1 in r) and T via the general definition for primes
ok1 = all(T_formula(q, r) + r + 4*q + 7 == closed(q, r) for q in range(10, 16) for r in range(20, 23))
def crt(parts):
    # parts: list of (residue, modulus) with pairwise coprime moduli
    x, m = 0, 1
    for a, n in parts:
        # solve x + m*k = a (mod n)
        k = ((a - x) * pow(m, -1, n)) % n
        x, m = x + m * k, m * n
    return x % m, m
def construction(q, r):
    M = 9 * q * q * r
    spec = {  # divisor -> list of (residue, modulus) on its prime-power parts
        3: [(0, 3)], q: [(0, q)], r: [(0, r)],
        9: [(1, 9)],
        q*q: [(1, q*q)],
        q*r: [(3, q), (1, r)],
        q*q*r: [(3 + q, q*q), (4, r)],
        3*r: [(2, 3), (2, r)],
        3*q: [(2, 3), (2, q)],
        3*q*q: [(2, 3), (1 + q, q*q)],
        3*q*r: [(2, 3), (3, q), (3, r)],
        3*q*q*r: [(2, 3), (4, q*q), (1, r)],
        9*q: [(7, 9), (2, q)],
        9*q*q: [(7, 9), (1 + q, q*q)],
        9*q*r: [(7, 9), (4, q), (1, r)],
        9*r: [(4, 9), (2, r)],
    }
    cov = bytearray(M)
    for d, parts in spec.items():
        a, m = crt(parts); assert m == d
        cov[a::d] = b"\x01" * len(range(a, M, d))
    divs = [d for d in range(2, M + 1) if M % d == 0]
    assert sorted(list(spec) + [M]) == divs, (q, r)
    unc = M - sum(cov)
    return unc - 1 if unc > 0 else 0       # the class mod M takes one uncovered residue
LIMIT = int(sys.argv[1]) if len(sys.argv) > 1 else 60
pairs = [(q, r) for q in range(5, LIMIT + 1) for r in range(5, LIMIT + 1) if q != r and isprime(q) and isprime(r)]
ok2 = 0; bad = []
for q, r in pairs:
    M = 9 * q * q * r
    Tdef = phi_n(M) - sum(phi_n(M) // phi_n(d) for d in range(2, M + 1) if M % d == 0 and not isprime(d))
    if Tdef != T_formula(q, r): bad.append(("T", q, r)); continue
    if construction(q, r) == closed(q, r): ok2 += 1
    else: bad.append(("constr", q, r, construction(q, r), closed(q, r)))
print("polynomial identity T + r + 4q + 7 = closed form:", ok1)
print("prime pairs 5 <= q, r <=", LIMIT, ":", len(pairs), " construction attains the formula:", ok2, " failures:", bad[:5])
