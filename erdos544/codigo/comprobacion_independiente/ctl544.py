import sys, random, itertools, time, importlib.util, io, contextlib
spec = importlib.util.spec_from_file_location('c544', sys.argv[2])
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    sys.argv = [sys.argv[2], sys.argv[1]]; m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
# 1) alpha vs brute force on random subsets of C35
random.seed(7); bad = 0; t0 = time.time()
for _ in range(300):
    vs = random.sample(range(35), random.randint(10, 20))
    bf = max(len(S) for r in range(0, 10) for S in itertools.combinations(vs, r) if all(b not in m.A35[a] for a, b in itertools.combinations(S, 2))) if False else None
    # exhaustive over subsets via bitmask
    n = len(vs); nb = [sum(1 << j for j in range(n) if vs[j] in m.A35[vs[i]]) for i in range(n)]
    best = 0
    for mask in range(1 << n):
        if bin(mask).count('1') <= best: continue
        x = mask; okm = True
        while x:
            i = (x & -x).bit_length() - 1; x &= x - 1
            if nb[i] & mask: okm = False; break
        if okm: best = bin(mask).count('1')
    if best != m.alpha(vs, m.A35): bad += 1
print('alpha vs brute force on 300 random subgraphs of C35: mismatches', bad, '(%.1fs)' % (time.time() - t0))
t0 = time.time(); r = [m.alpha([v for v in range(35) if v not in (0,1,8,17,20,24)], m.A35) for _ in range(200)]; print('200 alpha(Y1) calls: %.3fs, value %d' % (time.time() - t0, r[0]))
# 2) corrupted certificates must fail: drop one element of one Phi(S)
X1E = [('a','c'),('c','b'),('b','d'),('d','a'),('a','e')]; X2E = [(p, q) for p in 'ab' for q in 'cde']
caught = 0; total = 0
for name, E, T, phi, rem in (('X1', X1E, sorted(m.phi1), m.phi1, m.rem1), ('X2', X2E, ['ab','cd','e','cde'], m.phi2, m.rem2)):
    c0 = 0; t0 = 0
    for S in T:
        for y in phi[S]:
            bad_phi = {k: [z for z in v if not (k == S and z == y)] for k, v in phi.items()}
            out = io.StringIO()
            with contextlib.redirect_stdout(out): m.check(name, E, 'abcde', T, bad_phi, rem)
            t0 += 1; c0 += 'FAIL' in out.getvalue()
    print(name, 'single-element deletions rejected: %d / %d' % (c0, t0)); caught += c0; total += t0
# 3) adding a vertex of Y to some Phi(S) breaking T1 must fail
out = io.StringIO(); bad_phi = dict(m.phi1); bad_phi['a'] = m.phi1['a'] + [4]
with contextlib.redirect_stdout(out): m.check('X1', X1E, 'abcde', sorted(m.phi1), bad_phi, m.rem1)
print('Phi1(a)+{4} (4 is adjacent to 3):', 'rejected' if 'FAIL' in out.getvalue() else 'ACCEPTED')
