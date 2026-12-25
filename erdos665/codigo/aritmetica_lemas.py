#!/usr/bin/env python3
# Erdos #665. Repasa por fuerza bruta la aritmetica de los lemas 3, 4 y 5 (n = 32, 33, 34; bloques >= 5; K = 7).
# No busca disenos. Para un 7-bloque B y cada y de B, los bloques != B por y parten los n-7 puntos de fuera en
# partes de tamano 4, 5 o 6 (r_y - 1 partes). Enumera los tipos de particion, y todas las maneras de que
#     suma_y pares(y) + 10*d5 + 15*d6 = C(n-7, 2)
# (d5, d6 = numero de bloques de 5 y de 6 puntos disjuntos de B). Marca las que sobreviven a la regla
#     "si r_y = 6, todo 7-bloque pasa por y; luego ningun otro y' de B puede tener una parte de tamano 6,
#      y no puede haber dos puntos con r = 6 salvo que B sea el unico 7-bloque".
from itertools import combinations_with_replacement as cwr
from math import comb
for n in (32,33,34):
    off=n-7; total=comb(off,2)
    print('n=%d: puntos fuera de B = %d, pares = %d'%(n,off,total))
    # tipos de punto (r,e) con n-1 = 4r+e, 0<=e<=2r
    print('  tipos de punto (r,e):',[(r,n-1-4*r) for r in range(1,n) if 0<=n-1-4*r<=2*r])
    tipos=[]
    for r in (6,7,8):
        for parts in cwr((4,5,6),r-1):
            if sum(parts)==off:
                tipos.append((r,parts,sum(comb(s,2) for s in parts)))
    for t in tipos: print('  y con r=%d: partes %s, pares %d'%t)
    maxd5 = 0 if n==32 else 3
    maxd6 = 3 if n==34 else 0          # n=32: no hay puntos con r=8; n=33: los puntos con r=8 solo estan en 5-bloques
    sols=[]
    for combo in cwr(range(len(tipos)),7):
        s=sum(tipos[i][2] for i in combo)
        for d5 in range(maxd5+1):
            for d6 in range(maxd6+1):
                if s+10*d5+15*d6==total:
                    u=sum(1 for i in combo if tipos[i][0]==6)
                    seis=sum(1 for i in combo if tipos[i][0]==7 and 6 in tipos[i][1])
                    ok = (u==0) or (u==1 and seis==0)
                    if n==32: ok=True   # en n=32 la regla no hace falta
                    sols.append((combo,d5,d6,ok))
    for combo,d5,d6,ok in sols:
        print('  solucion: %s  d5=%d d6=%d  %s'%([tipos[i][1] for i in combo],d5,d6,'SOBREVIVE' if ok else 'excluida por la regla'))
    print('  soluciones aritmeticas: %d; sobreviven: %d'%(len(sols),sum(1 for x in sols if x[3])))
