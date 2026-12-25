#!/usr/bin/env python3
"""umbral450.py (Erdos #450): Y(eps,n) y M_n(w) a partir del perfil exacto d_j (fichero perfil_n<n>.txt de huecos450).
d_j = menor numero de casillas consecutivas que contienen j enteros marcados (con divisor en (n,2n)).
  * M_n(w) = max{ j : d_j <= w }   (maximo de marcados en w casillas consecutivas), valido si w < d_J.
  * j es mala para eps=a/b  <=>  d_j + 1 <= ceil(b*j/a) - 1;   Y = max_j mala ceil(b*j/a), o 0.
  * cierre: g_j = b*j - a*d_j es subaditiva y (j mala => g_j > 0); si g_j <= 0 en [J0, 2*J0) no hay malas >= J0.
    Sin cierre dentro del perfil el programa lo dice y no da valor.
Uso: python3 -I umbral450.py perfil_n<n>.txt a b      |      python3 -I umbral450.py perfil_n<n>.txt M w"""
import sys
d = {}
for l in open(sys.argv[1]):
    if l.startswith("#"): continue
    j, dj = map(int, l.split()); d[j] = dj
J = max(d)
if sys.argv[2] == "M":
    w = int(sys.argv[3]); assert w < d[J], "w demasiado grande para este perfil"
    print(max([0] + [j for j in d if d[j] <= w]))
else:
    a, b = int(sys.argv[2]), int(sys.argv[3])
    malas = [j for j in d if d[j] + 1 <= -((-b * j) // a) - 1]
    ult = max(malas) if malas else 0
    J0 = next((c for c in range(ult + 1, (J + 1) // 2 + 1)
               if all(b * j - a * d[j] <= 0 for j in range(c, 2 * c))), None)
    if J0 is None:
        print("sin cierre con J = %d (eps demasiado cerca de la densidad): no se da valor" % J)
    else:
        Y = max([0] + [-((-b * j) // a) for j in malas])
        print("Y(%d/%d) = %d   (ultima j mala = %d, cierre J0 = %d)" % (a, b, Y, ult, J0))
