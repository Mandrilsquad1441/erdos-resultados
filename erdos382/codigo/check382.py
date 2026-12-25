#!/usr/bin/env python3
# Erdos 382 -- independent check (program 2). Uses NO Pell identity:
#  (A) exhaustive: all bad intervals of 3 and of 4 consecutive integers below L (definition only),
#  (B) direct: factor every integer of T_n and I_n (n<=N0) and apply the definition.
# "bad" = the largest prime q dividing the product of the interval has q^2 | product.
import sys, json
from math import gcd, isqrt
import numpy as np

def gpf_sieve(L):
    g = np.zeros(L+1, dtype=np.int64)
    comp = np.zeros(L+1, dtype=bool)
    for p in range(2, L+1):
        if not comp[p]:
            comp[p*p::p] = True
            g[p::p] = p          # ascending primes: the last write is the largest prime factor
    return g

def bad_def(nums, g):
    q = max(int(g[m]) for m in nums)
    e = 0
    for m in nums:
        while m % q == 0:
            m //= q; e += 1
    return e >= 2

def part_A(L):
    g = gpf_sieve(L+4)
    res = {}
    for k in (3, 4):
        # vectorised prefilter: the maximum gpf q must divide some element by q^2, or two elements
        idx = np.arange(2, L, dtype=np.int64)
        cols = [g[2+j:L+j] for j in range(k)]
        q = cols[0].copy()
        for c in cols[1:]: q = np.maximum(q, c)
        cnt = np.zeros(L-2, dtype=np.int64)
        for j in range(k):
            m = idx + j
            d = (m % q == 0)
            cnt += d
            cnt += d & ((m // q) % q == 0)
        cand = idx[cnt >= 2]
        out = []
        for u in cand:
            u = int(u)
            nums = list(range(u, u+k))
            assert bad_def(nums, g)
            out.append(u)
        res[k] = out
    return res

def is_prime(n):
    if n < 2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37):   # proven deterministic below 3.3e24
        y = pow(a, d, n)
        if y == 1 or y == n-1: continue
        for _ in range(s-1):
            y = y*y % n
            if y == n-1: break
        else: return False
    return True

def floyd(n):
    c = 1
    while True:
        a = b = 2; d = 1
        while d == 1:
            a = (a*a + c) % n
            b = (b*b + c) % n; b = (b*b + c) % n
            d = gcd(abs(a-b), n)
        if d != n: return d
        c += 2

def factor(n):
    assert n < 3317044064679887385961981
    f = {}
    p = 2
    while p < 200000 and p*p <= n:
        while n % p == 0:
            f[p] = f.get(p, 0) + 1; n //= p
        p += 1 if p == 2 else 2
    stack = [n] if n > 1 else []
    while stack:
        m = stack.pop()
        if is_prime(m): f[m] = f.get(m, 0) + 1
        else:
            d = floyd(m); stack += [d, m//d]
    return f

def bad_fact(nums):
    tot = {}
    for m in nums:
        fm = factor(m)
        v = 1
        for p, e in fm.items():
            v *= p**e; tot[p] = tot.get(p, 0) + e
        assert v == m
    q = max(tot)
    return tot[q] >= 2, q

def main():
    L = int(sys.argv[1]); N0 = int(sys.argv[2]); ref = sys.argv[3]
    A = part_A(L)
    print("bad intervals of 3 consecutive integers with first element u < %d: %d" % (L, len(A[3])))
    print("bad intervals of 4 consecutive integers with first element u < %d: %d" % (L, len(A[4])))
    print("first of 3:", A[3][:25]); print("first of 4:", A[4][:25])
    R = json.load(open(ref))['rows']
    S3, S4 = set(A[3]), set(A[4])
    # (x,y) -> (x+2y, x+y) starting from (1,1): all solutions of x^2-2y^2=+-1 (checked by isqrt below)
    x, y = 1, 1
    okA = okB = 0
    for n in range(2, N0+1):
        x, y = x+2*y, x+y
        s = x*x - 2*y*y
        assert s in (1, -1) and isqrt(2*y*y + s) == x
        r = R[n-2]; assert r['n'] == n and r['x'] == x
        T = [x*x-1, x*x, x*x+1]
        e = x*x - 2*s
        I = sorted(T + [e]); assert I[3]-I[0] == 3
        bT, qT = bad_fact(T); bI, qI = bad_fact(I)
        assert bT == r['badT'] and qT == r['topT'], n
        assert bI == r['badI'] and qI == r['topI'], n
        okB += 1
        if x*x+2 <= L - 2:
            assert (T[0] in S3) == bT and (I[0] in S4) == bI, n
            okA += 1
    print("part B: T_n and I_n decided by direct factorisation for n=2..%d, all %d agree with program 1" % (N0, okB))
    print("part A: Pell intervals below L agree with the exhaustive list for %d values of n" % okA)
    json.dump({'L': L, 'bad3': A[3], 'bad4': A[4]}, open('exhaustive_L%d.json' % L, 'w'))

main()
