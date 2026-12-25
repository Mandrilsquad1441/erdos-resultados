#!/usr/bin/env python3
# Build the bipartite "difference cover" graph: G = Z_a x|_r Z_b, (x,y)(x',y')=(x+r^y x', y+y').
# Points g in G (vertex id = index), lines h in G (vertex id = |G| + index); point g ~ line h  iff  h^{-1} g in D.
# usage: mkcay.py a b r "x1,y1 x2,y2 ..."   -> prints "n m" and the edge list
import sys
a, b, r = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
D = [tuple(int(z) for z in s.split(',')) for s in sys.argv[4].split()]
assert pow(r, b, a) == 1 % a
def mul(g, h): return ((g[0] + pow(r, g[1], a) * h[0]) % a, (g[1] + h[1]) % b)
els = [(x, y) for x in range(a) for y in range(b)]
idx = {g: i for i, g in enumerate(els)}
v = a * b
edges = sorted({(idx[mul(h, d)], v + idx[h]) for h in els for d in D})
print(2 * v, len(edges))
for p, l in edges: print(p, l)
print("# G=Z%d x|_%d Z%d, D=%s" % (a, r, b, D))
