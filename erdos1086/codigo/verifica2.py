#!/usr/bin/env python3
# Verificador 2 (escrito aparte): formula del cordon con fracciones exactas,
# recorriendo indices i<j<k y agrupando por area (no por determinante).
import sys
from fractions import Fraction as Fr
def area(P, Q, R):
    s = Fr(P[0]) * Fr(Q[1]) + Fr(Q[0]) * Fr(R[1]) + Fr(R[0]) * Fr(P[1])
    s -= Fr(Q[0]) * Fr(P[1]) + Fr(R[0]) * Fr(Q[1]) + Fr(P[0]) * Fr(R[1])
    return abs(s) / 2
todo = True
with open(sys.argv[1]) as fh:
    for ln in fh:
        if ln.lstrip().startswith('#') or not ln.strip():
            continue
        campos = ln.split()
        n = int(campos[0]); D = int(campos[1]); dec = int(campos[2])
        P = []
        for c in campos[3:]:
            x, y = c.split(',')
            P.append((int(x), int(y)))
        if len(P) != n or len(set(P)) != n:
            print("n incorrecto"); todo = False; continue
        cuenta = 0; total = 0; objetivo = Fr(D, 2)
        for i in range(n):
            for j in range(i + 1, n):
                for k in range(j + 1, n):
                    total += 1
                    if area(P[i], P[j], P[k]) == objetivo:
                        cuenta += 1
        bien = (cuenta == dec) and objetivo > 0 and total == n * (n - 1) * (n - 2) // 6
        todo = todo and bien
        print("n=%d area=%s cuenta=%d declarado=%d %s" % (n, objetivo, cuenta, dec, "OK" if bien else "FALLO"))
print("TODO OK" if todo else "HAY FALLOS")
sys.exit(0 if todo else 1)
