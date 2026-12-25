#!/usr/bin/env python3
"""p600.py -- independent checker for Erdos #600 (r fixed): graph6 decoding written from the
format spec, and the predicate 'every edge lies in at least 1 and at most r-1 triangles'."""
import sys
def g6decode(s):
    s = s.strip()
    data = [ord(c) - 63 for c in s]
    if data[0] == 63:  # n >= 63 (not needed here)
        raise ValueError('large n not supported')
    n = data[0]; bits = []
    for x in data[1:]:
        for k in range(5, -1, -1):
            bits.append((x >> k) & 1)
    adj = [set() for _ in range(n)]; idx = 0
    for j in range(1, n):
        for i in range(j):
            if bits[idx]:
                adj[i].add(j); adj[j].add(i)
            idx += 1
    assert all(b == 0 for b in bits[idx:]), 'padding'
    return n, adj
def books(n, adj):
    return {(u, v): len(adj[u] & adj[v]) for u in range(n) for v in adj[u] if u < v}
def admissible(n, adj, r):
    b = books(n, adj)
    return all(1 <= x <= r - 1 for x in b.values()), len(b)
if __name__ == '__main__':
    r = int(sys.argv[1])
    for fn in sys.argv[2:]:
        cnt = {}
        for line in open(fn):
            if not line.strip(): continue
            n, adj = g6decode(line)
            ok, e = admissible(n, adj, r)
            assert ok, line
            cnt[e] = cnt.get(e, 0) + 1
        print(fn, 'all admissible; edge-count histogram', sorted(cnt.items()))
