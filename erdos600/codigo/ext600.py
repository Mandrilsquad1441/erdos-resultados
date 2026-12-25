#!/usr/bin/env python3
"""ext600.py d emin < H.g6 > found.txt  -- method 1 extension for Erdos #600, r = 3.
Independent of ext600.c: instead of trying every d-subset S and re-checking all edges,
it derives forced and forbidden vertices from the triangle counts t_H of H:
  * an edge of H in no triangle must get one from z, so both ends are in S;
  * a vertex of degree d-1 in H must be in S (z has minimum degree d);
  * an edge of H in 2 triangles must not have both ends in S;
  * each s in S needs 1 or 2 neighbours of H inside S (triangles on the edge zs).
Output lines: 'edges u-v u-v ...' for G = H + z, z = m."""
import sys
from itertools import combinations

def g6decode(s):
    s = s.strip(); n = ord(s[0]) - 63
    bits = []
    for ch in s[1:]:
        x = ord(ch) - 63
        bits.extend((x >> k) & 1 for k in range(5, -1, -1))
    nb = [0] * n; k = 0
    for j in range(1, n):
        for i in range(j):
            if bits[k]: nb[i] |= 1 << j; nb[j] |= 1 << i
            k += 1
    return n, nb

POP = [bin(x).count('1') for x in range(1 << 16)]
def pc(x): return POP[x & 0xffff] + POP[x >> 16]

def main():
    d, emin = int(sys.argv[1]), int(sys.argv[2])
    nin = nout = 0; maxe = -1
    out = sys.stdout
    for line in sys.stdin:
        if not line.strip(): continue
        m, nb = g6decode(line); nin += 1
        deg = [pc(x) for x in nb]; eH = sum(deg) // 2
        if eH + d < emin or min(deg) < d - 1: continue
        forced = 0; T2 = [0] * m; bad = False
        for u in range(m):
            if deg[u] == d - 1: forced |= 1 << u
            x = nb[u]
            while x:
                v = (x & -x).bit_length() - 1; x &= x - 1
                t = pc(nb[u] & nb[v])
                if t == 0: forced |= (1 << u) | (1 << v)
                elif t == 2: T2[u] |= 1 << v
                elif t > 2: bad = True
        if bad: raise SystemExit('input not in class B2')
        need = d - pc(forced)
        if need < 0: continue
        rest = [v for v in range(m) if not (forced >> v) & 1]
        for T in combinations(rest, need):
            S = forced
            for v in T: S |= 1 << v
            ok = True; y = S
            while y:
                s = (y & -y).bit_length() - 1; y &= y - 1
                k = pc(nb[s] & S)
                if k < 1 or k > 2 or (T2[s] & S): ok = False; break
            if not ok: continue
            nout += 1; e = eH + d; maxe = max(maxe, e)
            edges = [f'{u}-{v}' for u in range(m) for v in range(u + 1, m) if (nb[u] >> v) & 1]
            edges += [f'{v}-{m}' for v in range(m) if (S >> v) & 1]
            out.write(f'{e} ' + ' '.join(edges) + '\n')
    sys.stderr.write(f'ext600.py d={d} emin={emin}: input graphs={nin}, admissible extensions={nout}, max edges={maxe}\n')

main()
