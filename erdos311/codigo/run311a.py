#!/usr/bin/env python3
"""run311a.py -- driver for d311a (program A) when numbers with two non-smooth primes exist (N >= 143 for basis 2,3,5,7).
usage: run311a.py BINARY NLO NHI BASIS UPPER(num/den, >= delta(NLO-1) or any valid upper bound for delta(NLO)) OUTFILE
For every N and every subset F of the numbers p*q <= N (p<q primes outside the basis) it runs
   BINARY N N BASIS 22 <upper> auto40 F
(the numbers of F are forced into the set, the other p*q are left out), reads the witness printed by each branch,
evaluates its error with exact Fractions and keeps the smallest.  The upper bound for N+1 is the exact delta(N) found."""
import sys, subprocess, itertools, re
from fractions import Fraction
binary, lo, hi, basis, upper, outfn = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4], Fraction(sys.argv[5]), sys.argv[6]
bas = [int(x) for x in basis.split(',')]
def isprime(p): return p > 1 and all(p % d for d in range(2, int(p**0.5) + 1))
out = open(outfn, 'a')
for N in range(lo, hi + 1):
    dbl = [n for n in range(2, N + 1) if len([p for p in range(2, n + 1) if n % p == 0 and isprime(p) and p not in bas]) >= 2]
    best = None
    for k in range(len(dbl) + 1):
        for F in itertools.combinations(dbl, k):
            up = float(upper) * (1 + 1e-9)
            r = subprocess.run([binary, str(N), str(N), basis, '22', repr(up), 'auto40', ','.join(map(str, F)) if F else '-'],
                               capture_output=True, text=True)
            assert r.returncode == 0, (N, F, r.stderr)
            line = r.stdout.strip().split('\n')[-1]
            if ' NONE ' in line:
                print(f"# N={N} forced={list(F)} none below the upper bound", file=out, flush=True); continue
            m = re.match(r'N=(\d+) side=(\w+) .* A=([\d,]+)$', line)
            A = [int(x) for x in m.group(3).split(',')]
            assert len(set(A)) == len(A) and min(A) >= 2 and max(A) <= N and all(f in A for f in F) and all(d in F or d not in A for d in dbl)
            e = abs(sum(Fraction(1, a) for a in A) - 1)
            assert e != 0
            if e > upper:      # the window has a 1 % margin, so a branch can return a set slightly above the bound
                print(f"# N={N} forced={list(F)} none below the upper bound (best listed {e.numerator}/{e.denominator})", file=out, flush=True); continue
            print(f"# N={N} forced={list(F)} error={e.numerator}/{e.denominator}", file=out, flush=True)
            if best is None or e < best[0]:
                best = (e, line)
    assert best is not None, N
    print(best[1], file=out, flush=True)
    upper = best[0]
