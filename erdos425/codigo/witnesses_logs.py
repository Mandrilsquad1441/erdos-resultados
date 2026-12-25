"""Build and check one r-good witness set of size F_r(n) inside {1..n} for every n in a table.
Input: table file with lines "n F" for consecutive n, and the directory of saved Program A outputs
(files n{n}_FT{F}_forced.txt with a line "FOUND ... set: a1 a2 ...").
Composite jumps take the set printed by Program A; prime jumps add the prime; plateaus keep the previous set.
Every set is checked from the definition: |W| = F, W inside {1..n}, all products of r distinct elements distinct.
Usage: python3 -I witnesses_logs.py r table.txt logsdir out.txt [W0file]
W0file (optional): a line "n F a1 a2 ..." with a checked starting set for the first n-1 of the table."""
import sys
from itertools import combinations
from math import prod
r = int(sys.argv[1]); tab = {}
for line in open(sys.argv[2]):
    if line.strip():
        n, F = map(int, line.split()[:2]); tab[n] = F
logs = sys.argv[3]; out = open(sys.argv[4], 'w')
def isprime(p): return p > 1 and all(p % q for q in range(2, int(p ** 0.5) + 1))
def good(A):
    P = [prod(c) for c in combinations(A, r)]
    return len(P) == len(set(P))
W = []; n0 = min(tab)
if len(sys.argv) > 5:
    p = open(sys.argv[5]).read().split(); assert int(p[0]) == n0 - 1
    tab[n0 - 1] = int(p[1]); W = sorted(map(int, p[2:]))
for n in sorted(tab):
    if n == n0 - 1: continue
    F = tab[n]; prevF = tab.get(n - 1, 0)
    if F == prevF + 1:
        if isprime(n):
            W = W + [n]
        elif n <= 11:   # small n (not run by Program A): brute force over sets containing n
            W = next(sorted(c) + [n] for c in combinations(range(1, n), F - 1) if good(sorted(c) + [n]))
        else:
            txt = open('%s/n%d_FT%d_forced.txt' % (logs, n, F)).read()
            line = [l for l in txt.splitlines() if l.startswith('FOUND')][0]
            W = sorted(int(x) for x in line.split('set:')[1].split())
    elif F != prevF:
        raise SystemExit('table not monotone with steps 0/1 at %d' % n)
    assert len(W) == F and len(set(W)) == F and max(W) <= n and min(W) >= 1, n
    assert good(W), ('not r-good', n)
    out.write('%d %d %s\n' % (n, F, ' '.join(map(str, W)))); out.flush()
print('witness sets for n=%d..%d checked from the definition (r=%d)' % (n0, max(tab), r))
