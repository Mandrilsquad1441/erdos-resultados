#!/usr/bin/env python3
# Mapa de decadas [10^e, 10^(e+1)) para Erdos #376, sin enumerar todas las soluciones.
# Para cada decada con alguna solucion imprime:  e  primera_solucion  ultima_solucion
# Uso: python3 -I mapa.py METODO K [E0]   METODO = cyl (arbol de cilindros) | leap (salto de rana); decadas E0 <= e < K.
import sys
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cyl, succ_leap
PR = [3, 5, 7]
def succ(method, T, K):
    if method == 'cyl':
        w = 40
        while True:
            r, _ = cyl.search(PR, T, T*10**w, 1)
            if r: return r[0]
            w *= 3
    return succ_leap.succ(PR, T)[0]
def pred(method, T, LO):
    if method == 'cyl':
        r, _ = cyl.search(PR, LO, T, 1, True); return r[0]
    return succ_leap.pred(PR, T)
method = sys.argv[1]; K = int(sys.argv[2]); e = int(sys.argv[3]) if len(sys.argv) > 3 else 0
while e < K:
    f = succ(method, 10**e, K)
    e = len(str(f)) - 1
    if e >= K: break
    l = pred(method, 10**(e+1) - 1, 10**e)
    assert 10**e <= f <= l < 10**(e+1)
    print(e, f, l); sys.stdout.flush()
    e += 1
