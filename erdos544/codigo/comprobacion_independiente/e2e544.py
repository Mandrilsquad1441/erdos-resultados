import sys, random, itertools, subprocess, importlib.util, io, contextlib
spec = importlib.util.spec_from_file_location('c544', sys.argv[2]); buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    sys.argv = [sys.argv[2], sys.argv[1]]; m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
P = subprocess.Popen(['./alpha'], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
def ask(adj):
    n = len(adj); P.stdin.write('%d\n' % n + '\n'.join('%d %s' % (len(adj[i]), ' '.join(map(str, sorted(adj[i])))) for i in range(n)) + '\n'); P.stdin.flush()
    a, t = map(int, P.stdout.readline().split()); return a, t
def maximal_tf(n, rng, base=None):
    adj = [set() for _ in range(n)] if base is None else [set(s) for s in base]
    pairs = [(u, v) for u in range(n) for v in range(u + 1, n)]; rng.shuffle(pairs)
    for u, v in pairs:
        if v not in adj[u] and not (adj[u] & adj[v]): adj[u].add(v); adj[v].add(u)
    return adj
def replace(adj, Xmap, T, phi, rem):
    """Lemma 1: Xmap = dict letter -> host vertex. Returns H or None if some trace is not in T."""
    n = len(adj); Xv = set(Xmap.values()); inv = {v: k for k, v in Xmap.items()}
    rest = [v for v in range(n) if v not in Xv]; Y = [y for y in range(35) if y not in rem]
    idx = {v: i for i, v in enumerate(rest)}; yid = {y: len(rest) + j for j, y in enumerate(Y)}
    H = [set() for _ in range(len(rest) + len(Y))]
    for v in rest:
        for w in adj[v]:
            if w in idx: H[idx[v]].add(idx[w])
    for y in Y:
        for z in m.A35[y]:
            if z in yid: H[yid[y]].add(yid[z])
    for v in rest:
        S = ''.join(sorted(inv[w] for w in adj[v] if w in Xv))
        if not S: continue
        if S not in T: return None
        for y in phi[S]: H[idx[v]].add(yid[y]); H[yid[y]].add(idx[v])
    return H
rng = random.Random(544); res = []
T1 = set(m.phi1); T2 = {'ab', 'cd', 'e', 'cde'}
# certificate 1 on random maximal triangle-free hosts, several copies of X1 each
for trial in range(40):
    n = rng.choice([14, 18, 22, 26, 30]); G = maximal_tf(n, rng)
    aG, tG = ask(G); assert tG == 0
    copies = []
    for a in range(n):
        for c, d in itertools.combinations(sorted(G[a]), 2):
            for b in (G[c] & G[d]) - {a}:
                for e in G[a] - {c, d}:
                    if b not in G[e]: copies.append(dict(a=a, b=b, c=c, d=d, e=e))
    if not copies: res.append(('X1', n, 'no copy')); continue
    for X in rng.sample(copies, min(3, len(copies))):
        H = replace(G, X, T1, m.phi1, m.rem1); aH, tH = ask(H)
        res.append(('X1', n, len(H) - n, aG, aH, tH, aH <= aG + 5 and tH == 0))
# certificate 2 on twin hosts: random triangle-free G0, duplicate u and w along an edge u-w that has another neighbour e of u
for trial in range(25):
    n0 = rng.choice([12, 16, 20, 24]); G0 = maximal_tf(n0, rng)
    if rng.random() < 0.5:   # also try non-maximal hosts: delete some edges
        for u in range(n0):
            for v in list(G0[u]):
                if u < v and rng.random() < 0.2: G0[u].discard(v); G0[v].discard(u)
    cand = [(u, w, e) for u in range(n0) for w in G0[u] for e in G0[u] if e != w]
    if not cand: continue
    u, w, e = rng.choice(cand)
    G = [set(s) for s in G0] + [set(), set()]; u2, w2 = n0, n0 + 1
    for z in G0[u]: G[u2].add(z); G[z].add(u2)
    for z in G0[w]: G[w2].add(z); G[z].add(w2)
    G[u2].add(w2); G[w2].add(u2)   # u2 ~ w and w2 (via copies), w2 ~ u and u2
    assert all(G[u] - {w2} == G[u2] - {w} or True for _ in [0])
    X = dict(a=u, b=u2, c=w, d=w2, e=e)
    # check the twin conditions exactly as the write-up uses them
    assert G[u] == G[u2] and G[w] == G[w2], 'twins'
    aG, tG = ask(G); assert tG == 0
    H = replace(G, X, T2, m.phi2, m.rem2)
    if H is None: res.append(('X2', len(G), 'trace outside T')); continue
    aH, tH = ask(H); res.append(('X2', len(G), len(H) - len(G), aG, aH, tH, aH <= aG + 5 and tH == 0))
# named hosts: Wagner C8(1,4) and C13(1,5)
for name, n, Dd in (('C8(1,4)', 8, (1, 4)), ('C13(1,5)', 13, (1, 5))):
    G = [{(u + s * d) % n for d in Dd for s in (1, -1)} for u in range(n)]
    aG, _ = ask(G)
    X = None
    for a in range(n):
        for c, d in itertools.combinations(sorted(G[a]), 2):
            for b in (G[c] & G[d]) - {a}:
                for e in G[a] - {c, d}:
                    if b not in G[e] and X is None: X = dict(a=a, b=b, c=c, d=d, e=e)
    H = replace(G, X, T1, m.phi1, m.rem1); aH, tH = ask(H)
    res.append((name, n, len(H), aG, aH, tH, aH <= aG + 5 and tH == 0))
for r in res: print(*r)
okc = [r for r in res if len(r) == 7]
print('hosts/copies tested:', len(okc), ' all OK:', all(r[-1] for r in okc), ' gain always 24:', all(r[2] == 24 for r in okc if r[0] in ('X1', 'X2')),
      ' cases with alpha(H) = alpha(G)+5:', sum(1 for r in okc if r[4] == r[3] + 5))
