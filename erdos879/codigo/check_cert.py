#!/usr/bin/env python3
# Independent pure-Python check of an Erdos-879 certificate (written separately from verify879.c).
# Usage: python3 -I check_cert.py cert_N.txt        (practical for N <= about 2*10^7)
# Method: smallest-prime-factor table for all m <= N; every m is factored; the primal set is built explicitly.
import sys
from array import array
def main(path):
    tok = open(path).read().split()
    it = iter(tok)
    assert next(it) == 'N'; N = int(next(it))
    assert next(it) == 'GAIN'; next(it)
    assert next(it) == 'SMALL'; ns = int(next(it))
    small = {}
    for _ in range(ns):
        p = int(next(it)); small[p] = int(next(it))
    assert next(it) == 'BETA'; nb = int(next(it))
    beta = {}
    for _ in range(nb):
        q = int(next(it)); beta[q] = int(next(it))
    assert next(it) == 'PAIRS'; npairs = int(next(it))
    pairs = [(int(next(it)), int(next(it)), int(next(it))) for _ in range(npairs)]
    # smallest prime factor table
    spf = array('i', [0]) * (N + 1)
    primes = []
    for i in range(2, N + 1):
        if spf[i] == 0:
            spf[i] = i; primes.append(i)
            if i * i <= N:
                for j in range(i * i, N + 1, i):
                    if spf[j] == 0: spf[j] = i
    R = int(N ** 0.5)
    while R * R > N: R -= 1
    while (R + 1) * (R + 1) <= N: R += 1
    assert sorted(small) == [p for p in primes if p <= R], "small prime list"
    assert all(v >= 0 for v in small.values()) and all(v >= 0 for v in beta.values())
    assert all(q > R and spf[q] == q for q in beta), "beta keys must be primes > sqrt(N)"
    def price(p):
        return small[p] if p <= R else p + beta.get(p, 0)
    # dual feasibility for every m
    min3 = min2s = None
    for m in range(2, N + 1):
        x = m; tot = 0; om = 0; nsm = 0
        while x > 1:
            p = spf[x]
            while x % p == 0: x //= p
            tot += price(p); om += 1
            if p <= R: nsm += 1
        sl = tot - m
        assert sl >= 0, ("dual violated at", m)
        if om >= 3 and (min3 is None or sl < min3): min3 = sl
        if nsm >= 2 and (min2s is None or sl < min2s): min2s = sl
    D = 1 + sum(price(p) for p in primes)
    # primal set, built explicitly
    usedp = set(); usedq = set(); elems = [1]
    for p, a, q in pairs:
        assert p in small and p not in usedp and q > R and spf[q] == q and q not in usedq and a >= 1
        e = p ** a * q
        assert e <= N
        usedp.add(p); usedq.add(q); elems.append(e)
    for p in primes:
        if p <= R:
            if p not in usedp:
                b = p
                while b * p <= N: b *= p
                elems.append(b)
        elif p not in usedq:
            elems.append(p)
    seen = set()
    for e in elems:
        x = e
        assert 1 <= e <= N
        while x > 1:
            p = spf[x]
            while x % p == 0: x //= p
            assert p not in seen, "not pairwise coprime"
            seen.add(p)
    assert len(set(elems)) == len(elems)
    S = sum(elems)
    assert S == D, (S, D)
    print("N=%d  |A|=%d  primal_sum=%d  dual_bound=%d  min_slack_omega3=%s  min_slack_two_small=%s  => G(N)=%d CERTIFIED (python)" % (N, len(elems), S, D, min3, min2s, S))
main(sys.argv[1])
