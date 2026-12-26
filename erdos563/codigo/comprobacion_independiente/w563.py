# Independent brute-force check of the Erdos #563 witnesses (Claude Opus 5.5).
# For a red/blue colouring of K_n and a size m: s(m) = min over m-sets X of min(red(X), blue(X)).
# A witness with s(m) >= v proves q(n,m) >= v. Paley(17), Paley(17)-v and 2K7 are built here, not read.
import sys, itertools
def read(fn):
    W, name, rows = {}, None, []
    for line in open(fn):
        line = line.strip()
        if line.startswith('#'):
            if name and rows: W[name] = rows
            name = line[1:].split()[0]; rows = []
        elif line: rows.append(line)
    if name and rows: W[name] = rows
    return W
def adj_from_rows(rows):
    n = len(rows); assert all(len(r) == n for r in rows)
    for i in range(n):
        assert rows[i][i] == '0'
        for j in range(n): assert rows[i][j] == rows[j][i]
    return [sum(1 << j for j in range(n) if rows[i][j] == '1') for i in range(n)]
def s(adj, m):
    n = len(adj); tot = m * (m - 1) // 2; best = None
    for X in itertools.combinations(range(n), m):
        mask = 0
        for v in X: mask |= 1 << v
        red = sum(bin(adj[v] & mask).count('1') for v in X) // 2
        b = min(red, tot - red)
        if best is None or b < best: best = b
    return best
squares = {(x * x) % 17 for x in range(1, 17)}
P17 = [sum(1 << j for j in range(17) if j != i and (i - j) % 17 in squares) for i in range(17)]
P17v = [sum(1 << (j - 1) for j in range(1, 17) if j != i and (i - j) % 17 in squares) for i in range(1, 17)]
K7K7 = [sum(1 << j for j in range(14) if j != i and (j < 7) == (i < 7)) for i in range(14)]
W = read(sys.argv[1]); A = {k: adj_from_rows(v) for k, v in W.items() if k not in ('P17', 'P17-v', '2K7')}
if 'P17' in W: assert adj_from_rows(W['P17']) == P17, 'file P17 differs from Paley(17)'
A.update({'P17': P17, 'P17-v': P17v, '2K7': K7K7})
CLAIM = {  # (witness, m): claimed minimum, from the write-up
 ('W15a', 12): 31, ('W15b', 11): 25, ('W15b', 10): 19, ('W18a', 15): 50, ('W18a', 16): 59, ('W18c', 13): 36,
 ('W18d', 14): 43, ('P17', 9): 14, ('P17', 10): 19, ('P17', 11): 24, ('P17', 12): 30, ('P17', 13): 37,
 ('P17-v', 9): 14, ('P17-v', 10): 19, ('P17-v', 11): 24, ('P17-v', 12): 30, ('P17-v', 13): 37, ('2K7', 10): 20, ('2K7', 11): 25}
ok = True
for (w, m), v in CLAIM.items():
    got = s(A[w], m); ok &= (got == v)
    print(f'{w:6s} n={len(A[w]):2d} m={m:2d}: min scarcer colour over all {m}-sets = {got} (claimed {v}) {"ok" if got == v else "MISMATCH"}')
print('ALL WITNESSES OK' if ok else 'SOME WITNESS FAILED')
