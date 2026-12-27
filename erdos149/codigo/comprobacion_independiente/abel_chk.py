# Coordinator's independent check of Theorem D (#149), written without reading abel_gen.py / abel_ver.py.
# For each listed abelian group and every connection set made of 3 non-involution pairs {s,-s}
# (plus, for Z2xZ10, one involution), build the Cayley graph, strongly edge-colour it by DSATUR on the
# conflict graph, and check the colouring from the definition. Reports the largest number of colours used.
import itertools, sys
from math import comb
GROUPS = [((2, 8), 0), ((4, 4), 0), ((2, 2, 4), 0), ((2, 16), 0), ((4, 8), 0), ((2, 2, 8), 0), ((2, 4, 4), 0), ((2, 2, 2, 4), 0), ((2, 10), 1)]
def run(mods, ninv):
    els = list(itertools.product(*[range(m) for m in mods])); idx = {e: i for i, e in enumerate(els)}
    add = lambda a, b: tuple((x + y) % m for x, y, m in zip(a, b, mods))
    neg = lambda a: tuple((-x) % m for x, m in zip(a, mods))
    zero = tuple(0 for _ in mods)
    invol = [e for e in els if e != zero and add(e, e) == zero]
    pairs = sorted({min(e, neg(e)) for e in els if e != zero and add(e, e) != zero})
    tot, worst = 0, 0
    for P in itertools.combinations(pairs, 3):
        for I in (itertools.combinations(invol, ninv)):
            S = set(P) | {neg(p) for p in P} | set(I)
            D = len(S)
            edges = sorted({tuple(sorted((idx[x], idx[add(x, s)]))) for x in els for s in S})
            assert len(edges) == len(els) * D // 2
            nb = [set() for _ in els]
            for a, b in edges: nb[a].add(b); nb[b].add(a)
            close = [nb[v] | {v} for v in range(len(els))]
            inc = [[] for _ in els]
            for i, (a, b) in enumerate(edges): inc[a].append(i); inc[b].append(i)
            conf = []
            for i, (a, b) in enumerate(edges):
                c = set()
                for w in close[a] | close[b]: c.update(inc[w])
                c.discard(i); conf.append(c)
            m = len(edges); col = [-1] * m; satset = [set() for _ in range(m)]
            for _ in range(m):
                v = max((i for i in range(m) if col[i] < 0), key=lambda i: (len(satset[i]), len(conf[i])))
                c = 0
                while c in satset[v]: c += 1
                col[v] = c
                for f in conf[v]: satset[f].add(c)
            # check from the definition: two distinct edges of one colour share no vertex and no edge joins them
            for i in range(m):
                for j in range(i + 1, m):
                    if col[i] == col[j]:
                        (a, b), (c2, d) = edges[i], edges[j]
                        assert not ({a, b} & {c2, d}) and not any(y in nb[x] for x in (a, b) for y in (c2, d)), (mods, S)
            k = max(col) + 1; worst = max(worst, k); tot += 1
    return tot, worst, len(pairs), len(invol)
grand = 0
for mods, ninv in GROUPS:
    tot, worst, np_, ni = run(mods, ninv)
    exp = comb(np_, 3) * comb(ni, ninv)
    grand += tot
    print(f"Z{'xZ'.join(map(str, mods))}: graphs={tot} (expected {exp}) Delta={6 + ninv} max_colours={worst} bound={'45' if ninv == 0 else '60'}", flush=True)
print("TOTAL", grand)
