#!/usr/bin/env python3
# Verificador geometrico en Python (solo biblioteca estandar), para q primo.
# Uso:  python3 verifica.py q datos/qQ_borrados.txt [--compara datos/qQ_aristas.txt]
# En el fichero de aristas los vertices son 0..N-1: el vertice i es el i-esimo punto no borrado en el orden
# (1,a,b) con a,b crecientes (a primero), luego (0,1,b), luego (0,0,1).
# Comprueba que ER(q) menos los puntos del fichero es un grafo sin C4 con q^2-t-1 vertices y grado minimo >= q-1,
# y repasa la aritmetica de la cota superior (paridad).  q primo impar.
import sys, itertools
q = int(sys.argv[1]); fich = sys.argv[2]
assert q > 2 and all(q % p for p in range(2, int(q ** 0.5) + 1)), "q debe ser primo impar"

def canon(v):
    v = tuple(c % q for c in v)
    for c in v:
        if c:
            i = pow(c, q - 2, q)
            return tuple((x * i) % q for x in v)
    raise ValueError("vector nulo")

def orto(x, y):
    return (x[0] * y[0] + x[1] * y[1] + x[2] * y[2]) % q == 0

puntos = [(1, a, b) for a in range(q) for b in range(q)] + [(0, 1, b) for b in range(q)] + [(0, 0, 1)]
assert len(puntos) == q * q + q + 1 and len(set(puntos)) == len(puntos)
S = [canon(tuple(int(t) for t in l.split())) for l in open(fich) if l.strip()]
assert len(set(S)) == len(S), "puntos repetidos"
Sset = set(S)
resto = [p for p in puntos if p not in Sset]
N = len(resto)
ady = {p: set() for p in resto}
for a, b in itertools.combinations(resto, 2):
    if orto(a, b):
        ady[a].add(b); ady[b].add(a)
grados = sorted(len(ady[p]) for p in resto)
dist = {}
for g in grados: dist[g] = dist.get(g, 0) + 1
aristas = sum(grados) // 2
maxcod = 0
for a, b in itertools.combinations(resto, 2):
    c = len(ady[a] & ady[b])
    if c > maxcod: maxcod = c
k = len(S); t = k - q - 2; n = q * (q - 1) - t
print("q =", q, " puntos borrados k =", k, " t = k-q-2 =", t)
print("vertices N =", N, " aristas =", aristas, " grados", dist, " grado minimo", grados[0])
print("maximo numero de vecinos comunes de dos vertices:", maxcod, "(sin C4 si y solo si es <= 1)")
ok = True
ok &= (N == q * q - t - 1)
ok &= (grados[0] >= q - 1)
ok &= (maxcod <= 1)
print("complemento: grado maximo", N - 1 - grados[0], "< n =", n, ":", N - 1 - grados[0] < n)
ok &= (N - 1 - grados[0] < n)
print("=> R(C4, K_{1,%d}) >= %d" % (n, N + 1))
# cota superior: grafo sin C4 con M = q^2 - t vertices y grado minimo >= q
M = q * q - t
posibles = [D for D in range(q, M) if D * (q - 2) <= M - 1 - D]   # D(q-2) <= M-1-D es necesario
print("grados posibles de un vertice en un grafo sin C4 con", M, "vertices y grado minimo >=", q, ":", posibles)
par = (M * q) % 2
print("M*q =", M * q, "impar" if par else "par")
ok &= (posibles == [q]) and par == 1 and t % 2 == 0 and 1 <= t
print("=> R(C4, K_{1,%d}) <= %d" % (n, M))
ok &= (M == N + 1)
if "--compara" in sys.argv:
    inp = sys.argv[sys.argv.index("--compara") + 1]
    E = set()
    for l in open(inp):
        v = [int(x) for x in l.split()]
        if v:
            assert len(v) == 2 and v[0] != v[1] and frozenset(v) not in E
            E.add(frozenset(v))
    num = {p: i for i, p in enumerate(resto)}
    mine = set(frozenset([num[a], num[b]]) for a in resto for b in ady[a])
    print("el fichero de aristas coincide con ER(q)-S:", E == mine, "(", len(E), "aristas )")
    ok &= (E == mine)
print("RESULTADO:", ("CORRECTO: R(C4, K_{1,%d}) = %d" % (n, M)) if ok else "FALLO")
sys.exit(0 if ok else 1)
