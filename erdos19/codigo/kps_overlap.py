#!/usr/bin/env python3
"""Per n: number of multiplier classes of cyclic linear spaces in the certificates, and how many of them have a
line count m inside the ranges that Kirchweger-Peitl-Szeider (SAT 2023, Theorem 14) already verified."""
import gzip, sys
KPS = {13: [(13, 32), (55, 78)], 14: [(14, 28), (70, 91)], 15: [(15, 29), (84, 105)],
       16: [(16, 30), (99, 99), (101, 120)], 17: [(17, 30), (117, 136)], 18: [(18, 31), (134, 153)]}
for n in range(int(sys.argv[1]), int(sys.argv[2]) + 1):
    tot = cov = 0; ms = set()
    with gzip.open(f'certs/c{n}.txt.gz', 'rt') as f:
        for line in f:
            orbs = line.split(';')[1].split()
            m = 0
            for o in orbs:
                el = [int(x) for x in o.rstrip('s').split(',')]
                # orbit length = n / (size of stabiliser of the set under translation)
                S = set(el); st = sum(1 for t in range(n) if {(x + t) % n for x in S} == S)
                m += n // st
            tot += 1; ms.add(m)
            if n <= 12 or any(a <= m <= b for a, b in KPS.get(n, [])): cov += 1
    print(f"n={n} classes={tot} covered_by_n<=12_or_KPS={cov} not_covered={tot-cov} m_range=[{min(ms)},{max(ms)}]")
