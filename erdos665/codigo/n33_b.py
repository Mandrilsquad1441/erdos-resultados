#!/usr/bin/env python3
# Erdos #665, n=33, programa B (independiente del A; condicion mas debil).
# Busca TODAS las familias de emparejamientos perfectos de K_8 que cubren exactamente una vez cada par de
# aristas disjuntas (210 pares; cada emparejamiento cubre 6, luego harian falta 35) y que contienen el
# emparejamiento {01,23,45,67}. No exige que la familia se reparta en cinco 1-factorizaciones.
import itertools, sys
V=int(sys.argv[1]) if len(sys.argv)>1 else 8   # V=6 sirve de control positivo (alli la familia de los 15 emparejamientos es solucion)
edges=list(itertools.combinations(range(V),2)); eid={e:i for i,e in enumerate(edges)}
def pms(rest):
    if not rest: yield []; return
    a=rest[0]
    for b in rest[1:]:
        r=[x for x in rest if x!=a and x!=b]
        for m in pms(r): yield [(a,b)]+m
PM=[tuple(sorted(eid[e] for e in m)) for m in pms(list(range(V)))]
NPM=len(PM); NE=len(edges)
dis=[(i,j) for i in range(NE) for j in range(i+1,NE) if not set(edges[i])&set(edges[j])]
pidx={p:k for k,p in enumerate(dis)}; ND=len(dis)
mask=[sum(1<<pidx[p] for p in itertools.combinations(m,2)) for m in PM]
bypair=[[k for k in range(NPM) if mask[k]>>p&1] for p in range(ND)]
FULL=(1<<ND)-1
m0=PM.index(tuple(sorted(eid[e] for e in [(2*i,2*i+1) for i in range(V//2)])))
sols=0; best=1; nodes=0
def rec(cov,depth):
    global sols,best,nodes
    nodes+=1
    if depth>best: best=depth
    if cov==FULL: sols+=1; return
    # par sin cubrir con menos candidatos
    bp=None; bc=None
    x=~cov&FULL
    cnt=0
    while x and cnt<12:
        p=(x&-x).bit_length()-1; x&=x-1; cnt+=1
        c=[k for k in bypair[p] if not mask[k]&cov]
        if bc is None or len(c)<len(bc): bc=c; bp=p
        if not c: return
    for k in bc: rec(cov|mask[k],depth+1)
rec(mask[m0],1)
print('V=%d emparejamientos=%d pares de aristas disjuntas=%d nodos=%d'%(V,NPM,ND,nodes))
print('familias que cubren cada par exactamente una vez (con el emparejamiento fijo): %d; mayor familia parcial explorada: %d de %d'%(sols,best,ND//(V//2*(V//2-1)//2)))
print('NO EXISTE' if sols==0 else 'EXISTE una cobertura exacta: falta comprobar el reparto en 1-factorizaciones')
