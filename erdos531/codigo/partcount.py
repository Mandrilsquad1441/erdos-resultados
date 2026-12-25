#!/usr/bin/env python3
"""partcount.py -- number of k-sets of distinct positive integers with sum <= N (0/1 knapsack DP).
Usage: python3 -I partcount.py k N"""
import sys
k, N = int(sys.argv[1]), int(sys.argv[2])
f = [[0] * (N + 1) for _ in range(k + 1)]
f[0][0] = 1
for v in range(1, N + 1):
    for j in range(min(k, v), 0, -1):
        fj, fj1 = f[j], f[j - 1]
        for s in range(N, v - 1, -1):
            if fj1[s - v]:
                fj[s] += fj1[s - v]
print('k=%d N=%d eligible_sets=%d' % (k, N, sum(f[k])))
