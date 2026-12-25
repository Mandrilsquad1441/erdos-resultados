#!/usr/bin/env python3
# Segundo comprobador de configuraciones, escrito aparte: lee los pares, ordena los puntos (capa, valor) y cuenta.
import sys
for ruta in sys.argv[1:]:
    filas=[l.split('#')[0].split() for l in open(ruta)]
    k=[int(f[0][2:]) for f in filas if len(f)==1 and f[0].startswith('k=')][0]
    pares=[(int(f[0]),int(f[1])) for f in filas if len(f)==2]
    pasos=sorted(p[1] for p in pares)
    repetidos=sum(1 for i in range(1,len(pasos)) if pasos[i]==pasos[i-1])
    puntos=sorted((j,b+j*d) for b,d in pares for j in range(k))
    distintos=1+sum(1 for i in range(1,len(puntos)) if puntos[i]!=puntos[i-1])
    print("%s: k=%d N=%d pasos repetidos=%d puntos=%d -> %s"%(ruta,k,len(pares),repetidos,distintos,"DEFICIENTE" if repetidos==0 and distintos<len(pares) else "NO"))
