#!/usr/bin/env python3
# Minimalidad y clausura por subgrafos (usa las funciones de censoA.py).
# Uso: python3 minimales.py g6_3.txt ... g6_7.txt   (ficheros con salida de geng -c n)
import sys, itertools
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import censoA as A

def comps(V, E):
    a = A.adjof(V, E); seen = set(); out = []
    for v in V:
        if v in seen: continue
        c = {v}; st = [v]
        while st:
            u = st.pop()
            for w in a[u]:
                if w not in c: c.add(w); st.append(w)
        seen |= c; out.append(c)
    return out

def cert_any(V, E):   # certificado (R1-R4 + bloques) de un grafo no necesariamente conexo
    return all(A.block_rule(B, False) for B in A.blocks(V, E))

def has_sub(nh, EH, ng, EG):   # H (nh vertices) subgrafo de G
    SG = set(EG) | set((b, a) for a, b in EG)
    for img in itertools.permutations(range(ng), nh):
        if all((img[a], img[b]) in SG for a, b in EH): return True
    return False

K4s = (5, [(0,1),(0,2),(0,3),(1,2),(1,3),(2,4),(3,4)])
fail = 0; opens = []
for f in sys.argv[1:]:
    for line in open(f):
        n, E = A.dec(line); V = list(range(n))
        if not A.eligible(V, E): continue
        c = cert_any(V, E)
        subs_ok = all(cert_any(V, [e for e in E if e != d]) for d in E)
        if c and not subs_ok: fail += 1
        if not c and len(A.blocks(V, E)) == 1:
            opens.append((n, line.strip(), E, subs_ok, A.tw_le2(V, E)))
print("certificados con algun G-e no certificado (debe ser 0):", fail)
for n, g, E, mn, tw in opens:
    if mn: print("MINIMAL n=%d %s e=%d %s K4*%s aristas=%s" % (n, g, len(E), "tw<=2" if tw else "tw=3", "⊂" if has_sub(K4s[0], K4s[1], n, E) else "⊄", ' '.join("%d%d" % ab for ab in E)))
for nn in (5, 6, 7):
    L = [o for o in opens if o[0] == nn]
    print("n=%d: 2-conexos no certificados=%d, minimales=%d, con tw<=2=%d, minimales con tw<=2=%d, que no contienen K4*=%d" % (
        nn, len(L), sum(o[3] for o in L), sum(o[4] for o in L), sum(o[3] and o[4] for o in L), sum(not has_sub(5, K4s[1], nn, o[2]) for o in L)))
print("TW2:", ' '.join(o[1] for o in opens if o[4]))
