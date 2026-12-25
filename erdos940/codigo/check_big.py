# Third, independent spot check (Python + numpy) for Erdos #940.
# For given r and integers n, decide whether n is a sum of at most r r-full numbers (0 allowed),
# and print an explicit representation when one exists.
# Generator: depth-first search over primes p^e (e >= r), each value re-verified by trial division.
# Test: S_r = S2 + ... ; r = 5: n in S5 iff n - a in S2 + S2 for some a in A0 = {0} u {r-full};
#       r = 6: n in S6 iff n - s in S2 + S2 for some s in S2 with s <= n/3.
# Usage: python3 -I check_big.py r n1 n2 ...
import sys
try:
    import numpy
except ImportError:  # python3 -I hides the user site, where numpy may live
    import site; sys.path.append(site.getusersitepackages())
import numpy as np
r = int(sys.argv[1]); ns = [int(x) for x in sys.argv[2:]]
X = max(ns)
def primes_upto(m):
    s = bytearray([1]) * (m + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(m ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(m + 1) if s[i]]
P = primes_upto(int(X ** (1.0 / r)) + 2)
out = []
def dfs(i, v):
    out.append(v)
    for j in range(i, len(P)):
        p = P[j]; q = p ** r
        if v * q > X: break
        w = v * q
        while w <= X:
            dfs(j + 1, w); w *= p
dfs(0, 1)
def is_rfull(m):
    if m == 0: return True
    k = m; p = 2
    while p * p <= k:
        if k % p == 0:
            e = 0
            while k % p == 0: k //= p; e += 1
            if e < r: return False
        p += 1
    return k == 1
F = sorted(set(out)); assert all(is_rfull(v) for v in F)
A0 = np.array([0] + F, dtype=np.int64)
S2 = np.unique((A0[:, None] + A0[None, :]).ravel()); S2 = S2[S2 <= X]
print("r=%d X=%d  #r-full (incl 1)=%d  #S2=%d" % (r, X, len(F), len(S2)), flush=True)
def in_S2S2(t):
    c = S2[S2 <= t]; d = t - c
    idx = np.searchsorted(S2, d); idx[idx >= len(S2)] = 0
    hit = np.nonzero(S2[idx] == d)[0]
    return None if len(hit) == 0 else (int(c[hit[0]]), int(d[hit[0]]))
def split2(s):  # s in S2 -> (a, b) in A0
    for a in A0:
        a = int(a)
        if a > s: break
        if (s - a) in Fset: return (a, s - a)
    raise AssertionError
Fset = set([0] + F)
def rep(n):
    outer = A0 if r == 5 else S2[S2 <= n // 3]
    for s in outer:
        s = int(s)
        if s > n: break
        h = in_S2S2(n - s)
        if h is not None:
            parts = ([s] if r == 5 else list(split2(s))) + list(split2(h[0])) + list(split2(h[1]))
            return parts
    return None
for n in ns:
    p = rep(n)
    if p is None: print(n, "NOT a sum of at most", r, "%d-full numbers" % r, flush=True)
    else:
        nz = sorted([x for x in p if x], reverse=True)
        assert sum(nz) == n and len(nz) <= r and all(is_rfull(x) for x in nz)
        print(n, "=", " + ".join(map(str, nz)), flush=True)
