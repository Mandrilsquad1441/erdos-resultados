#!/usr/bin/env python3
# Comprueba una configuracion: N pares (beta, delta) con deltas distintos; capas Y_j = {beta + j*delta}, j=0..k-1.
# Es "deficiente" si sum_j |Y_j| < N.  Uso: python3 -I comprueba_config.py datos/config_k3_N17.txt
import sys
def lee(path):
    k=None; pares=[]
    for ln in open(path):
        ln=ln.split('#')[0].strip()
        if not ln: continue
        if ln.startswith('k='): k=int(ln[2:]); continue
        b,d=ln.split(); pares.append((int(b),int(d)))
    return k,pares
if __name__=="__main__":
    k,pares=lee(sys.argv[1]); N=len(pares)
    deltas=[d for b,d in pares]
    assert len(set(deltas))==N, "deltas repetidos"
    capas=[set(b+j*d for b,d in pares) for j in range(k)]
    tam=[len(Y) for Y in capas]
    print("k=%d N=%d capas=%s suma=%d deficiente=%s"%(k,N,tam,sum(tam),sum(tam)<N))
    # minimalidad: al quitar cualquier progresion deja de ser deficiente?
    minimal=True
    if N>1000: minimal='no comprobada (N>1000)'
    for i in (range(N) if N<=1000 else []):
        r=pares[:i]+pares[i+1:]
        s=sum(len(set(b+j*d for b,d in r)) for j in range(k))
        if s<N-1: minimal=False
    print("minimal (ningun subconjunto de N-1 es deficiente):",minimal)
    assert sum(tam)<N
