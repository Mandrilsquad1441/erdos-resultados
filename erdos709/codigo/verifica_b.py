#!/usr/bin/env python3
# Verificador B (escrito aparte): trabaja con posiciones relativas 0..L-1 dentro del bloque.
# Modo normal: residuos.  Modo --literal: recorre TODOS los enteros del bloque y prueba x % m == 0 (solo para L pequeno).
# Ademas calcula un emparejamiento maximo (caminos aumentantes) y comprueba el control: quitando un modulo cualquiera SI hay representantes.
import sys
args=[x for x in sys.argv[1:] if not x.startswith('--')]; literal='--literal' in sys.argv
campos=dict(l.rstrip('\n').split('=',1) for l in open(args[0]) if '=' in l and not l.startswith('#'))
inicio=int(campos['a'])+1; L=int(campos['L']); mods=sorted(int(t) for t in campos['A'].split()); n=len(mods)
if mods[-1]!=int(campos['M']) or mods[0]<2 or any(mods[i]==mods[i+1] for i in range(n-1)): raise SystemExit("A mal formado")
vec=[[] for _ in mods]
if literal:
    x=inicio
    for pos in range(L):
        for i in range(n):
            if x % mods[i]==0: vec[i].append(pos)
        x+=1
else:
    for i,m in enumerate(mods):
        pos=(-inicio)%m
        while pos<L:
            vec[i].append(pos); pos+=m
def emparejamiento(indices):
    due={}
    def intenta(i,vistos):
        for p in vec[i]:
            if p in vistos: continue
            vistos.add(p)
            if p not in due or intenta(due[p],vistos):
                due[p]=i; return True
        return False
    return sum(1 for i in indices if intenta(i,set()))
total=emparejamiento(range(n))
puntos=len(set(p for v in vec for p in v))
print("modo=%s n=%d L=%d M=%d puntos=%d emparejamiento maximo=%d"%("literal" if literal else "residuos",n,L,mods[-1],puntos,total))
if total>=n: raise SystemExit("FALLO: hay representantes distintos")
ctrl=all(emparejamiento([i for i in range(n) if i!=j])==n-1 for j in range(n)) if n<=200 else None
print("control (quitando un modulo cualquiera hay representantes):",ctrl)
print("OK")
