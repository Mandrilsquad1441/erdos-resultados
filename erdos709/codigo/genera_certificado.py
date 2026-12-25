#!/usr/bin/env python3
# Construye un certificado numerico a partir de una configuracion deficiente (Lema 1 del texto).
# Uso: python3 -I genera_certificado.py config.txt q salida.txt
#   T = 1 + q*h, con h = producto de los primos <= max(delta)-min(delta).
import sys
from math import gcd
def lee(path):
    k=None; pares=[]
    for ln in open(path):
        ln=ln.split('#')[0].strip()
        if not ln: continue
        if ln.startswith('k='): k=int(ln[2:]); continue
        b,d=ln.split(); pares.append((int(b),int(d)))
    return k,pares
def primos_hasta(n):
    return [p for p in range(2,n+1) if all(p%q for q in range(2,int(p**0.5)+1))]
k,pares=lee(sys.argv[1]); q=int(sys.argv[2]); N=len(pares)
ds=[d for b,d in pares]; Delta=max(ds)-min(ds)
h=1
for p in primos_hasta(Delta): h*=p
T=1+q*h
mods=[T+h*d for b,d in pares]
assert min(mods)>=2
for i in range(N):
    for j in range(i): assert gcd(mods[i],mods[j])==1
# TCR: X = -h*beta_i (mod m_i)
X=0; P=1
for (b,d),m in zip(pares,mods):
    r=(-h*b)%m
    t=((r-X)*pow(P,-1,m))%m
    X+=P*t; P*=m
X+=P   # positivo y mayor que todos los modulos
lo=max(X+h*b-m for (b,d),m in zip(pares,mods))
hi=min(X+h*b+k*m for (b,d),m in zip(pares,mods))
L=hi-lo-1; M=max(mods)
with open(sys.argv[3],'w') as f:
    f.write("# Certificado Erdos 709: A = conjunto de modulos; bloque = enteros a+1, ..., a+L\n")
    f.write("k=%d\nh=%d\nT=%d\n"%(k,h,T))
    f.write("a=%d\nL=%d\nM=%d\n"%(lo,L,M))
    f.write("A="+" ".join(str(m) for m in sorted(mods))+"\n")
print("N=%d k=%d h=%d T=%d M=%d L=%d L/M=%.6f digitos(a)=%d"%(N,k,h,T,M,L,L/M,len(str(lo))))
