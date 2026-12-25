#!/usr/bin/env python3
# Programa A (Erdos #568): censo de grafos conexos de orden n por criterios publicados
# de linealidad Ramsey en tamano.  Entrada: graph6 por stdin (p.ej. geng -c n).
# Uso: geng -c n | python3 -I censoA.py n
import sys, itertools
from math import factorial

def dec(g6):
    s = g6.strip(); n = ord(s[0]) - 63; bits = []
    for c in s[1:]:
        v = ord(c) - 63
        bits += [(v >> i) & 1 for i in range(5, -1, -1)]
    E = []; k = 0
    for j in range(1, n):
        for i in range(j):
            if bits[k]: E.append((i, j))
            k += 1
    return n, E

def adjof(V, E):
    a = {v: set() for v in V}
    for x, y in E: a[x].add(y); a[y].add(x)
    return a

def eligible(V, E):            # m_2 <= 2: todo subgrafo con v>=3 tiene e <= 2v-3
    V = list(V)
    for k in range(3, len(V) + 1):
        for S in itertools.combinations(V, k):
            S = set(S)
            if sum(1 for a, b in E if a in S and b in S) > 2 * k - 3: return False
    return True

def blocks(V, E):              # bloques por DFS con lowpoint (Hopcroft-Tarjan), listas de aristas
    a = adjof(V, E); num = {}; low = {}; st = []; out = []; cnt = [0]
    def dfs(u, p):
        cnt[0] += 1; num[u] = low[u] = cnt[0]
        for w in a[u]:
            if w == p: continue
            if w not in num:
                st.append((u, w)); dfs(w, u); low[u] = min(low[u], low[w])
                if low[w] >= num[u]:
                    comp = []
                    while True:
                        e = st.pop(); comp.append(e)
                        if e == (u, w): break
                    out.append(comp)
            elif num[w] < num[u]:
                st.append((u, w)); low[u] = min(low[u], num[w])
    for v in V:
        if v not in num: dfs(v, None)
    return out

def acyclic(V, E):
    p = {v: v for v in V}
    def f(x):
        while p[x] != x: p[x] = p[p[x]]; x = p[x]
        return x
    for x, y in E:
        rx, ry = f(x), f(y)
        if rx == ry: return False
        p[rx] = ry
    return True

def rule_apex(V, E):
    return any(acyclic([u for u in V if u != x], [e for e in E if x not in e]) for x in V)

def rule_k4sub(V, E):
    n = len(V)
    if n < 6 or len(E) != n + 2: return False
    a = adjof(V, E)
    if sorted(len(a[v]) for v in V) != [2] * (n - 4) + [3] * 4: return False
    seen = {}
    for b in V:
        if len(a[b]) != 3: continue
        for w in a[b]:
            prev, cur = b, w
            while len(a[cur]) == 2:
                nx = [x for x in a[cur] if x != prev][0]; prev, cur = cur, nx
            if cur == b: return False
            key = (min(b, cur), max(b, cur)); seen[key] = seen.get(key, 0) + 1
    return len(seen) == 6 and all(c == 2 for c in seen.values())

def rule_bip2(V, E):           # bipartito con un lado de grado maximo <= 2 (grafo conexo)
    a = adjof(V, E); col = {}
    v0 = next(iter(V)); col[v0] = 0; st = [v0]
    while st:
        u = st.pop()
        for w in a[u]:
            if w not in col: col[w] = 1 - col[u]; st.append(w)
            elif col[w] == col[u]: return False
    return any(all(len(a[v]) <= 2 for v in V if col[v] == c) for c in (0, 1))

def dist(V, E, x, y):
    a = adjof(V, E); d = {x: 0}; q = [x]
    for u in q:
        for w in a[u]:
            if w not in d: d[w] = d[u] + 1; q.append(w)
    return d.get(y)

def rule_path(V, E):           # BSS Cor. 2: B = B0 + camino de longitud r >= d_{B0}(x,y)+3, B0 certificado
    a = adjof(V, E)
    for s in V:
        if len(a[s]) != 2: continue
        # camino suspendido maximal que contiene a s
        inner = [s]; ends = []
        for w in a[s]:
            prev, cur = s, w
            while len(a[cur]) == 2 and cur != s:
                inner.append(cur); nx = [x for x in a[cur] if x != prev][0]; prev, cur = cur, nx
            ends.append(cur)
        inner = set(inner)
        x, y = ends
        if x == y or x in inner or y in inner: continue
        r = len(inner) + 1
        V0 = [v for v in V if v not in inner]; E0 = [e for e in E if e[0] not in inner and e[1] not in inner]
        d = dist(V0, E0, x, y)
        if d is None or r < d + 3: continue
        if certified(V0, E0, True): return True
    return False

def block_rule(E, use_path):
    V = sorted(set(v for e in E for v in e))
    if len(E) <= len(V) + 1: return 'R1'
    if rule_apex(V, E): return 'R2'
    if rule_k4sub(V, E): return 'R3'
    if rule_bip2(V, E): return 'R4'
    if use_path and rule_path(V, E): return 'R5'
    return None

def certified(V, E, use_path):
    return all(block_rule(B, use_path) for B in blocks(V, E))

def tw_le2(V, E):              # sin menor K4: reducir grados <=2 (serie-paralelo)
    a = adjof(V, E); ch = True
    while ch:
        ch = False
        for v in list(a):
            if len(a[v]) <= 2:
                nb = list(a[v])
                for w in nb: a[w].discard(v)
                if len(nb) == 2: a[nb[0]].add(nb[1]); a[nb[1]].add(nb[0])
                del a[v]; ch = True
    return not a

def aut(n, E):
    S = set(E); c = 0
    for p in itertools.permutations(range(n)):
        if all((min(p[a], p[b]), max(p[a], p[b])) in S for a, b in E): c += 1
    return c

def main():
    n = int(sys.argv[1]); tot = el = 0; lab = {'con': 0, 'eleg': 0, 'open': 0, 'open2c': 0, 'open2c_tw2': 0}
    openl = []; r5extra = 0; rules = {}
    for line in sys.stdin:
        nn, E = dec(line); assert nn == n; V = list(range(n))
        orb = factorial(n) // aut(n, E)
        tot += 1; lab['con'] += orb
        if not eligible(V, E): continue
        el += 1; lab['eleg'] += orb
        bl = blocks(V, E)
        c4 = all(block_rule(B, False) for B in bl)
        c5 = all(block_rule(B, True) for B in bl)
        if c5 and not c4: r5extra += 1
        if len(bl) == 1 and c4: rules[block_rule(bl[0], False)] = rules.get(block_rule(bl[0], False), 0) + 1
        if c4: continue
        lab['open'] += orb
        two = (len(bl) == 1)
        tw = tw_le2(V, E)
        if two: lab['open2c'] += orb
        if two and tw: lab['open2c_tw2'] += orb
        deg = sorted(sum(1 for e in E if v in e) for v in V)
        tri = sum(1 for a, b, c in itertools.combinations(V, 3) if (a, b) in set(E) and (a, c) in set(E) and (b, c) in set(E))
        openl.append((line.strip(), len(E), two, tw, deg, tri, orb, E))
    print("n=%d conexos=%d elegibles=%d no_certificados=%d (de ellos 2-conexos=%d, 2-conexos con tw<=2: %d); R5 certifica algo que R1-R4 no: %d"
          % (n, tot, el, len(openl), sum(1 for o in openl if o[2]), sum(1 for o in openl if o[2] and o[3]), r5extra))
    print("etiquetados:", lab)
    print("2-conexos elegibles certificados, por regla:", sorted(rules.items()))
    sig = {}
    for g, e, two, tw, deg, tri, orb, E in openl:
        if two:
            k = (e, ''.join(map(str, deg)), tri, int(tw)); sig[k] = sig.get(k, 0) + orb
            print("ABIERTO2C", g, "e=%d" % e, "grados=" + ''.join(map(str, deg)), "tri=%d" % tri, "tw<=2" if tw else "tw=3", "aristas=" + ' '.join("%d%d" % ab for ab in E))
    for k in sorted(sig): print("FIRMA", k[0], k[1], k[2], k[3], sig[k])
if __name__ == "__main__":
    main()
