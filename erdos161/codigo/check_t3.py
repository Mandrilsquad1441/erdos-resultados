# Check of the n = t+3 theorem.  By complementation (y(R) = x([n] minus R)), a colouring x of the
# t-subsets of [n], n = t+3, corresponds to a colouring y of the triples, and the red t-subsets of the
# (t+1)-set [n] minus P (P a pair) are the complements of the red triples through P.
# Claim: A(n) := max_y min_P min(red_deg(P), blue_deg(P)) = floor((n-2)/2) - [n = 0 mod 4].
# Here: (1) halvings for n = 2 mod 4 built by the recursion of jartox11's Lemma 3 (and checked),
# (2) the constructions (ii) add-a-point + 1-factorization, (iii) delete-a-point, (iv) add-a-point +
# Walecki Hamiltonian decomposition, built exactly as in the proof, (3) the pair degrees checked,
# (4) for n <= 14 the t-uniform colouring rebuilt and min over (t+1)-sets recounted from scratch.
import random, sys
from itertools import combinations
random.seed(1613)

def pair_sums(n, y):
    s = {P: 0 for P in combinations(range(n), 2)}
    for R, v in y.items():
        a, b, c = R
        s[(a, b)] += v; s[(a, c)] += v; s[(b, c)] += v
    return s

def havel_hakimi(deg):
    deg = dict(deg); E = set()
    while True:
        vs = sorted((d, v) for v, d in deg.items() if d > 0)
        if not vs: return E
        d, v = vs[-1]; deg[v] = 0
        others = sorted(((deg[u], u) for u in deg if u != v and deg[u] > 0), reverse=True)
        if len(others) < d: raise SystemExit('not graphical')
        for du, u in others[:d]:
            deg[u] -= 1; E.add(tuple(sorted((u, v))))

def halving(n):
    # jartox11 (7whgfz), Lemma 3: recursive construction n -> n+4 of a colouring of the triples
    # of [n], n = 2 mod 4, with all pair sums 0.  Rebuilt here exactly as stated there.
    if n == 2: return {}
    m = n - 4; k = (m - 2) // 4
    y = halving(m)
    V = list(range(m))
    deg = {p: (2 * k + 1 if p < 2 * k else 2 * k) for p in V}
    G = havel_hakimi(deg)
    s = {e: (1 if e in G else -1) for e in combinations(V, 2)}
    sig = {p: sum(s[tuple(sorted((p, q)))] for q in V if q != p) for p in V}
    h = {p: (1 if p < m // 2 else -1) for p in V}
    N = {1: m, 2: m + 1, 3: m + 2, 4: m + 3}; c = {1: 1, 2: -1, 3: -1, 4: 1}
    x = dict(y)
    def put(T, v): x[tuple(sorted(T))] = v
    for (p, q) in combinations(V, 2):
        for j in (1, 2, 3, 4): put((p, q, N[j]), c[j] * s[(p, q)])
    for p in V:
        put((p, N[2], N[3]), sig[p]); put((p, N[1], N[4]), -sig[p])
        put((p, N[1], N[2]), h[p]); put((p, N[3], N[4]), h[p])
        put((p, N[1], N[3]), -h[p]); put((p, N[2], N[4]), -h[p])
    for j in (1, 2, 3, 4): put([N[i] for i in (1, 2, 3, 4) if i != j], c[j])
    assert len(x) == n * (n - 1) * (n - 2) // 6
    assert all(v == 0 for v in pair_sums(n, x).values()), 'Lemma 3 construction failed at n=%d' % n
    return x

def one_factorization(m):          # K_m, m even, points 0..m-1: m-1 perfect matchings
    F = []
    for r in range(m - 1):
        M = [(r % (m - 1), m - 1)]
        for i in range(1, m // 2):
            M.append(((r + i) % (m - 1), (r - i) % (m - 1)))
        F.append([tuple(sorted(e)) for e in M])
    return F

def walecki(m):                    # K_m, m odd: (m-1)/2 Hamiltonian cycles (edge sets)
    k = (m - 1) // 2; C = []
    for r in range(k):
        seq = [0]; # zig-zag on 1..m-1 (cyclic, 2k points), rotated by r
        path = []
        for i in range(2 * k):
            j = (i + 1) // 2 if i % 2 == 1 else -(i // 2)
            path.append((r + j) % (2 * k) + 1)
        seq += path
        edges = [tuple(sorted((seq[i], seq[(i + 1) % len(seq)]))) for i in range(len(seq))]
        C.append(edges)
    return C

H = {}
def build(n):
    if n % 4 == 2:
        if n not in H: H[n] = halving(n)
        return dict(H[n])
    if n % 4 == 3:                 # (ii) add point v = n-1 to the halving of [n-1]
        y = build(n - 1); v = n - 1
        F = one_factorization(n - 1)
        red = set(e for M in F[:(n - 3) // 2] for e in M)
        for e in combinations(range(n - 1), 2):
            y[(e[0], e[1], v)] = 1 if e in red else -1
        return y
    if n % 4 == 1:                 # (iii) delete point n from the halving of [n+1]
        y = build(n + 1)
        return {R: v for R, v in y.items() if n not in R}
    if n % 4 == 0:                 # (iv) add point v = n-1 to the construction on [n-1]
        y = build(n - 1); v = n - 1
        C = walecki(n - 1); j = (n - 4) // 4
        red = set(e for cyc in C[:j] for e in cyc)
        for e in combinations(range(n - 1), 2):
            y[(e[0], e[1], v)] = 1 if e in red else -1
        return y

def formula(n): return (n - 2) // 2 - (1 if n % 4 == 0 else 0)

ok = True
# sanity of the two decompositions
for m in range(4, 24, 2):
    F = one_factorization(m)
    ok &= sorted(e for M in F for e in M) == sorted(combinations(range(m), 2))
    ok &= all(sorted(x for e in M for x in e) == list(range(m)) for M in F)
for m in range(5, 24, 2):
    C = walecki(m)
    ok &= sorted(e for c in C for e in c) == sorted(combinations(range(m), 2))
    ok &= all(all(sum(1 for e in c if p in e) == 2 for p in range(m)) for c in C)
print('decompositions OK' if ok else 'DECOMPOSITION FAILURE')
for n in range(5, 30):
    t = n - 3
    y = build(n)
    assert len(y) == len(list(combinations(range(n), 3)))
    s = pair_sums(n, y)
    A = min(min((n - 2 + v) // 2, (n - 2 - v) // 2) for v in s.values())
    line = 't=%2d n=%2d A(construction)=%d formula=%d trivial=%d' % (t, n, A, formula(n), (n - 2) // 2)
    good = (A == formula(n))
    if n % 4 == 0:   # equality with trivial bound would need a 2-(n,3,(n-2)/2) design: r = (n-1)(n-2)/4
        good &= ((n - 1) * (n - 2)) % 4 != 0
    if n <= 14:      # rebuild the t-uniform colouring and recount over (t+1)-sets directly
        full = (1 << n) - 1
        red = set()
        for R, v in y.items():
            if v == 1: red.add(full ^ (1 << R[0] | 1 << R[1] | 1 << R[2]))
        mins = n
        for X in combinations(range(n), t + 1):
            mx = sum(1 << i for i in X)
            r = sum(1 for i in X if (mx ^ (1 << i)) in red)
            mins = min(mins, r, t + 1 - r)
        good &= (mins == A)
        line += ' direct_t-uniform_min=%d' % mins
    print(line, 'OK' if good else 'FAIL'); ok &= good
print('ALL OK' if ok else 'SOMETHING FAILED')
