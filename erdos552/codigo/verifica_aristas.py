#!/usr/bin/env python3
# Verificador sin geometria (solo biblioteca estandar).  Uso:  python3 verifica_aristas.py fichero_de_aristas [n_esperado M_esperado]
# Lee una lista de aristas (una por linea: 2 enteros, o 6 enteros = dos puntos de 3 coordenadas) y no usa nada mas.
# Comprueba: sin lazos ni aristas repetidas; numero de vertices N; grado minimo delta; ningun par de vertices con dos vecinos comunes
# (equivale a no tener C4).  De ahi, con n = N - delta:  R(C4, K_{1,n}) >= N + 1.
# Cota superior (argumento de paridad del texto): con d = delta + 1 y M = N + 1, si M - 1 < (d+1)(d-1) y d*M es impar,
# no existe grafo sin C4 con M vertices y grado minimo >= d, luego R(C4, K_{1,n}) <= M.
import sys
ady = {}
m = 0
for linea in open(sys.argv[1]):
    v = linea.split()
    if not v or v[0].startswith('#'): continue
    assert len(v) in (2, 6), "linea con %d campos" % len(v)
    h = len(v) // 2
    a, b = tuple(int(x) for x in v[:h]), tuple(int(x) for x in v[h:])
    assert a != b, "lazo"
    A = ady.setdefault(a, set()); B = ady.setdefault(b, set())
    assert b not in A, "arista repetida"
    A.add(b); B.add(a); m += 1
N = len(ady)
delta = min(len(s) for s in ady.values()); Delta = max(len(s) for s in ady.values())
# C4: para cada vertice v, ningun vertice w != v debe alcanzarse por dos caminos de longitud 2
peor = 0
for v, Nv in ady.items():
    visto = set()
    for u in Nv:
        for w in ady[u]:
            if w == v: continue
            if w in visto: peor += 1
            visto.add(w)
n = N - delta; M = N + 1; d = delta + 1
print("vertices N = %d, aristas = %d, grado minimo = %d, grado maximo = %d" % (N, m, delta, Delta))
print("pares (v,w) unidos por dos caminos de longitud 2: %d  (0 = sin C4)" % peor)
ok = (peor == 0)
print("cota inferior:  R(C4, K_{1,%d}) >= %d   (complemento con grado maximo %d < %d)" % (n, M, N - 1 - delta, n))
sup = (M - 1 < (d + 1) * (d - 1)) and (d * M) % 2 == 1
print("cota superior:  M-1 = %d < (d+1)(d-1) = %d: %s;  d*M = %d es %s  ->  %s" % (M - 1, (d + 1) * (d - 1), M - 1 < (d + 1) * (d - 1), d * M, "impar" if (d * M) % 2 else "par", "R(C4, K_{1,%d}) <= %d" % (n, M) if sup else "el argumento de paridad NO se aplica"))
ok = ok and sup
if len(sys.argv) > 3:
    ok = ok and n == int(sys.argv[2]) and M == int(sys.argv[3])
print(("CORRECTO: R(C4, K_{1,%d}) = %d" % (n, M)) if ok else "FALLO")
sys.exit(0 if ok else 1)
