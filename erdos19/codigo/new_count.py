#!/usr/bin/env python3
"""For 14 <= n <= 18: classes that are neither in a KPS-verified (n, m) range nor made only of subgroup cosets and 2-lines."""
import gzip
KPS = {13: [(13, 32), (55, 78)], 14: [(14, 28), (70, 91)], 15: [(15, 29), (84, 105)],
       16: [(16, 30), (99, 99), (101, 120)], 17: [(17, 30), (117, 136)], 18: [(18, 31), (134, 153)]}
for n in range(13, 19):
    tot = kps = sub = either = 0
    for line in gzip.open(f'certs/c{n}.txt.gz', 'rt'):
        orbs = line.split(';')[1].split()
        m = 0; onlysub = True
        for o in orbs:
            el = [int(x) for x in o.rstrip('s').split(',')]
            S = set(el); st = sum(1 for t in range(n) if {(x + t) % n for x in S} == S)
            m += n // st
            if len(el) >= 3 and st == 1: onlysub = False
        k = any(a <= m <= b for a, b in KPS[n])
        tot += 1; kps += k; sub += onlysub; either += (k or onlysub)
    print(f"n={n} classes={tot} KPS={kps} only_subgroups_2lines={sub} union={either} remaining={tot-either}")
