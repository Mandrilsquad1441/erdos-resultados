#!/usr/bin/env python3
"""combine663.py scan.txt dfs.txt [brute.txt ...] -> prints the agreed table "k Q m n q" and a report.
A row is accepted only if the scan (program A) and the DFS (program B) give the same n.
Brute-force files (program C, lines "k Q n" or "k Q none<=N") are compared where they have a value."""
import sys
from math import log

def load(fn, ncol):
    d = {}
    for line in open(fn):
        f = line.split()
        if len(f) < 4 or not f[0].isdigit():
            continue
        if 'ABORT' in line or 'FAIL' in line:
            continue
        k, Q = int(f[0]), int(f[1])
        d[(k, Q)] = (int(f[2]), int(f[3]))
    return d

scan = load(sys.argv[1], 4)
dfs = load(sys.argv[2], 4)
brute = {}
for fn in sys.argv[3:]:
    for line in open(fn):
        f = line.split()
        if len(f) == 3 and f[2].isdigit():
            brute[(int(f[0]), int(f[1]))] = int(f[2])
agree = []
bad = []
for key in sorted(set(scan) | set(dfs)):
    a = scan.get(key); b = dfs.get(key)
    if a and b:
        if a[1] == b[1] and a[0] == b[0]:
            agree.append((key, a))
        else:
            bad.append((key, a, b))
nb = 0; nbad = 0
for key, (m, n) in agree:
    if key in brute:
        nb += 1
        if brute[key] != n:
            nbad += 1
            print("BRUTE MISMATCH", key, n, brute[key])
for key, (m, n) in agree:
    k, Q = key
    print(k, Q, m, n)
print("# agreed rows:", len(agree), " A/B disagreements:", len(bad), " brute-checked:", nb, " brute mismatches:", nbad, file=sys.stderr)
for x in bad:
    print("# DISAGREE", x, file=sys.stderr)
