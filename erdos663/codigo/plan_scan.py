#!/usr/bin/env python3
"""plan_scan.py dfs.txt LIMIT -> for each DFS row, estimate the number of candidates the scan
(program A) will test, using the same wheel rule as scan663.c, and print "k Q cap est" for the
rows with est <= LIMIT.  (Only used to schedule CPU; the scan itself is exhaustive.)"""
import sys, math

CAPS = {3: 43046721, 4: 67108864, 5: 48828125, 6: 60466176, 7: 40353607, 8: 16777216, 9: 43046721, 10: 10000000}

def isp(x):
    return x > 1 and all(x % d for d in range(2, int(x ** .5) + 1))

lim = float(sys.argv[2])
for line in open(sys.argv[1]):
    f = line.split()
    if len(f) < 4 or not f[0].isdigit() or not f[3].isdigit():
        continue
    k, Q, n = int(f[0]), int(f[1]), int(f[3])
    S = [p for p in range(k + 1, Q) if isp(p)]
    # choose the wheel size j (cap = k^j) minimising est(j) + 10*k^j (building cost)
    best = None
    nL, cnt, W = 0, 1, 1
    while True:
        est = (n // W + 1) * cnt
        cost = est + 10 * cnt
        if best is None or cost < best[0]:
            best = (cost, cnt, est)
        if not (nL < len(S) and cnt * k <= CAPS[k] and W * S[len(S) - 1 - nL] < 2 ** 64):
            break
        W *= S[len(S) - 1 - nL]; cnt *= k; nL += 1
    _, cap, est = best
    if est <= lim:
        print(k, Q, cap, est)
    else:
        print("# skip", k, Q, "est %.3g" % est, file=sys.stderr)
