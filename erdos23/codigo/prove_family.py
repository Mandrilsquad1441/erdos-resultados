#!/usr/bin/env python3
"""Program A (symbolic, exact).  Family G_m on 5m+2 vertices, m >= 2.

Classes (name: size as (coefficient of m, constant)):
  A0: m      A1p: m-1   a1: 1    A2: m    A3: m    A4p: m-1   a4: 1    x: 1    y: 1
Edges between classes (complete bipartite between the two classes):
  pentagon:  A0-A1, A1-A2, A2-A3, A3-A4, A4-A0   with A1 = A1p + a1, A4 = A4p + a4
  gadget:    x-a1, x-a4, x-y, y-A1p, y-A4p
By the twin lemma (see write-up) some optimal 2-colouring is constant on every class, so
  D2(G_m) = min over the 2^9 class colourings S of  P_S(m) = sum_{class edges uv, same colour} |u||v|.
Each P_S is a polynomial of degree <= 2 in m with integer coefficients.  We check, exactly,
that P_S(m) - (m^2+1) >= 0 for every integer m >= 2 and every S, and list the S with equality
for all m.  Nothing here depends on floating point.
"""
from itertools import product
size = {'A0':(1,0),'A1p':(1,-1),'a1':(0,1),'A2':(1,0),'A3':(1,0),'A4p':(1,-1),'a4':(0,1),'x':(0,1),'y':(0,1)}
names = list(size)
E = [('A0','A1p'),('A0','a1'),('A1p','A2'),('a1','A2'),('A2','A3'),('A3','A4p'),('A3','a4'),('A4p','A0'),('a4','A0'),
     ('x','a1'),('x','a4'),('x','y'),('y','A1p'),('y','A4p')]
assert len(E) == 14 and sum(a for a,b in size.values()) == 5 and sum(b for a,b in size.values()) == 2
# class graph is triangle-free
adj = {v:set() for v in names}
for u,v in E: adj[u].add(v); adj[v].add(u)
for u,v in E: assert not (adj[u] & adj[v]), "triangle"
def mul(p,q):  # (a m + b)(c m + d) -> (m^2, m, 1)
    return (p[0]*q[0], p[0]*q[1]+p[1]*q[0], p[1]*q[1])
def nonneg_for_all_m_ge_2(c2,c1,c0):
    # q(m)=c2 m^2+c1 m+c0, substitute m=t+2, t>=0 integer
    d2, d1, d0 = c2, 4*c2+c1, 4*c2+2*c1+c0
    if d2 < 0: return False
    if d2 == 0: return d1 >= 0 and d0 >= 0
    if d1 >= 0: return d0 >= 0
    t0 = (-d1)//(2*d2)            # convex: integer minimum at floor or ceil of -d1/(2 d2)
    return all(d2*t*t+d1*t+d0 >= 0 for t in (0, t0, t0+1))
tight = []; worst = None
for bits in product((0,1), repeat=len(names)):
    col = dict(zip(names,bits))
    c = [0,0,0]
    for u,v in E:
        if col[u] == col[v]:
            p = mul(size[u],size[v]); c = [c[i]+p[i] for i in range(3)]
    q = (c[0]-1, c[1], c[2]-1)     # P_S(m) - (m^2+1)
    assert nonneg_for_all_m_ge_2(*q), (col, c)
    if q == (0,0,0): tight.append(col)
print("all 512 class colourings satisfy P_S(m) >= m^2+1 for every integer m >= 2")
print("colourings with P_S(m) = m^2+1 identically:", len(tight))
for col in tight:
    if col['A0'] == 0: print("  side 1:", [v for v in names if col[v]])
# numeric cross-check of the same minimum for m = 2..40 (plain integers)
for m in range(2,41):
    w = {v: a*m+b for v,(a,b) in size.items()}
    best = min(sum(w[u]*w[v] for u,v in E if col[u]==col[v])
               for col in (dict(zip(names,bits)) for bits in product((0,1), repeat=9)))
    assert best == m*m+1, (m,best)
print("class-colouring minimum equals m^2+1 for m = 2..40")
# m = 1 is excluded: A1p and A4p are empty and the value is 1 = m^2
