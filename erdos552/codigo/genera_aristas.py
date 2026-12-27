#!/usr/bin/env python3
# Escribe la lista de aristas de ER(q) - S, q = p^k.   Uso:  python3 genera_aristas.py p k borrados.txt aristas.txt [c_0 ... c_{k-1}]
#   k = 1: enteros modulo p.   k > 1: los elementos son enteros 0..q-1 leidos en base p como polinomios en x modulo
#   x^k + c_{k-1} x^{k-1} + ... + c_0  (los c_i se dan en la linea de ordenes).
# Numeracion de vertices: i-esimo punto no borrado en el orden (1,a,b) (a creciente, dentro b creciente), (0,1,b), (0,0,1).
# Solo biblioteca estandar; aritmetica de polinomios directa, sin codigo comun con los verificadores ni con el buscador.
import sys
p = int(sys.argv[1]); k = int(sys.argv[2]); q = p ** k
f = [int(c) for c in sys.argv[5:5 + k]] if k > 1 else [0]
assert p > 2 and all(p % d for d in range(2, int(p ** 0.5) + 1)), "p debe ser primo impar"
def dig(a): return [(a // p ** i) % p for i in range(k)]
def und(d): return sum(d[i] * p ** i for i in range(k))
def prod(a, b):
    if k == 1: return a * b % p
    A = dig(a); B = dig(b); r = [0] * (2 * k - 1)
    for i in range(k):
        if A[i]:
            for j in range(k): r[i + j] = (r[i + j] + A[i] * B[j]) % p
    for i in range(2 * k - 2, k - 1, -1):
        c = r[i]
        if c:
            for j in range(k): r[i - k + j] = (r[i - k + j] - c * f[j]) % p
    return und(r[:k])
MUL = [[prod(a, b) for b in range(q)] for a in range(q)]
assert all(MUL[a][b] != 0 for a in range(1, q) for b in range(1, q)), "el polinomio no es irreducible"
if k == 1:
    ADD = [[(a + b) % p for b in range(q)] for a in range(q)]
else:
    D = [dig(a) for a in range(q)]
    ADD = [[und([(x + y) % p for x, y in zip(D[a], D[b])]) for b in range(q)] for a in range(q)]
NEG = [ADD[a].index(0) for a in range(q)]
INV = [0] + [MUL[a].index(1) for a in range(1, q)]
def norma(v):
    for c in v:
        if c:
            ic = INV[c]; return (MUL[v[0]][ic], MUL[v[1]][ic], MUL[v[2]][ic])
S = set(norma(tuple(int(c) for c in l.split())) for l in open(sys.argv[3]) if l.strip())
P = [(1, a, b) for a in range(q) for b in range(q)] + [(0, 1, b) for b in range(q)] + [(0, 0, 1)]
num = {}
for x in P:
    if x not in S: num[x] = len(num)
m = 0
with open(sys.argv[4], "w") as fo:
    for x, ix in num.items():
        a, b, c = x
        # recta polar de x: puntos y con a*y0 + b*y1 + c*y2 = 0, generada por dos soluciones independientes u, v
        if a: u = (NEG[MUL[b][INV[a]]], 1, 0); v = (NEG[MUL[c][INV[a]]], 0, 1)
        elif b: u = (1, 0, 0); v = (0, NEG[MUL[c][INV[b]]], 1)
        else: u = (1, 0, 0); v = (0, 1, 0)
        for y in [norma(v)] + [norma((ADD[u[0]][MUL[mu][v[0]]], ADD[u[1]][MUL[mu][v[1]]], ADD[u[2]][MUL[mu][v[2]]])) for mu in range(q)]:
            iy = num.get(y)
            if iy is not None and iy > ix: fo.write("%d %d\n" % (ix, iy)); m += 1
print("vertices %d, aristas %d" % (len(num), m))
