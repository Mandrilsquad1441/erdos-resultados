# Erdos #1143: checks in Python, written from the definition.
# 1. u <= 6: literal minimum over all starts s in [0, M) with math.gcd (no sieve, no prefix sums).
# 2. u <= 8: numpy prefix sums over one period (plus a wrap of length L), compared with the table of the site report.
# 3. every row of table.txt: the witness start s printed by dfsB2 is recounted by trial division:
#    #{ n in [s, s+L) : some p <= P divides n } must equal F   (this proves F_L <= F for each cell independently).
# usage: python3 check1143.py B_u1.txt ... B_u25.txt
import sys, math, re
import numpy as np
PR = [2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97]
def windows(P): return [2*P+1, (5*P)//2, 3*P, 4*P, 5*P, 6*P, 8*P, 10*P]
REPORT = {1:[2,2,3,4,5,6,8,10], 2:[4,4,5,8,9,12,16,20], 3:[7,8,10,14,17,22,28,36], 4:[10,11,14,20,25,31,42,52],
          5:[16,19,23,32,41,50,67,84], 6:[19,23,28,38,49,59,80,102], 7:[25,31,37,51,64,78,107,133], 8:[28,35,42,58,72,89,120,149]}
rows = {}
for fn in sys.argv[1:]:
    for line in open(fn):
        m = re.match(r'u=(\d+) L=(\d+) F=(\d+) s=(\d+) residues:(.*)', line)
        if m:
            u, L, F, s = map(int, m.groups()[:4]); res = list(map(int, m.group(5).split()))
            rows.setdefault(u, []).append((L, F, s, res))
ok1 = True
for u in range(1, 7):
    M = math.prod(PR[:u])
    for j, L in enumerate(windows(PR[u-1])):
        best = min(sum(1 for n in range(s, s + L) if math.gcd(n, M) > 1) for s in range(M))
        ok1 &= best == REPORT[u][j] == rows[u][j][1]
print('1. literal gcd minimum, u <= 6, equals report table and dfsB2:', ok1)
ok2 = True
for u in range(1, 9):
    M = math.prod(PR[:u]); Ls = windows(PR[u-1]); n = np.arange(M + Ls[-1], dtype=np.int64)
    cov = np.zeros(len(n), dtype=bool)
    for p in PR[:u]: cov |= (n % p == 0)
    S = np.concatenate(([0], np.cumsum(cov)))
    for j, L in enumerate(Ls):
        best = int((S[L:L + M] - S[:M]).min())
        ok2 &= best == REPORT[u][j] == rows[u][j][1]
print('2. numpy prefix sums, u <= 8, equals report table and dfsB2:', ok2)
ok3 = True; cells = 0
for u in sorted(rows):
    assert [r[0] for r in rows[u]] == windows(PR[u-1])
    for L, F, s, res in rows[u]:
        c = sum(1 for n in range(s, s + L) if any(n % p == 0 for p in PR[:u]))
        ok3 &= c == F and all((-s) % p == r for p, r in zip(PR[:u], res)); cells += 1
print('3. witnesses recounted: %d cells, all equal to F:' % cells, ok3)
