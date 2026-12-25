#!/usr/bin/env python3
# Erdos #665, n=32. Programa A. Tras la reduccion del texto (lema 3), existe un PBD propio sobre 32 puntos con
# todos los bloques >=5 si y solo si existe un cuadrado latino L de orden 5 y, para cada simbolo i, una particion
# de las 20 celdas de simbolo != i en cinco 4-conjuntos con filas, columnas y simbolos distintos, de modo que ningun
# par de celdas aparezca en dos 4-conjuntos. Basta recorrer los cuadrados latinos reducidos (56) porque la condicion
# es invariante por permutar filas, columnas y simbolos.
import itertools, sys
sys.setrecursionlimit(10000)
N=int(sys.argv[1]) if len(sys.argv)>1 else 5
# 0) aritmetica de la reduccion: tipos de particion de 25 en partes 4,5,6 y combinaciones de 7 con 300 pares
M=N*N
tipos=[(a,b,c) for a in range(M) for b in range(M) for c in range(M) if (N-1)*a+N*b+(N+1)*c==M]
pares={t:(N-1)*(N-2)//2*t[0]+N*(N-1)//2*t[1]+(N+1)*N//2*t[2] for t in tipos}
combos=[cmb for cmb in itertools.combinations_with_replacement(tipos,N+2) if sum(pares[t] for t in cmb)==M*(M-1)//2]
print('tipos de particion de N^2 en partes {N-1,N,N+1} (numero de partes de cada tamano):',tipos,'pares:',pares)
print('combinaciones de particiones compatibles con el numero de pares:',combos)
# 1) cuadrados latinos reducidos de orden 5
def reducidos():
    res=[]
    rows=[tuple(range(N))]
    def rec(r):
        if r==N: res.append([list(x) for x in rows]); return
        for p in itertools.permutations(range(N)):
            if p[0]!=r: continue
            if all(p[c]!=rows[k][c] for k in range(r) for c in range(N)):
                rows.append(p); rec(r+1); rows.pop()
    rec(1); return res
LS=reducidos(); print('cuadrados latinos reducidos de orden %d:'%N,len(LS))
total=0; maxdepth_global=0
for idx,L in enumerate(LS):
    cells=[(r,c) for r in range(N) for c in range(N)]
    sym={(r,c):L[r][c] for r,c in cells}
    cid={x:i for i,x in enumerate(cells)}
    def ok4(S): return len({x[0] for x in S})==N-1 and len({x[1] for x in S})==N-1 and len({sym[x] for x in S})==N-1
    cand={i:[] for i in range(N)}
    for S in itertools.combinations(cells,N-1):
        if ok4(S):
            i=(set(range(N))-{sym[x] for x in S}).pop()
            ids=tuple(cid[x] for x in S)
            pm=0
            for a,b in itertools.combinations(ids,2): pm|=1<<(a*M+b)
            cand[i].append((ids,pm))
    bycell={i:{x:[] for x in range(M)} for i in range(N)}
    for i in range(N):
        for ids,pm in cand[i]:
            bycell[i][ids[0]].append((ids,pm))   # indexado por la celda menor
    sols=0; best=[0]
    def rec(i,covered,usedpairs,depth):
        global sols
        if depth>best[0]: best[0]=depth
        if i==N: sols+=1; return
        target=[x for x in range(M) if sym[cells[x]]!=i]
        first=next((x for x in target if not covered>>x&1),None)
        if first is None: rec(i+1,0,usedpairs,depth); return
        for ids,pm in bycell[i][first]:
            if pm&usedpairs: continue
            m=0
            for x in ids: m|=1<<x
            if m&covered: continue
            rec(i,covered|m,usedpairs|pm,depth+1)
    rec(0,0,0,0)
    total+=sols; maxdepth_global=max(maxdepth_global,best[0])
    print('L#%d candidatos por simbolo=%s soluciones=%d (max conjuntos colocados=%d de %d)'%(idx,[len(cand[i]) for i in range(N)],sols,best[0],N*N)); sys.stdout.flush()
print('TOTAL soluciones:',total,' max colocados:',maxdepth_global)
