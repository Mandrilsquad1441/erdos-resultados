#!/usr/bin/env python3
# Comprobacion "simbolica" del lema 1 para configuraciones grandes, sin construir X:
#  (1) los modulos m_i = T + h*delta_i no comparten ningun primo <= Delta (criba: se comprueba que ningun primo p <= Delta
#      divide a dos modulos; un primo comun mayor es imposible porque dividiria a h*(delta_i-delta_j));
#  (2) con x_{i,j} = X + h*beta_i + j*m_i, cuenta los puntos x_{i,j}-X que caen en (a-X, b-X), j cualquiera.
# Uso: python3 -I comprueba_simbolico.py config.txt q
import sys
k=None; pares=[]
for ln in open(sys.argv[1]):
    ln=ln.split('#')[0].strip()
    if not ln: continue
    if ln.startswith('k='): k=int(ln[2:]); continue
    b,d=ln.split(); pares.append((int(b),int(d)))
q=int(sys.argv[2]); N=len(pares)
ds=[d for b,d in pares]; Delta=max(ds)-min(ds)
primos=[p for p in range(2,Delta+1) if all(p%r for r in range(2,int(p**0.5)+1))]
h=1
for p in primos: h*=p
T=1+q*h
mods=[T+h*d for b,d in pares]
assert min(mods)>=2 and len(set(mods))==N
malos=0
for p in primos:
    if sum(1 for m in mods if m%p==0)>=2: malos+=1
rel=[(h*b,m) for (b,d),m in zip(pares,mods)]          # x_{i,0}-X y modulo
lo=max(r-m for r,m in rel); hi=min(r+k*m for r,m in rel)  # a-X, b-X
puntos=set(); porm=[]
for r,m in rel:
    j0=-((r-lo)//m)            # menor j con r+j*m > lo  (salvo igualdad)
    c=0; j=j0-2
    while r+j*m<hi:
        if r+j*m>lo: puntos.add(r+j*m); c+=1
        j+=1
    porm.append(c)
L=hi-lo-1; M=max(mods)
print("N=%d k=%d q=%d primos<=Delta que dividen a dos modulos: %d ; L/M=%.6f ; L>k*M: %s ; multiplos por modulo min=%d max=%d ; puntos=%d ; deficiente=%s"%(N,k,q,malos,L/M,L>k*M,min(porm),max(porm),len(puntos),len(puntos)<N))
