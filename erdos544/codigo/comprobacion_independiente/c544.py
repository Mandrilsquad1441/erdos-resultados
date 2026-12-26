# Coordinator's independent check of the two #544 certificates (written without reading comprobar.py / verify2.c / verify_gadget.py).
# Parses the residue lists directly from the Spanish body, then checks (T1), (T2), (A) over all families and the trace list of X1.
import sys, re, itertools
body = open(sys.argv[1], encoding='utf-8').read()
N = 35; D = (1, 7, 11, 16)
def adj35(u, v): return ((u - v) % N) in {d % N for d in D} | {(-d) % N for d in D}
# --- parse certificate 1 table
sec = body[body.index('*Patrón $X_1$:*'):body.index('*Patrón $X_2$:*')]
rem1 = [int(x) for x in re.search(r'Y_1=C_\{35\}-\\\{([0-9,]+)\\\}', sec).group(1).split(',')]
phi1 = {}
for row in re.findall(r'^\|(.*)\|\s*$', sec, flags=re.M):
    cells = [c.strip() for c in row.split('|')]
    for i in range(0, len(cells) - 1, 2):
        m = re.fullmatch(r'\$([a-e]+)\$', cells[i])
        if m: phi1[m.group(1)] = [int(x) for x in cells[i + 1].split(',')]
sec2 = body[body.index('*Patrón $X_2$:*'):body.index('## 5.')]
rem2 = [int(x) for x in re.search(r'Y_2=C_\{35\}-\\\{([0-9,]+)\\\}', sec2).group(1).split(',')]
phi2 = {m.group(1): [int(x) for x in m.group(2).split(',')] for m in re.finditer(r'\\Phi_2\(([a-e]+)\)=\\\{([0-9,]+)\\\}', sec2)}
print('parsed: Y1 removes', rem1, '| traces', sorted(phi1), '\n        Y2 removes', rem2, '| traces', sorted(phi2))

def alpha(vs, A):
    """exact independence number of the subgraph induced on list vs; A = dict v -> set of neighbours"""
    vs = list(vs); idx = {v: i for i, v in enumerate(vs)}
    nb = [0] * len(vs)
    for v in vs:
        for w in A[v]:
            if w in idx: nb[idx[v]] |= 1 << idx[w]
    best = 0
    def rec(cand, size):
        nonlocal best
        if size + bin(cand).count('1') <= best: return
        if not cand: best = size; return
        # branch on the candidate of maximum degree inside cand
        c = cand; vmax = -1; dmax = -1
        while c:
            i = (c & -c).bit_length() - 1; c &= c - 1
            d = bin(nb[i] & cand).count('1')
            if d > dmax: dmax, vmax = d, i
        if dmax == 0: best = max(best, size + bin(cand).count('1')); return
        rec(cand & ~nb[vmax] & ~(1 << vmax), size + 1)   # take vmax
        rec(cand & ~(1 << vmax), size)                    # drop vmax
    rec((1 << len(vs)) - 1, 0)
    return best

A35 = {u: {v for v in range(N) if v != u and adj35(u, v)} for u in range(N)}
tri = any(adj35(a, b) and adj35(a, c) and adj35(b, c) for a, b, c in itertools.combinations(range(N), 3))
print('C35(1,7,11,16): triangle-free', not tri, ' alpha', alpha(range(N), A35))

def check(name, Xedges, Xverts, T, phi, rem, t=5, require_all_traces=False):
    AX = {v: set() for v in Xverts}
    for u, v in Xedges: AX[u].add(v); AX[v].add(u)
    indep = lambda S: all(w not in AX[u] for u in S for w in S)
    Y = [v for v in range(N) if v not in rem]
    ok = True
    if require_all_traces:
        allT = {''.join(S) for r in range(1, 6) for S in itertools.combinations(Xverts, r) if indep(S)}
        print(name, 'independent nonempty subsets of X:', len(allT), ' certificate lists', len(T), ' equal:', allT == set(T)); ok &= allT == set(T)
    for S in T:
        assert indep(S), S
        if not set(phi[S]) <= set(Y): print('  Phi(%s) not inside Y' % S); ok = False
        if any(adj35(u, v) for u, v in itertools.combinations(phi[S], 2)): print('  T1 fails', S); ok = False
    for S, S2 in itertools.combinations(T, 2):
        if not set(S) & set(S2) and set(phi[S]) & set(phi[S2]): print('  T2 fails', S, S2); ok = False
    gain = len(Y) - len(Xverts); slack = []
    for r in range(len(T) + 1):
        for F in itertools.combinations(T, r):
            U = set().union(*[set(S) for S in F]) if F else set()
            P = set().union(*[set(phi[S]) for S in F]) if F else set()
            aY = alpha([y for y in Y if y not in P], A35)
            aX = alpha([x for x in Xverts if x not in U], AX)
            slack.append(aX + t - aY)
            if aY > aX + t: ok = False
    print(name, '|Y| =', len(Y), ' gain', gain, ' families', len(slack), ' min slack', min(slack), ' families with slack 0:', slack.count(0), ' ->', 'OK' if ok and gain == 24 else 'FAIL')

X1E = [('a','c'),('c','b'),('b','d'),('d','a'),('a','e')]
check('X1', X1E, 'abcde', sorted(phi1), phi1, rem1, require_all_traces=True)
X2E = [(p, q) for p in 'ab' for q in 'cde']
check('X2', X2E, 'abcde', ['ab','cd','e','cde'], phi2, rem2)
