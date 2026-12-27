#!/usr/bin/env python3
# Generador (solo biblioteca estandar).  Uso:  python3 busca_dos_rectas.py p^k [t_objetivo] [prefijo_salida]
#   ejemplos:  python3 busca_dos_rectas.py 19^1 12      python3 busca_dos_rectas.py 5^2 16 datos/q25
# q = p^k impar.  GF(q): los elementos son los enteros 0..q-1 leidos en base p como polinomios en x modulo el primer
# polinomio monico irreducible de grado k en orden lexicografico de (c_0,...,c_{k-1}) (se imprime); para k=1 son los enteros mod p.
# Con prefijo_salida escribe  prefijo_borrados.txt  (puntos borrados, coordenadas en esa representacion; los dos primeros son p1,p2)
# y  prefijo_aristas.txt  (aristas de ER(q)-S con los vertices renumerados 0..N-1).
# Busca conjuntos S = {p1,p2} u (p1^perp \ E1) u (p2^perp \ E2) de puntos de ER(q) tales que
# ER(q) - S tiene grado minimo >= q-1, con |S| = q+2+t lo mayor posible (|E1|+|E2| lo menor posible).
# Para cada clase de pares (p1,p2) de puntos no absolutos (tipo de cada punto e invariante (p1.p2)^2/(N(p1)N(p2)))
# hace una busqueda exacta por ramificacion: mientras algun vertice fuera de S tenga demasiados vecinos en S,
# hay que excluir de S uno de esos vecinos; se prueban todas las opciones hasta el tamano permitido.
import sys
sys.setrecursionlimit(100000)
# GF(p^k) tables: elements 0..q-1 as base-p digit vectors (polynomial basis); irreducible monic polynomial found by brute force
import itertools
def make(p,k):
    q=p**k
    if k==1:
        add=[[(a+b)%p for b in range(q)] for a in range(q)]; mul=[[(a*b)%p for b in range(q)] for a in range(q)]
        return q,add,mul,None
    def digs(a): return [(a//p**i)%p for i in range(k)]
    def undig(d): return sum(d[i]*p**i for i in range(k))
    def polymulmod(a,b,f):
        r=[0]*(2*k-1)
        for i,x in enumerate(a):
            for j,y in enumerate(b): r[i+j]=(r[i+j]+x*y)%p
        for i in range(2*k-2,k-1,-1):
            c=r[i]
            if c:
                for j in range(k): r[i-k+j]=(r[i-k+j]-c*f[j])%p
                r[i]=0
        return r[:k]
    for f in itertools.product(range(p),repeat=k):   # x^k + f[k-1]x^(k-1)+...+f[0]
        # irreducible iff x generates a field: test that the multiplicative order structure has no zero divisors
        ok=True
        mul=[[undig(polymulmod(digs(a),digs(b),f)) for b in range(q)] for a in range(q)]
        for a in range(1,q):
            if any(mul[a][b]==0 for b in range(1,q)): ok=False; break
        if ok:
            add=[[undig([(x+y)%p for x,y in zip(digs(a),digs(b))]) for b in range(q)] for a in range(q)]
            return q,add,mul,f

p_, k_ = int(sys.argv[1].split('^')[0]), int(sys.argv[1].split('^')[1])
q, ADD, MUL, POLI = make(p_, k_)
print('GF(%d): %s' % (q, 'enteros mod %d' % p_ if POLI is None else 'x^%d + ' % k_ + ' + '.join('%d x^%d' % (POLI[j], j) for j in range(k_ - 1, -1, -1)) + '  (mod %d)' % p_))
INV=[0]+[next(b for b in range(1,q) if MUL[a][b]==1) for a in range(1,q)]
t_obj = int(sys.argv[2]) if len(sys.argv) > 2 else None
salida = sys.argv[3] if len(sys.argv) > 3 else None
def dot(x, y): return ADD[ADD[MUL[x[0]][y[0]]][MUL[x[1]][y[1]]]][MUL[x[2]][y[2]]]
P = [(1, a, b) for a in range(q) for b in range(q)] + [(0, 1, b) for b in range(q)] + [(0, 0, 1)]
n = len(P)
polar = [[j for j in range(n) if dot(P[i], P[j]) == 0] for i in range(n)]
absol = [dot(p, p) == 0 for p in P]
ABS = [i for i in range(n) if absol[i]]
ext = [(not absol[i]) and any(absol[j] for j in polar[i]) for i in range(n)]
def tipo(i): return 'a' if absol[i] else ('e' if ext[i] else 'i')

def busca(p1, p2, emax):
    """devuelve E (conjunto excluido) de tamano minimo <= emax, o None"""
    rectas = (set(polar[p1]) | set(polar[p2])) - {p1, p2}
    base = rectas | {p1, p2}
    cap = {x: (len(polar[x]) - (1 if absol[x] else 0)) - (q - 1) for x in range(n)}   # vecinos que x puede perder
    nb = {x: [u for u in polar[x] if u != x and u in base] for x in set(ABS) | base}
    # un vertice fuera de las dos rectas y no absoluto pierde como mucho 2 vecinos: nunca falla
    fuera_abs = [x for x in ABS if x not in base]
    def violado(E):
        for x in fuera_abs:
            v = [u for u in nb[x] if u not in E]
            if len(v) > cap[x]: return x, v
        for x in E:
            v = [u for u in nb[x] if u not in E]
            if len(v) > cap[x]: return x, v
        return None
    for B in range(0, emax + 1):
        visto = set()
        def dfs(E):
            if E in visto: return None
            visto.add(E)
            r = violado(E)
            if r is None: return E
            if len(E) >= B: return None
            x, v = r
            # cota: cada punto excluido nuevo arregla como mucho 2 puntos absolutos exteriores a las rectas
            mal = sum(1 for a in fuera_abs if len([u for u in nb[a] if u not in E]) > cap[a])
            if (mal + 1) // 2 > B - len(E): return None
            for u in v:
                if u in (p1, p2): continue
                s = dfs(E | frozenset([u]))
                if s is not None: return s
            return None
        s = dfs(frozenset())
        if s is not None: return s
    return None

def valido(S):
    Ss = set(S)
    return all(sum(1 for u in polar[v] if u != v and u not in Ss) >= q - 1 for v in range(n) if v not in Ss)

mejor = None
reps = {}
for i in range(n):
    if not absol[i] and tipo(i) not in reps: reps[tipo(i)] = i
for p1 in reps.values():
    clases = set()
    for p2 in range(n):
        if p2 == p1 or absol[p2]: continue
        dd=dot(P[p1],P[p2]); I = MUL[MUL[dd][dd]][INV[MUL[dot(P[p1], P[p1])][dot(P[p2], P[p2])]]]
        if (tipo(p2), I) in clases: continue
        clases.add((tipo(p2), I))
        tam = len((set(polar[p1]) | set(polar[p2])) | {p1, p2})          # |S| con E vacio
        emax = tam - (q + 2 + t_obj) if t_obj is not None else (tam - (mejor[0] + 1) if mejor else tam - (q + 3))
        if emax < 0: continue
        E = busca(p1, p2, emax)
        if E is None: continue
        S = [p1, p2] + sorted(((set(polar[p1]) | set(polar[p2])) - {p1, p2}) - E)
        assert valido(S)
        t = len(S) - q - 2
        print("tipos %s%s  I=%d  p1=%s p2=%s  |S|=%d  t=%d  ->  R(C4,K_{1,%d}) >= %d" % (tipo(p1), tipo(p2), I, P[p1], P[p2], len(S), t, q * (q - 1) - t, q * q - t), flush=True)
        if mejor is None or len(S) > mejor[0]: mejor = (len(S), S)
if mejor:
    print("MEJOR q=%d |S|=%d t=%d" % (q, mejor[0], mejor[0] - q - 2))
    if salida:
        open(salida + "_borrados.txt", "w").write("".join("%d %d %d\n" % P[v] for v in mejor[1]))
        Ss = set(mejor[1]); num = {}
        for v in range(n):
            if v not in Ss: num[v] = len(num)
        with open(salida + "_aristas.txt", "w") as fo:
            for v in range(n):
                if v in Ss: continue
                for u in polar[v]:
                    if u > v and u not in Ss: fo.write("%d %d\n" % (num[v], num[u]))
else:
    print("q=%d: ninguna estructura de dos rectas%s" % (q, "" if t_obj is None else " con t=%d" % t_obj))
