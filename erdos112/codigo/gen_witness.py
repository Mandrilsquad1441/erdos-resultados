#!/usr/bin/env python3
# gen_witness.py n t A M "S_00;S_01;...;S_(t-1)(t-1)"   (row-major, each S_ij a space-separated list, may be empty)
# Writes to stdout the arc list of the t-circulant oriented graph on Z_n x {0..t-1}:
# vertex (x,i) has number i*n + x, and there is an arc (x,i) -> (x+d mod n, j) for every d in S_ij.
import sys
n, t, A, M = map(int, sys.argv[1:5])
blocks = sys.argv[5].split(';')
assert len(blocks) == t * t
print(n * t, A, M)
for idx, b in enumerate(blocks):
    i, j = divmod(idx, t)
    for d in map(int, b.split()):
        for x in range(n):
            print(i * n + x, j * n + (x + d) % n)
