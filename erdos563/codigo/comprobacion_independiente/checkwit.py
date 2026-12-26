# Brute-force check of every WITNESS printed by c563 (file names out_n_m_t.txt / tgt_n_m_t*.txt).
import sys, re, itertools, glob
def smin(rows, m):
    n = len(rows); adj = [sum(1 << j for j in range(n) if rows[i][j] == '1') for i in range(n)]
    assert all(rows[i][j] == rows[j][i] for i in range(n) for j in range(n)) and all(rows[i][i] == '0' for i in range(n))
    tot = m * (m - 1) // 2; best = tot
    for X in itertools.combinations(range(n), m):
        mask = sum(1 << v for v in X); red = sum(bin(adj[v] & mask).count('1') for v in X) // 2
        best = min(best, red, tot - red)
    return best
bad = 0; cnt = 0
for fn in sorted(glob.glob(sys.argv[1] + '/out_*.txt') + glob.glob(sys.argv[1] + '/tgt_*.txt')):
    n, m, t = map(int, re.findall(r'_(\d+)_(\d+)_(\d+)', fn)[0])
    lines = open(fn).read().split('\n')
    if not any(l.startswith('WITNESS') for l in lines): continue
    i = [k for k, l in enumerate(lines) if l.startswith('WITNESS')][0]; rows = lines[i + 1:i + 1 + n]
    s = smin(rows, m); cnt += 1; ok = s >= t; bad += not ok
    print(f'{fn.split("/")[-1]}: n={n} m={m} min scarcer colour {s} >= t={t}: {"ok" if ok else "FAIL"}')
print(f'{cnt} witnesses checked, {bad} failures')
