# Checks that the leaves (L) and uncertified cells (U) of Program A's output form an
# exact partition of the region [K0,K1)x[M0,M1) at depth d0 (no gaps, no overlaps).
import sys
from collections import defaultdict
fn, d0, K0, K1, M0, M1 = sys.argv[1], *map(int, sys.argv[2:7])
nodes = {}
for line in open(fn):
    t = line.split()
    d, K, M = map(int, t[1:4])
    key = (d, K, M)
    assert key not in nodes, ('duplicate', key)
    nodes[key] = t[0]
used = set()
def cover(d, K, M, dmax=40):
    if (d, K, M) in nodes:
        used.add((d, K, M)); return True
    if d >= dmax: return False
    return all(cover(d + 1, 2 * K + i, 2 * M + j) for i in (0, 1) for j in (0, 1))
ok = True
for K in range(K0, K1):
    for M in range(M0, M1):
        if not cover(d0, K, M):
            ok = False; print('gap in', K, M)
unused = set(nodes) - used
print('cells', (K1 - K0) * (M1 - M0), 'nodes', len(nodes), 'used', len(used), 'unused(overlapping)', len(unused), 'PARTITION_OK' if ok and not unused else 'FAIL')
