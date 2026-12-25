#!/usr/bin/env python3
"""el2g6.py N < edgelists > graph6 : convert 'e u-v u-v ...' lines to graph6 (own encoder)."""
import sys
N = int(sys.argv[1])
for line in sys.stdin:
    p = line.split()
    if not p: continue
    A = [[0]*N for _ in range(N)]
    for t in p[1:]:
        u, v = map(int, t.split('-')); A[u][v] = A[v][u] = 1
    bits = [A[i][j] for j in range(1, N) for i in range(j)]
    while len(bits) % 6: bits.append(0)
    s = chr(N + 63) + ''.join(chr(63 + int(''.join(map(str, bits[k:k+6])), 2)) for k in range(0, len(bits), 6))
    print(s)
