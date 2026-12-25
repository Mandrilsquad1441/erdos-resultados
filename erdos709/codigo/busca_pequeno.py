#!/usr/bin/env python3
# Busca la realizacion con modulos pequenos de una configuracion deficiente usando el TCR generalizado
# (modulos m_i = T + h*delta_i no necesariamente coprimos).  Uso: python3 -I busca_pequeno.py config.txt hmax salida.txt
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
def tcr_general(rs,ms):
    x=0; m=1
    for r,mi in zip(rs,ms):
        g=gcd(m,mi)
        if (r-x)%g: return None
        t=((r-x)//g*pow(m//g,-1,mi//g))%(mi//g)
        x+=m*t; m=m//g*mi
    return x,m
k,pares=lee(sys.argv[1]); hmax=int(sys.argv[2]); mejor=None
dmin=min(d for b,d in pares)
for h in range(1,hmax+1):
    for T in range(-h*dmin+2, 600*h):
        mods=[T+h*d for b,d in pares]
        if mejor and max(mods)>=mejor[0]: break
        res=tcr_general([(-h*b)%m for (b,d),m in zip(pares,mods)],mods)
        if res is None: continue
        X,P=res; X+=P
        lo=max(X+h*b-m for (b,d),m in zip(pares,mods)); hi=min(X+h*b+k*m for (b,d),m in zip(pares,mods)); L=hi-lo-1; M=max(mods)
        if L>k*M:
            mejor=(M,h,T,lo,L,mods); break
M,h,T,lo,L,mods=mejor
with open(sys.argv[3],'w') as f:
    f.write("# Certificado Erdos 709 (modulos pequenos): bloque = enteros a+1, ..., a+L\n")
    f.write("k=%d\nh=%d\nT=%d\na=%d\nL=%d\nM=%d\nA=%s\n"%(k,h,T,lo,L,M," ".join(map(str,sorted(mods)))))
print("k=%d n=%d h=%d T=%d M=%d L=%d L/M=%.5f a=%d"%(k,len(mods),h,T,M,L,L/M,lo))
