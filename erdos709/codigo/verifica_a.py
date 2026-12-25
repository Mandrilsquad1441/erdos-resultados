#!/usr/bin/env python3
# Verificador A: para cada modulo m de A enumera sus multiplos en el bloque {a+1,...,a+L} con division entera
# y cuenta la union.  Si |union| < |A| no hay representantes distintos (Hall).  Uso: python3 -I verifica_a.py cert.txt
import sys
c={}
for ln in open(sys.argv[1]):
    if ln.startswith('#') or '=' not in ln: continue
    key,v=ln.strip().split('=',1); c[key]=v
a=int(c['a']); L=int(c['L']); M=int(c['M']); A=[int(x) for x in c['A'].split()]
assert len(set(A))==len(A) and min(A)>=2 and max(A)==M
union=set(); porm=[]
for m in A:
    x=(a//m+1)*m; cnt=0
    while x<=a+L:
        union.add(x); cnt+=1; x+=m
    porm.append(cnt)
print("n=%d M=%d L=%d L/M=%.6f multiplos por modulo: min=%d max=%d; union=%d"%(len(A),M,L,L/M,min(porm),max(porm),len(union)))
assert len(union)<len(A)
print("OK: |union| = %d < n = %d  =>  el bloque de L = %d > %d*M enteros no admite multiplos distintos"%(len(union),len(A),L,L//M))
