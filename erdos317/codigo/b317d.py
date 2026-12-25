#!/usr/bin/env python3
"""Local-condition lower bound for B(n) (method D, independent of b317a/b317c).

Lemma (elementary): if N = sum_{k<=n} d_k L/k with d_k in {-1,0,1} and q = p^e with e = v_p(L),
then L/k == 0 (mod q) whenever p does not divide k, so
      N mod q  lies in  R_q = { sum_{p | k} d_k L/k  mod q }.
R_q is computed exactly by a DP on residues mod q over the multiples of p (no enumeration of N).
Then every N in [1, X] that satisfies N mod q in R_q for all primes p <= n is listed by a recursive
CRT search that stops refining when the modulus exceeds X.
Usage: python3 -I b317d.py  < pairs   (lines "n X");  prints the listed N for each n.
If the only listed N is X and X has a verified witness, then B(n) = X.
"""
import sys
from math import gcd

def primes_upto(m):
    return [p for p in range(2, m + 1) if all(p % d for d in range(2, int(p ** 0.5) + 1))]

def run(n, X):
    L = 1
    for k in range(1, n + 1): L = L * k // gcd(L, k)
    conds = []
    for p in primes_upto(n):
        q = 1
        while q * p <= n: q *= p
        R = {0}
        for k in range(p, n + 1, p):
            t = (L // k) % q
            R = {(r + e * t) % q for r in R for e in (-1, 0, 1)}
        if len(R) < q: conds.append((len(R) / q, q, R))
    conds.sort()
    out = []
    def rec(i, r, M):
        if M > X:
            if 1 <= r <= X and all(r % q in R for _, q, R in conds[i:]): out.append(r)
            return
        if i == len(conds):
            N = r if r > 0 else M
            while N <= X: out.append(N); N += M
            return
        _, q, R = conds[i]
        Minv = pow(M % q, -1, q)
        for s in R:
            rec(i + 1, r + ((s - r) * Minv % q) * M, M * q)
    rec(0, 0, 1)
    out.sort()
    tag = 'EXACT' if out == [X] else ('X_LISTED' if X in out else 'X_MISSING')
    print(f"n={n} X={X} conditions={len(conds)} listed={len(out)} first={out[:4]} {tag}")
    sys.stdout.flush()

if __name__ == '__main__':
    for line in sys.stdin:
        if line.strip():
            a, b = line.split(); run(int(a), int(b))
