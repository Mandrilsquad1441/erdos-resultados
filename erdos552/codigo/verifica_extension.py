#!/usr/bin/env python3
# Comprueba el Teorema 2 (lema de extension) en un caso:  cuerpo base K = GF(q0), q0 = p^k0, extension F = GF(q0^j).
# Uso:  python3 verifica_extension.py p k0 j datos/qQ0_borrados.txt [c_0 c_1 ... c_{k0-1}]
#   Los c_i son los coeficientes del polinomio  x^k0 + c_{k0-1} x^{k0-1} + ... + c_0  con el que estan escritas las
#   coordenadas del fichero (solo si k0 > 1).  Ejemplos:
#     python3 verifica_extension.py 29 1 2 datos/q29_borrados.txt          (q = 841)
#     python3 verifica_extension.py 5 2 2 datos/q25_borrados.txt 1 1       (q = 625;  x^2 + x + 1)
#     python3 verifica_extension.py 7 2 2 datos/q49_borrados.txt 1 0       (q = 2401; x^2 + 1)
# Con  --control i  al final se cambia un punto de S_F por otro (control negativo: debe dar FALLO).
# Solo biblioteca estandar.  Construye F con tablas de logaritmos (no comparte codigo con el generador), sumerge K en F,
# forma el conjunto S_F del Teorema 2 a partir del conjunto base S_0 y comprueba que todo punto de PG(2,F) fuera de S_F
# conserva al menos q-1 vecinos fuera de S_F.  Tambien comprueba la configuracion base sobre K.
import sys, itertools
p = int(sys.argv[1]); k0 = int(sys.argv[2]); j = int(sys.argv[3]); fich = sys.argv[4]
f0 = [int(c) for c in sys.argv[5:5 + k0]] if k0 > 1 else None
n = k0 * j; q0 = p ** k0; q = p ** n

# ---------- cuerpo F = F_p[x]/(g), con g tal que x genera F^* (eso prueba ademas que es un cuerpo)
def potencias(g):
    v = [1] + [0] * (n - 1); vistos = []
    for _ in range(q - 1):
        vistos.append(tuple(v))
        c = v[n - 1]; v = [0] + v[:n - 1]
        if c: v = [(v[t] - c * g[t]) % p for t in range(n)]
    return vistos, tuple(v)
EXP = None
for g in itertools.product(range(p), repeat=n):
    if g[0] == 0: continue
    vistos, fin = potencias(g)
    if fin == vistos[0] and len(set(vistos)) == q - 1: EXP = vistos; G = g; break
assert EXP is not None
LOG = {v: e for e, v in enumerate(EXP)}
ORD = q - 1
# elementos: -1 = cero; e en 0..q-2 = x^e
def mul(a, b): return -1 if a < 0 or b < 0 else (a + b) % ORD
def inv(a): return (-a) % ORD
ZECH = [0] * ORD                      # 1 + x^e = x^ZECH[e]  (o -1)
uno = EXP[0]
for e in range(ORD):
    s = tuple((a + b) % p for a, b in zip(uno, EXP[e]))
    ZECH[e] = LOG.get(s, -1)
def add(a, b):
    if a < 0: return b
    if b < 0: return a
    z = ZECH[(b - a) % ORD]
    return -1 if z < 0 else (a + z) % ORD
MENOS1 = 0 if p == 2 else ORD // 2
def neg(a): return a if a < 0 else (a + MENOS1) % ORD
def es_cuadrado(a): return a >= 0 and a % 2 == 0          # cuadrado no nulo
assert ORD % 4 == 0, "hace falta q = 1 (mod 4)"
ZERO, ONE = -1, 0
def dot(x, y): return add(add(mul(x[0], y[0]), mul(x[1], y[1])), mul(x[2], y[2]))
def norma(v):
    for c in v:
        if c >= 0:
            ic = inv(c); return (mul(v[0], ic), mul(v[1], ic), mul(v[2], ic))
    raise ValueError
def recta_polar(s):
    if s[0] >= 0:
        c = inv(s[0]); u = (neg(mul(s[1], c)), ONE, ZERO); v = (neg(mul(s[2], c)), ZERO, ONE)
    elif s[1] >= 0:
        u = (ONE, ZERO, ZERO); v = (ZERO, neg(mul(s[2], inv(s[1]))), ONE)
    else:
        u = (ONE, ZERO, ZERO); v = (ZERO, ONE, ZERO)
    pts = [norma(v)]
    for mu in range(-1, ORD):
        pts.append(norma((add(u[0], mul(mu, v[0])), add(u[1], mul(mu, v[1])), add(u[2], mul(mu, v[2])))))
    return pts

# ---------- inmersion de K = GF(q0) en F
def entero(m):                         # m en 0..p-1 como elemento de F
    m %= p
    return ZERO if m == 0 else LOG[tuple([m] + [0] * (n - 1))]
if k0 == 1:
    emb = [entero(a) for a in range(q0)]
else:
    theta = None
    for e in range(ORD):               # raiz de f0 en F
        val = ZERO; pw = ONE
        for c in f0 + [1]:
            val = add(val, mul(entero(c), pw)); pw = mul(pw, e)
        if val == ZERO: theta = e; break
    assert theta is not None
    emb = []
    for a in range(q0):
        val = ZERO; pw = ONE
        for t in range(k0):
            val = add(val, mul(entero((a // p ** t) % p), pw)); pw = mul(pw, theta)
        emb.append(val)
    assert len(set(emb)) == q0
K = set(emb)
def racional(x): return all(c in K for c in x)       # x normalizado

S0 = [norma(tuple(emb[int(c)] for c in l.split())) for l in open(fich) if l.strip()]
S0s = set(S0); assert len(S0s) == len(S0)
p1, p2 = S0[0], S0[1]
assert dot(p1, p1) != ZERO and dot(p2, p2) != ZERO and dot(p1, p2) != ZERO
PK = [x for x in ([(ONE, a, b) for a in emb for b in emb] + [(ZERO, ONE, b) for b in emb] + [(ZERO, ZERO, ONE)])]
absK = [x for x in PK if dot(x, x) == ZERO]
def exteriorK(y): return dot(y, y) != ZERO and any(dot(y, a) == ZERO for a in absK)
L1K = [x for x in PK if dot(x, p1) == ZERO]; L2K = [x for x in PK if dot(x, p2) == ZERO]
z = [x for x in L1K if x in L2K][0]
assert all(x in (p1, p2) or x in L1K or x in L2K for x in S0), "S_0 no tiene la forma de dos rectas"
assert exteriorK(p1) and exteriorK(p2) and exteriorK(z)
E1 = [x for x in L1K if x not in S0s]; E2 = [x for x in L2K if x not in S0s]
assert z in S0s and len(E1) + len(E2) == (q0 - 5) // 2
assert all(exteriorK(y) for y in E1 + E2), "hay puntos excluidos no exteriores"
# criterio usado abajo: exterior <=> norma cuadrado no nulo (vale porque -1 es cuadrado); se comprueba sobre K con el cuerpo K
cuadK = set(mul(a, a) for a in K if a >= 0)
assert all(exteriorK(y) == (dot(y, y) in cuadK) for y in L1K + L2K)
# validez de la configuracion base sobre K
S0lost = {}
for s in S0:
    for x in PK:
        if x != s and dot(x, s) == ZERO: S0lost[x] = S0lost.get(x, 0) + 1
assert all((q0 + 1 - (1 if dot(x, x) == ZERO else 0) - S0lost.get(x, 0)) >= q0 - 1 for x in PK if x not in S0s), "la configuracion base no es valida"
Y0 = [y for y in L2K if y in S0s and y != z and exteriorK(y)]
print("base: q0 = %d, |S_0| = %d, |E_1| = %d, |E_2| = %d, |Y_0| = %d; configuracion base valida" % (q0, len(S0), len(E1), len(E2), len(Y0)))

# ---------- S_F
SF = {p1, p2}
E1s = set(E1); Y0s = set(Y0)
for y in recta_polar(p1):
    if y not in E1s: SF.add(y)
for y in recta_polar(p2):
    N = dot(y, y)
    if not es_cuadrado(N) or y == z or y in Y0s: SF.add(y)       # no exterior sobre F, o z, o Y_0
if "--control" in sys.argv:        # control negativo: cambia un punto de S_F por otro de fuera; debe terminar en FALLO
    idx = int(sys.argv[sys.argv.index("--control") + 1]); viejo = sorted(SF)[idx % len(SF)]
    nuevo = next(x for x in ((ONE, (7 * idx + a) % ORD, (11 * idx + 3 * a) % ORD) for a in range(ORD)) if x not in SF)
    SF.remove(viejo); SF.add(nuevo)
t = (q + 7) // 2
print("extension: q = %d, |S_F| = %d, q + 2 + t = %d con t = (q+7)/2 = %d" % (q, len(SF), q + 2 + t, t))
ok = (len(SF) == q + 2 + t)
perdidos = {}
for s in SF:
    for x in recta_polar(s):
        if x != s: perdidos[x] = perdidos.get(x, 0) + 1
minimo = q + 1; cuenta = {}
for x, l in perdidos.items():
    if x in SF: continue
    grado = q + 1 - (1 if dot(x, x) == ZERO else 0) - l
    cuenta[grado] = cuenta.get(grado, 0) + 1
    if grado < minimo: minimo = grado
nabs_sin_perdida = 0     # los puntos absolutos sin vecinos en S tienen grado q >= q-1; nada que comprobar
Nv = q * q + q + 1 - len(SF); nn = q * (q - 1) - t; M = q * q - t
print("vertices: %d;  grados de los vertices con algun vecino en S_F: %s;  minimo %d" % (Nv, sorted(cuenta.items()), minimo))
ok = ok and minimo >= q - 1 and Nv == M - 1 and t % 2 == 0 and M % 2 == 1
print(("CORRECTO: ER(%d) - S_F tiene %d vertices y grado minimo >= %d  =>  R(C4, K_{1,%d}) = %d" % (q, Nv, q - 1, nn, M)) if ok else "FALLO")
sys.exit(0 if ok else 1)
