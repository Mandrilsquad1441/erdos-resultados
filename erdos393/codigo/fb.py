#!/usr/bin/env python3
# Program B (independent check) for Erdos #393 / OEIS A388302.
# Given n and a claimed value v, it proves f(n) >= v by an exhaustive search over all spans < v,
# and proves f(n) <= v by finding its own factorization of n! with span exactly v (checked by an
# exact big-integer product). Written separately from program A (fa.c): different language, divisor
# detection by exact big-integer divisibility n! % d == 0 (for d < 2^62 a numpy sieve over prime
# powers, cross-checked), numpy prefix sums, and a memoized include/exclude search on the
# big-integer quotient U = prod(window)/n! instead of exponent vectors.
#
# Lemma used (elementary): if n! = a_1...a_t (distinct, t >= 2, span m = a_t - a_1 <= n-3), then,
# since n! is not a perfect power (Bertrand: a prime in (n/2, n] divides n! exactly once),
# b_t := floor((n!)^(1/t)) satisfies a_1 <= b_t < a_t, so every factor lies in [b_t-m+1, b_t+m].
# usage: python3 -I fb.py claims_file out_file   (claims_file lines: "n v")
import sys, math, time
import numpy as np
import os
DEBUG = os.environ.get('FBDEBUG') == '1'

def iroot_bisect(N, k):
    # floor(N^(1/k)): bisection on a bracket around a float estimate (exactness asserted by caller)
    lnN = (N.bit_length() - 60) * math.log(2) + math.log(N >> max(0, N.bit_length() - 60))
    e = lnN / k
    if e < 700:
        g = int(math.exp(e))
        lo, hi = max(0, int(g * (1 - 1e-9)) - 2), int(g * (1 + 1e-9)) + 2
    else:
        sh = int(e / math.log(2)) - 60
        g = int(math.exp(e - sh * math.log(2))) << sh
        lo, hi = max(0, g - (g >> 40) - 2), g + (g >> 40) + 2
    if lo ** k > N: lo = 0
    if hi ** k <= N: hi = 1 << (N.bit_length() // k + 1)
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if mid ** k <= N: lo = mid
        else: hi = mid - 1
    return lo

def primes_upto(n):
    s = bytearray([1]) * (n + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(n + 1) if s[i]]

def legendre(n, p):
    e, q = 0, p
    while q <= n: e += n // q; q *= p
    return e

def check(n, v):
    T0 = time.time()
    def st(msg): print(f'  [n={n}] {msg} t={time.time()-T0:.1f}s', file=sys.stderr, flush=True)
    F = math.factorial(n)
    PR = primes_upto(n); P = len(PR)
    E = np.array([legendre(n, p) for p in PR], dtype=np.int64)
    M = v - 1            # spans to exclude: 1..v-1 ; plus we search span v for the certificate
    Mw = v               # window spans considered: <= v
    bts = []
    for t in range(2, n):
        b = iroot_bisect(F, t)
        assert b ** t < F < (b + 1) ** t
        bts.append((b, t))
    st('roots done')
    # t with huge b_t: count divisors in [b-Mw+1, b+Mw]; need >= t of them
    LIM = 1 << 62
    small = sorted(b for b, t in bts if b < LIM)
    for b, t in bts:
        if b >= LIM:
            cnt = 0
            for d in range(b - Mw + 1, b + Mw + 1):
                if F % d == 0: cnt += 1
            if cnt >= t: return ("BIG_T_UNRESOLVED", t)
    st('big t done')
    # region: union of [b-Mw+1, b+Mw] over small b
    ivs = []
    for b in small:
        lo, hi = max(2, b - Mw + 1), b + Mw
        if ivs and lo <= ivs[-1][1] + 1: ivs[-1][1] = max(ivs[-1][1], hi)
        else: ivs.append([lo, hi])
    vals = []; exps = []
    for lo, hi in ivs:
        x = np.arange(lo, hi + 1, dtype=np.int64)
        rem = x.copy()
        ex = np.zeros((len(x), P), dtype=np.int16)
        for k, p in enumerate(PR):
            m = (rem % p == 0)
            while m.any():
                ex[m, k] += 1
                rem[m] //= p
                m = m & (rem % p == 0)
        ok = (rem == 1) & np.all(ex <= E[None, :], axis=1)
        vals.append(x[ok]); exps.append(ex[ok])
    D = np.concatenate(vals); X = np.concatenate(exps).astype(np.int32)
    st(f'region factored ND={len(D)} intervals={len(ivs)} size={sum(h-l+1 for l,h in ivs)}')
    ND = len(D)
    # cross-check of the sieve by exact big-integer divisibility on a sample of the region
    rng = np.random.default_rng(n)
    for lo, hi in ivs[:3] + ivs[-3:]:
        for d in rng.integers(lo, hi + 1, size=200):
            d = int(d); isdiv = (F % d == 0); j = np.searchsorted(D, d)
            assert isdiv == (j < ND and int(D[j]) == d), (n, d)
    cum = np.zeros((ND + 1, P), dtype=np.int32); np.cumsum(X, axis=0, out=cum[1:])
    # for each start i: minimal exclusive end J such that window [i, J) covers n!
    J = np.full(ND, ND + 1, dtype=np.int64)
    Jmax = np.zeros(ND, dtype=np.int64)
    for k in range(P):
        tgt = cum[:ND, k] + E[k]
        jk = np.searchsorted(cum[:, k], tgt, side='left')
        Jmax = np.maximum(Jmax, jk)
    J = Jmax  # values > ND mean impossible
    sb = np.array(small, dtype=np.int64)
    pos = np.searchsorted(sb, D, side='left')           # smallest b >= x
    bmin = np.where(pos < len(sb), sb[np.minimum(pos, len(sb) - 1)], -1)
    validx = (pos < len(sb)) & (bmin < D + Mw)
    st('cover done')
    found = None; nwin = 0; ninf = 0
    primes_desc = PR[::-1]
    wins = []
    for i in np.nonzero(validx & (J <= ND))[0]:
        x = int(D[i]); bm = int(bmin[i])
        jlo = max(int(J[i]) - 1, int(np.searchsorted(D, bm + 1, side='left')))
        jhi = int(np.searchsorted(D, x + Mw, side='right')) - 1
        for j in range(jlo, jhi + 1):
            if j <= i: continue
            y = int(D[j]); span = y - x
            if span > Mw or y <= bm: continue
            wins.append((span, int(i), j))
    st(f'windows collected {len(wins)}')
    def solve_window(i, j):
        Uexp = cum[j + 1] - cum[i] - E
        U = 1
        for k in np.nonzero(Uexp)[0]: U *= PR[k] ** int(Uexp[k])
        cands = [int(c) for c in D[i + 1:j] if U % int(c) == 0]
        if DEBUG: st(f'win i={i} j={j} span={int(D[j])-int(D[i])} |cands|={len(cands)} U~2^{U.bit_length()}')
        return omit_search(U, cands, primes_desc)
    below = [w for w in wins if w[0] < v]
    at_v = [w for w in wins if w[0] == v]
    for span, i, j in below:
        nwin += 1
        sol = solve_window(i, j)
        if sol is not None:
            return ("FEASIBLE_BELOW_CLAIM", span, int(D[i]), int(D[j]))
        ninf += 1
    at_v.sort(key=lambda w: (w[2] - w[1], w[1]))
    for span, i, j in at_v:
        sol = solve_window(i, j)
        if sol is None: continue
        om = set(sol)
        chosen = [int(c) for c in D[i:j + 1] if int(c) not in om]
        prod = 1
        for c in chosen: prod *= c
        assert prod == F and chosen[-1] - chosen[0] == v and len(set(chosen)) == len(chosen)
        found = (int(D[i]), int(D[j]), len(chosen))
        break
    if v == n - 2 and found is None:
        found = ("trivial 2..n",)
    if found is None: return ("NO_CERT_AT_V",)
    return ("OK", nwin, ninf, ND, found)

def omit_search(U, cands, primes_desc):
    # find a subset S of cands (distinct) with prod(S) == U.
    # Exponent vectors over the primes dividing U, candidates in decreasing value order,
    # include/exclude recursion with per-prime suffix sums and memo of failed (k, need) states.
    if U == 1: return []
    ps = [p for p in primes_desc if U % p == 0]
    def vec(u):
        out = []
        for p in ps:
            e = 0
            while u % p == 0: u //= p; e += 1
            out.append(e)
        return tuple(out)
    need0 = vec(U)
    def lpf(c):
        for p in ps:
            if c % p == 0: return p
        return 1
    cands = sorted(cands, key=lambda c: (lpf(c), c), reverse=True)
    vs = [vec(c) for c in cands]
    K = len(cands); L = len(ps)
    suf = [[0] * L for _ in range(K + 1)]
    for k in range(K - 1, -1, -1):
        suf[k] = [suf[k + 1][a] + vs[k][a] for a in range(L)]
    failed = set()
    sys.setrecursionlimit(100000)
    def rec(k, need):
        if not any(need): return []
        if k >= K: return None
        sk = suf[k]
        for a in range(L):
            if need[a] > sk[a]: return None
        key = (k, need)
        if key in failed: return None
        v = vs[k]
        if all(v[a] <= need[a] for a in range(L)):
            r = rec(k + 1, tuple(need[a] - v[a] for a in range(L)))
            if r is not None: return [cands[k]] + r
        r = rec(k + 1, need)
        if r is not None: return r
        failed.add(key); return None
    sol = rec(0, need0)
    if sol is not None:
        prod = 1
        for c in sol: prod *= c
        assert prod == U and len(set(sol)) == len(sol)
    return sol

def main():
    claims, out = sys.argv[1], sys.argv[2]
    with open(out, 'a') as fo:
        for line in open(claims):
            if not line.strip() or line.startswith('#'): continue
            n, v = map(int, line.split()[:2])
            t0 = time.time()
            r = check(n, v)
            fo.write(f"n={n} v={v} {r} time={time.time()-t0:.1f}s\n"); fo.flush()

main()
