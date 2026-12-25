#!/usr/bin/env python3
"""check311.py -- exact check of the witness sets printed by d311a and comparison with d311b / brute force / public tables.
usage: check311.py A_OUTPUT [more A outputs] --b B_OUTPUT [...] [--brute FILE] [--public JSON]
For every line 'N=... A=n1,n2,...' of the A outputs: the set must lie in [2,N], have distinct elements, and its
error |1 - sum 1/n| is computed with exact Fractions.  Then: errors are non-increasing in N, they equal the value printed by
the second program (and by the brute force / the public table where available)."""
import sys, re, json
from fractions import Fraction
from math import log
def parse_a(fn):
    out = {}
    for line in open(fn):
        m = re.match(r'N=(\d+) side=(\w+) .* A=([\d,]+)\s*$', line)
        if not m: continue
        N = int(m.group(1)); A = [int(x) for x in m.group(3).split(',')]
        assert len(set(A)) == len(A) and min(A) >= 2 and max(A) <= N, (fn, N)
        e = sum(Fraction(1, a) for a in A) - 1
        assert e != 0
        assert (e > 0) == (m.group(2) == 'over'), (fn, N)
        out[N] = (abs(e), m.group(2), A)
    return out
def parse_b(fn):
    out = {}
    for line in open(fn):
        m = re.match(r'N=(\d+) delta=(\d+)/(\d+)', line)
        if m: out[int(m.group(1))] = Fraction(int(m.group(2)), int(m.group(3)))
    return out
args = sys.argv[1:]
mode = 'a'; A = {}; B = {}; BR = {}; PUB = {}
nA = 0
for x in args:
    if x in ('--b', '--brute', '--public'): mode = x; continue
    if mode == 'a':
        d = parse_a(x); nA += 1
        for N, v in d.items():
            if N in A: assert A[N][0] == v[0], ('two A runs disagree', N)
            A[N] = v
    elif mode == '--b':
        d = parse_b(x)
        for N, v in d.items():
            if N in B: assert B[N] == v, ('two B runs disagree', N)
            B[N] = v
    elif mode == '--brute': BR.update(parse_b(x))
    else:
        for r in json.load(open(x))['rows']: PUB[r['N']] = Fraction(int(r['num']), int(r['den']))
Ns = sorted(A)
cmpB = cmpBR = cmpP = 0
for i, N in enumerate(Ns):
    d = A[N][0]
    if i and Ns[i-1] == N - 1: assert d <= A[N-1][0], ('not monotone', N)
    if N in B: assert B[N] == d, ('A and B differ', N, d, B[N]); cmpB += 1
    if N in BR: assert BR[N] == d, ('A and brute force differ', N, d, BR[N]); cmpBR += 1
    if N in PUB: assert PUB[N] == d, ('A and public table differ', N); cmpP += 1
print(f"# {len(Ns)} values of N from {Ns[0]} to {Ns[-1]} ({nA} A files); equal to B on {cmpB}, to brute force on {cmpBR}, to the public table on {cmpP}; B-only N: {sorted(set(B)-set(A))}")
print("N | delta(N) | side | -log(delta)/N | |A| | witness")
for N in Ns:
    d, side, S = A[N]
    print(f"{N} | {d.numerator}/{d.denominator} | {side} | {-(log(d.numerator)-log(d.denominator))/N:.6f} | {len(S)} | {','.join(map(str,S))}")
