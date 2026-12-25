#!/usr/bin/env python3
"""d311b.py -- Erdos #311, second program (written separately from d311a.c).

Exact delta(N) = min nonzero |1 - sum_{n in A} 1/n|, A subset of {1..N}.

usage: python3 -I d311b.py BASIS N UPPER [N UPPER ...]
   BASIS  e.g. 2,3,5,7,11       (smooth primes; every non-smooth n<=N must be s * q^j, q one prime)
   UPPER  a rational num/den that is known to be >= delta(N) (for instance the error of any explicit set).
The program returns the exact minimum over all subsets with error <= UPPER, so the output is delta(N)
whenever UPPER >= delta(N) and delta(N)*L < 1/2 (L = lcm of the smooth numbers <= N); both are checked/printed.

Method: for a subset A of {2..N}:  L*(sum - 1) = (b + sum_q t_q - L) + sum_q c_q/M_q, with
b = sum over smooth n in A of L/n, and for each non-smooth prime q, sum over the multiples of q in A of
L*M_q/n = c_q + M_q*t_q (0 <= c_q < M_q, M_q = largest power of q below N+1).
All residue vectors (c_q) whose fractional sum is within UPPER*L of an integer are listed (meet in the middle,
numpy, 64-bit fixed point with explicit slack), then treated with exact Fractions, smallest first; a vector is
accepted when b = L - J - sum t_q is a subset sum of the smooth weights for some admissible t_q (Python big-int bitset).
"""
import sys, itertools, time
from fractions import Fraction
from math import gcd
import numpy as np

def smooth(n, basis):
    for p in basis:
        while n % p == 0:
            n //= p
    return n

def solve(N, basis, upper, cap1=22, capinner=20, elim=True, forced=(), target=44):
    t0 = time.time()
    S0 = [n for n in range(2, N + 1) if smooth(n, basis) == 1]
    L = 1
    for n in S0:
        L = L * n // gcd(L, n)
    # reachable sums of smooth weights, as bits of a Python integer
    reach = 1
    for n in S0:
        reach |= reach << (L // n)
    nbits = reach.bit_length()
    rb = reach.to_bytes((nbits + 7) // 8, 'little')
    del reach
    def reachable(x):
        return 0 <= x < nbits and (rb[x >> 3] >> (x & 7)) & 1
    # non-smooth numbers by prime
    cls = {}
    pairs = []
    for n in range(2, N + 1):
        r = smooth(n, basis)
        if r == 1:
            continue
        q = next(d for d in range(2, r + 1) if r % d == 0)
        rr = r
        while rr % q == 0:
            rr //= q
        if rr != 1:
            # n has two non-smooth primes; only n = q * rr (two primes) is supported.
            # Such n is either left out or forced into the set (argument "forced").
            assert n == q * rr and all(rr % d for d in range(2, rr)), (N, n)
            if n in forced:
                pairs.append((q, rr))
            continue
        cls.setdefault(q, []).append(n)
    assert len(pairs) == len(forced)
    qs = sorted(cls)
    M = {}
    table = {}        # q -> dict residue -> set of t
    for q in qs:
        m = q
        while m * q <= N:
            m *= q
        M[q] = m
        # forced numbers p*q': 1/(p q') = u/p + v/q' - 1 with u = q'^(-1) mod p, v = p^(-1) mod q'
        sh = 0
        for (p1, p2) in pairs:
            if q == p1:
                sh += pow(p2, -1, p1) * L * (m // q)
            if q == p2:
                sh += pow(p1, -1, p2) * L * (m // q)
        d = {sh % m: {sh // m}}
        for n in cls[q]:
            g = L * m
            assert g % n == 0
            g //= n
            nd = {}
            for c, ts in d.items():
                for t in ts:
                    for v in (c + m * t, c + m * t + g):
                        nd.setdefault(v % m, set()).add(v // m)
            d = nd
        table[q] = d
    res = {q: sorted(table[q]) for q in qs}
    assert upper * L < Fraction(1, 2), "upper bound too weak for the reduction"
    # Elimination (Lemma 2): E = primes whose residue set is all of Z/M_q; P0 = product of their M_q.
    # If sum_q c_q/M_q is within W of an integer, then P0 * sum_{q not in E} c_q/M_q is within P0*W of an integer,
    # and the residues c_q (q in E) are then determined by the Chinese remainder theorem.
    E, P0 = [], 1
    if elim:
        from math import log2
        trem = sum(log2(len(res[q])) for q in qs)
        for q in sorted(qs, key=lambda q: (Fraction(M[q], len(res[q])), q)):   # least inflation M/|R| first
            if trem <= target and len(res[q]) < M[q]:
                continue
            if len(res[q]) > 1 and upper * L * P0 * M[q] < Fraction(1, 64):
                E.append(q); P0 *= M[q]; trem -= log2(len(res[q]))
    rest = [q for q in qs if q not in E]
    phi = {q: np.array([(((P0 * c) % M[q]) << 64) // M[q] for c in res[q]], dtype=np.uint64) for q in rest}
    # window, in units of 2^-64
    Wf = int(upper * L * P0 * 2**64) + 2
    slack = len(rest) + 1
    width = np.uint64(2 * Wf + slack)
    # split: ascending primes, greedy
    g1, g2, prod = [], [], 1
    for q in rest:
        if prod * len(res[q]) <= 2**cap1:
            g1.append(q); prod *= len(res[q])
        else:
            g2.append(q)
    gin, gout, prod2 = [], [], 1
    for q in g2:
        if prod2 * len(res[q]) <= 2**capinner:
            gin.append(q); prod2 *= len(res[q])
        else:
            gout.append(q)
    def allsums(group):
        a = np.zeros(1, dtype=np.uint64)
        for q in group:            # index of q varies slowest for the first prime in the list
            a = (a[:, None] + phi[q][None, :]).ravel()
        return a
    def decode(group, idx):
        out = {}
        for q in reversed(group):
            idx, r = divmod(idx, len(res[q]))
            out[q] = res[q][r]
        return out
    K0 = allsums(g1)
    order = np.argsort(K0, kind='stable')
    K = K0[order]
    del K0
    n1 = len(K)
    inner = allsums(gin)
    cands = []
    nout = 1
    for q in gout:
        nout *= len(res[q])
    with np.errstate(over='ignore'):
        for combo in itertools.product(*[range(len(res[q])) for q in gout]):
            s_out = 0
            for q, i in zip(gout, combo):
                s_out = (s_out + int(phi[q][i])) % 2**64
            lo = (np.uint64((-s_out - Wf - slack) % 2**64) - inner)      # wraps mod 2^64
            pos = np.searchsorted(K, lo)
            pos[pos == n1] = 0
            hit = np.nonzero((K[pos] - lo) <= width)[0]
            for h in hit:
                lo_h = int(lo[h]); j = int(pos[h]); cnt = 0
                while cnt < n1 and (int(K[j]) - lo_h) % 2**64 <= int(width):
                    vec = decode(g1, int(order[j]))
                    vec.update(decode(gin, int(h)))
                    vec.update({q: res[q][i] for q, i in zip(gout, combo)})
                    cands.append(vec)
                    j = (j + 1) % n1; cnt += 1
    # complete the eliminated primes by CRT (exact integers)
    if E:
        full = []
        for vec in cands:
            y = P0 * sum(Fraction(vec[q], M[q]) for q in rest)
            r = round(y)
            ok = True
            for q in E:
                c = (-r * pow(P0 // M[q], -1, M[q])) % M[q] if M[q] > 1 else 0
                if c not in table[q]:
                    ok = False; break
                vec[q] = c
            if ok:
                full.append(vec)
        cands = full
    # exact treatment
    exact = []
    for vec in cands:
        z = sum(Fraction(vec[q], M[q]) for q in qs)
        J = round(z)
        eta = z - J
        if eta != 0:
            exact.append((abs(eta), eta > 0, J, vec))
    exact.sort(key=lambda e: e[0])
    for aeta, over, J, vec in exact:
        sums = {0}
        for q in qs:
            ts = table[q][vec[q]]
            sums = {s + t for s in sums for t in ts}
        if any(reachable(L * (1 + len(forced)) - J - s) for s in sums):
            delta = aeta / L
            ok = delta * L < Fraction(1, 2) and delta <= upper
            return delta, over, dict(L=L, E=E, ncand=len(exact), n1=n1, n2=nout * len(inner), valid=ok, secs=round(time.time() - t0, 1))
    return None, None, dict(L=L, ncand=len(exact), n1=n1, n2=nout * len(inner), valid=False, secs=round(time.time() - t0, 1))

if __name__ == '__main__':
    basis = [int(x) for x in sys.argv[1].split(',')]
    args = sys.argv[2:]
    use_elim = True
    if args and args[0] == 'noelim':
        use_elim = False; args = args[1:]
    if args and args[0] == 'chain':      # chain NLO NHI UPPER : upper bound for N is delta(N-1) found by this program
        lo, hi, up = int(args[1]), int(args[2]), Fraction(args[3])
        for N in range(lo, hi + 1):
            # numbers with two non-smooth primes: every subset F of them is forced in turn (the others are left out)
            dbl = [n for n in range(2, N + 1) if len([p for p in range(2, n + 1) if n % p == 0 and all(p % d for d in range(2, p)) and p not in basis]) >= 2]
            best = None
            for k in range(len(dbl) + 1):
                for F in itertools.combinations(dbl, k):
                    delta, over, info = solve(N, basis, up, elim=use_elim, forced=F)
                    if delta is not None and delta > up:
                        delta = None          # found only above the bound (the filter has slack): not a new minimum
                    if delta is not None:
                        assert info['valid']
                        if best is None or delta < best[0]:
                            best = (delta, over, info, F)
            assert best is not None, N
            delta, over, info, F = best
            print(f"N={N} delta={delta.numerator}/{delta.denominator} side={'over' if over else 'under'} forced={list(F)} {info}", flush=True)
            up = delta
        sys.exit(0)
    for i in range(0, len(args), 2):
        N = int(args[i]); upper = Fraction(args[i + 1])
        delta, over, info = solve(N, basis, upper, elim=use_elim)
        if delta is None:
            print(f"N={N} NONE {info}", flush=True)
        else:
            print(f"N={N} delta={delta.numerator}/{delta.denominator} side={'over' if over else 'under'} {info}", flush=True)
