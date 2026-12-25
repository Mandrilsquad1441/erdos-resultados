"""Lane W6-03: exact counts of FA = {A in Q: sum 1} and FB = {B in N u {1}: sum 1} by size,
by dynamic programming over (size, sum mod 61); compared with the per-size totals printed by
program 1 ("A size pattern count" / "B ..." lines). Usage: python3 -I famcount61.py program1_output"""
import sys
from collections import defaultdict
p = 61
Q = sorted({x * x % p for x in range(1, p)}); N1 = sorted(set(range(1, p)) - set(Q)) + [1]
def dp(L):
    T = [[0] * p for _ in range(len(L) + 1)]; T[0][0] = 1
    for x in L:
        for k in range(len(L) - 1, -1, -1):
            row, nxt = T[k], T[k + 1]
            for s in range(p):
                if row[s]: nxt[(s + x) % p] += row[s]
    return {k: T[k][1] for k in range(1, len(L) + 1) if T[k][1]}
cA, cB = dp(Q), dp(N1)
got = {'A': defaultdict(int), 'B': defaultdict(int)}
for line in open(sys.argv[1]):
    f = line.split()
    if len(f) == 4 and f[0] in 'AB': got[f[0]][int(f[1])] += int(f[3])
ok = dict(cA) == dict(got['A']) and dict(cB) == dict(got['B'])
print("FA total", sum(cA.values()), "FB total", sum(cB.values()), "per-size match with program 1:", ok)
