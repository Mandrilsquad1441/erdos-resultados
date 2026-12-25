#!/usr/bin/env python3
# Control: el mismo recuento exacto (pares (u,v) = u + v*sqrt3) aplicado a las configuraciones PUBLICAS
# de jartox11 (certificados.json, n = 7..15) debe dar los valores publicados 5,6,7,8,8,9,10,11,12.
# Uso: control_publicos.py certificados.json   (fichero de github.com/jartox11/erdos-mining, problems/653)
import json, sys
d = json.load(open(sys.argv[1]))["configuraciones"]
for n in sorted(d, key=int):
    P = d[n]; R = []
    for i, (x, y) in enumerate(P):
        s = set()
        for j, (u, v) in enumerate(P):
            if i == j: continue
            a0, a1, b0, b1 = x[0]-u[0], x[1]-u[1], y[0]-v[0], y[1]-v[1]
            s.add((a0*a0 + 3*a1*a1 + b0*b0 + 3*b1*b1, 2*a0*a1 + 2*b0*b1))
        R.append(len(s))
    print("n=%s valores distintos de R = %d  espectro = %s" % (n, len(set(R)), sorted(set(R))))
