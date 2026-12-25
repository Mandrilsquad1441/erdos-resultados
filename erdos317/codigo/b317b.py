#!/usr/bin/env python3
"""Independent check (method B) of B(n) = min{|N|>0 : N = sum_{k<=n} d_k*L/k, d_k in {-1,0,1}}.

Usage: python3 -I b317b.py n X   (or pairs "n X" on stdin)
Proves, independently of program A, that the least achievable N>0 equals X:
 1. For each prime p with p*p>n the residues R_p = {N mod p} are computed by brute force
    from the multiples jp (j<=n//p) directly with L//(j*p): only multiples of p matter mod p,
    because v_p(L)=1.
 2. Every N in [1,X] with N mod p in R_p for all such p is listed by a recursive CRT
    search that stops refining once the modulus exceeds X (no sorted class table).
 3. Each listed N is decided exactly: N - sum_p v_p (v_p = group sum consistent with N mod p)
    must equal (L/D)*a with a an achievable signed sum over the smooth numbers, the latter
    computed with a numpy boolean DP. Exact Python integers throughout.
Prints: n, X, number of listed candidates, the feasible ones, verdict.
"""
import sys, gc
from math import gcd
import site
sys.path.append(site.getusersitepackages())  # numpy lives in the user site; -I keeps cwd off sys.path
import numpy as np

def primes_upto(m):
    s = bytearray([1]) * (m + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(m ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(m + 1) if s[i]]

_cache = {}
def run(n, X):
    L = 1
    for k in range(1, n + 1): L = L * k // gcd(L, k)
    ps = primes_upto(n)
    big = [p for p in ps if p * p > n]
    small = [p for p in ps if p * p <= n]
    # group sums for big primes: value v = sum_j d_j * L//(j*p), keyed by v mod p
    groups = {}
    for p in big:
        m = n // p
        vals = {0}
        for j in range(1, m + 1):
            t = L // (j * p)
            vals = {v + e * t for v in vals for e in (-1, 0, 1)}
        byres = {}
        for v in vals: byres.setdefault(v % p, []).append(v)
        groups[p] = byres
    # recursive CRT enumeration of all N in [1, X] satisfying every residue condition
    order = sorted(big, key=lambda p: len(groups[p]) / p)
    cands = []
    def rec(i, r, M):
        if M > X:
            if r == 0 or r > X: return
            for q in order[i:]:
                if (r % q) not in groups[q]: return
            cands.append(r); return
        if i == len(order):
            # all primes used but modulus still <= X: list every representative
            N = r if r > 0 else M
            while N <= X:
                cands.append(N); N += M
            return
        p = order[i]
        Minv = pow(M % p, -1, p)
        for s in groups[p]:
            t = ((s - r) * Minv) % p
            rec(i + 1, r + t * M, M * p)
    rec(0, 0, 1)
    cands.sort()
    # smooth part: S = numbers whose prime factors are all small
    S = []
    for k in range(1, n + 1):
        x = k
        for p in small:
            while x % p == 0: x //= p
        if x == 1: S.append(k)
    D = 1
    for k in S: D = D * k // gcd(D, k)
    P = L // D
    steps = [D // k for k in S]
    Amax = sum(steps)
    key = tuple(S)
    if key not in _cache:
        _cache.clear()
        reach = np.zeros(2 * Amax + 1, dtype=bool); reach[Amax] = True
        for s in steps:
            new = reach.copy()
            new[s:] |= reach[:-s]
            new[:-s] |= reach[s:]
            reach = new
        _cache[key] = reach
    reach = _cache[key]
    def feasible(N):
        lists = [groups[p][N % p] for p in big]
        # depth-first over group choices, exact integers
        stack = [(0, N)]
        while stack:
            i, rem = stack.pop()
            if i == len(lists):
                if rem % P: raise SystemExit('divisibility violated: bug')
                a = rem // P
                if -Amax <= a <= Amax and reach[a + Amax]: return True
                continue
            for v in lists[i]: stack.append((i + 1, rem - v))
        return False
    feas = [N for N in cands if feasible(N)]
    ok = bool(feas) and feas[0] == X
    print(f"n={n} X={X} listed={len(cands)} feasible={feas[:3]} smooth={len(S)} D={D} verdict={'OK' if ok else 'MISMATCH'}")
    del rec, feasible; gc.collect()

if __name__ == '__main__':
    if len(sys.argv) == 3:
        run(int(sys.argv[1]), int(sys.argv[2]))
    else:  # pairs "n X" on stdin
        for line in sys.stdin:
            if line.strip():
                a, b = line.split(); run(int(a), int(b)); sys.stdout.flush()
