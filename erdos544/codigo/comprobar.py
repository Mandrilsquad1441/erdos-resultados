#!/usr/bin/env python3
"""Erdos #544: standalone check of the two replacement certificates behind
R(3,k+5) - R(3,k) >= 24.  Standard library only; run: python3 comprobar.py
Base graph: the circulant C35(1,7,11,16) (the unique (3,9;35)-graph).
Y = C35 minus the listed vertices (29 vertices).  Pattern X on 5 vertices.
A trace is a nonempty independent subset of X; Phi maps each admissible trace
to a subset of V(Y).  Checked from the definitions:
 (T0) Y triangle-free, |Y| - |X| = 24
 (T1) every Phi(S) is an independent set of Y
 (T2) Phi(S) and Phi(S') are disjoint whenever S and S' are disjoint
 (A)  for EVERY family F of admissible traces:
        alpha(Y - union of Phi(S), S in F) <= alpha(X - union of S, S in F) + 5
"""
from itertools import combinations
N, DIST, T = 35, (1, 7, 11, 16), 5
STEPS = {d % N for d in DIST} | {(-d) % N for d in DIST}

def alpha(vertices, adj):
    """independence number of the subgraph induced on 'vertices' (brute-force recursion)"""
    memo = {}
    def a(s):
        if not s:
            return 0
        if s in memo:
            return memo[s]
        v = min(s)
        rest = s - {v}
        best = max(a(rest), 1 + a(rest - adj[v]))
        memo[s] = best
        return best
    return a(frozenset(vertices))

def check(name, xedges, deleted, phi, admissible_note):
    X = sorted({u for e in xedges for u in e})
    xadj = {u: frozenset(v for e in xedges for v in e if u in e and v != u) for u in X}
    Y = [v for v in range(N) if v not in deleted]
    yadj = {u: frozenset(v for v in Y if (u - v) % N in STEPS) for u in Y}
    assert all(not (yadj[u] & yadj[v]) for u in Y for v in yadj[u]), "Y has a triangle"
    assert all(not (xadj[u] & xadj[v]) for u in X for v in xadj[u]), "X has a triangle"
    assert len(Y) - len(X) == 24
    traces = list(phi)
    for S in traces:
        assert S and all(v not in xadj[u] for u, v in combinations(S, 2)), ("trace not independent", S)
        P = phi[S]
        assert P <= set(Y), ("Phi outside Y", S)
        assert all(v not in yadj[u] for u, v in combinations(P, 2)), ("T1", S)
    for S, S2 in combinations(traces, 2):
        if not (set(S) & set(S2)):
            assert not (phi[S] & phi[S2]), ("T2", S, S2)
    worst = None
    for k in range(len(traces) + 1):
        for fam in combinations(traces, k):
            U = set().union(*[set(S) for S in fam]) if fam else set()
            Z = set().union(*[phi[S] for S in fam]) if fam else set()
            lhs = alpha([y for y in Y if y not in Z], yadj)
            rhs = alpha([x for x in X if x not in U], xadj) + T
            assert lhs <= rhs, ("A fails", fam, lhs, rhs)
            worst = rhs - lhs if worst is None else min(worst, rhs - lhs)
    print("%s: OK  |X|=%d alpha(X)=%d  |Y|=%d alpha(Y)=%d  gain=%d  %d traces (%s), %d families, min slack %d"
          % (name, len(X), alpha(X, xadj), len(Y), alpha(Y, yadj), len(Y) - len(X),
             len(traces), admissible_note, 2 ** len(traces), worst))

# Pattern X1: 4-cycle a-c-b-d-a plus a pendant e at a.  All 11 traces are admissible.
a, c, b, d, e = "a", "c", "b", "d", "e"
X1 = [(a, c), (c, b), (b, d), (d, a), (a, e)]
PHI1 = {
    (a,): {3, 12, 18, 26, 30},
    (c,): {2, 6, 10, 16, 28, 33},
    (b,): {4, 9, 13, 21},
    (d,): {5, 23, 25, 27, 31},
    (e,): {7, 11, 19},
    (a, b): {3, 9, 12, 26, 30, 32, 34},
    (c, d): {2, 10, 23, 25, 28, 31, 33},
    (c, e): {2, 6, 10, 16, 19, 28, 33},
    (b, e): {4, 7, 9, 13, 19, 21},
    (d, e): {5, 19, 23, 25, 27, 31},
    (c, d, e): {2, 10, 19, 23, 25, 28, 31, 33},
}
# Pattern X2: K_{2,3} with parts {a,b}, {c,d,e}, used only when N(a)=N(b) and N(c)=N(d) in the host,
# so the only possible traces are {a,b}, {c,d}, {e}, {c,d,e}.
X2 = [(a, c), (a, d), (a, e), (b, c), (b, d), (b, e)]
PHI2 = {
    (a, b): {6, 12, 16, 20, 24, 29, 33},
    (c, d): {1, 9, 13, 18, 21, 26, 30},
    (e,): {4, 10, 14, 22, 27, 31},
    (c, d, e): {1, 4, 9, 13, 18, 21, 26, 30},
}
def export_v2(xedges, deleted, phi, restricted):
    """print the certificate in the plain format read by verify2.c (vertices of Y relabelled 0..28
    in increasing residue order, X vertices a,b,c,d,e -> bits 0..4)"""
    order = ["a", "b", "c", "d", "e"]; bit = {x: i for i, x in enumerate(order)}
    Y = [v for v in range(N) if v not in deleted]; lab = {v: i for i, v in enumerate(Y)}
    xa = [0] * 5
    for u, v in xedges:
        xa[bit[u]] |= 1 << bit[v]; xa[bit[v]] |= 1 << bit[u]
    ya = [sum(1 << lab[w] for w in Y if (u - w) % N in STEPS) for u in Y]
    print(5, T, len(Y), 1 if restricted else 0)
    print(" ".join(map(str, xa)))
    print(" ".join("%x" % z for z in ya))
    print(len(phi))
    for S, P in phi.items():
        print(sum(1 << bit[x] for x in S), "%x" % sum(1 << lab[v] for v in P))

if __name__ == "__main__":
    import sys
    if len(sys.argv) > 2 and sys.argv[1] == "--grafo":
        # check a graph given as adjacency rows (line i = neighbours of vertex i)
        rows = [list(map(int, l.split())) for l in open(sys.argv[2]).read().strip().split("\n")]
        n = len(rows); adj = {u: frozenset(rows[u]) for u in range(n)}
        assert all(u in adj[v] for u in range(n) for v in adj[u]) and all(u not in adj[u] for u in range(n))
        tri = any(adj[u] & adj[v] for u in range(n) for v in adj[u])
        print("%s: n=%d triangles=%s alpha=%d" % (sys.argv[2], n, tri, alpha(range(n), adj)))
        sys.exit(0)
    if len(sys.argv) > 3 and sys.argv[1] == "--json":
        # confirm that a JSON certificate (Y relabelled by 'keep') is the same as the lists above
        import json
        J = json.load(open(sys.argv[3])); keep = J["keep"]
        bit = "acbde" if sys.argv[2] == "X1" else "abcde"   # vertex order used in the JSON files
        phi, dele = (PHI1, {0, 1, 8, 17, 20, 24}) if sys.argv[2] == "X1" else (PHI2, {0, 2, 3, 5, 8, 19})
        assert set(J["deleted"]) == dele and len(keep) == 29
        got = {tuple(bit[i] for i in range(5) if S >> i & 1): {keep[int(c, 36)] for c in P} for S, P in J["Phi"]}
        assert got == {k: set(v) for k, v in phi.items()}, "JSON differs from the lists"
        print(sys.argv[3], "= certificate", sys.argv[2], "of the text")
        sys.exit(0)
    if len(sys.argv) > 1 and sys.argv[1] == "--v2":
        if sys.argv[2] == "X1": export_v2(X1, {0, 1, 8, 17, 20, 24}, PHI1, False)
        else: export_v2(X2, {0, 2, 3, 5, 8, 19}, PHI2, True)
        sys.exit(0)
    # completeness of the X1 trace list: all nonempty independent subsets of X1
    xs = [a, b, c, d, e]; E1 = {frozenset(p) for p in X1}
    ind = [tuple(sorted(s)) for k in range(1, 6) for s in combinations(xs, k)
           if all(frozenset(p) not in E1 for p in combinations(s, 2))]
    assert sorted(ind) == sorted(tuple(sorted(S)) for S in PHI1), "X1 trace list incomplete"
    check("X1 (C4 + pendant)", X1, {0, 1, 8, 17, 20, 24}, {k: set(v) for k, v in PHI1.items()}, "all")
    check("X2 (twin K_{2,3})", X2, {0, 2, 3, 5, 8, 19}, {k: set(v) for k, v in PHI2.items()}, "twin-restricted")
