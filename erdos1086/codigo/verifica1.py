#!/usr/bin/env python3
# Verificador 1: determinantes enteros. |det| = 2*area.
# Uso: python3 -I verifica1.py testigos.txt
# Cada linea: n D cuenta x1,y1 x2,y2 ...
import sys
from itertools import combinations
ok = True
for line in open(sys.argv[1]):
    line = line.strip()
    if not line or line.startswith('#'):
        continue
    f = line.split()
    n, D, claim = int(f[0]), int(f[1]), int(f[2])
    pts = [tuple(int(c) for c in p.split(',')) for p in f[3:]]
    assert len(pts) == n and len(set(pts)) == n, "puntos repetidos o n incorrecto"
    hist = {}
    for (ax, ay), (bx, by), (cx, cy) in combinations(pts, 3):
        d = abs((bx - ax) * (cy - ay) - (by - ay) * (cx - ax))
        hist[d] = hist.get(d, 0) + 1
    assert sum(hist.values()) == n * (n - 1) * (n - 2) // 6
    got = hist.get(D, 0)
    best = max(v for d, v in hist.items() if d > 0)
    good = (got == claim and D > 0 and best == got)
    ok &= good
    print(f"n={n} D={D} triangulos_de_area_D/2={got} declarado={claim} max_sobre_areas_positivas={best} {'OK' if good else 'FALLO'}")
print("TODO OK" if ok else "HAY FALLOS")
sys.exit(0 if ok else 1)
