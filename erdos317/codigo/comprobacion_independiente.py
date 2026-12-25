# coordinator's own check for #317 (written without reading the lane's programs beyond their output format).
# (1) every witness (pos/neg lists in the A, C, E outputs) gives exactly B(n) = |sum pos L/k - sum neg L/k|;
# (2) lower bound from local congruences only: for q = p^{v_p(L)}, N mod q lies in the set R_q of signed
#     subset sums of L/k (p | k) mod q.  A CRT tree search lists every N in [1, B(n)] obeying all of them;
#     if the only one is B(n), the witness is optimal.
import sys, re, csv, time
from math import gcd
datos = sys.argv[1]; nmin, nmax = int(sys.argv[2]), int(sys.argv[3])
B = {int(r['n']): int(r['B(n)']) for r in csv.DictReader(open(f'{datos}/tabla_B.csv'))}
wit = {}
for f in ['A_4_120.txt', 'C_49_142.txt', 'E_143_172.txt']:
    for l in open(f'{datos}/{f}'):
        m = re.match(r'n=(\d+) B=(\d+) .*pos=([\d,]*) neg=([\d,]*)', l)
        if m:
            n = int(m.group(1)); pos = [int(x) for x in m.group(3).split(',') if x]; neg = [int(x) for x in m.group(4).split(',') if x]
            wit.setdefault(n, []).append((int(m.group(2)), pos, neg))
def lcm_upto(n):
    L = 1
    for k in range(1, n + 1): L = L * k // gcd(L, k)
    return L
def primes(n): return [p for p in range(2, n + 1) if all(p % d for d in range(2, int(p**.5) + 1))]
for n in range(nmin, nmax + 1):
    t0 = time.time(); L = lcm_upto(n); X = B[n]
    wok = []
    for b, pos, neg in wit.get(n, []):
        ok = len(set(pos) | set(neg)) == len(pos) + len(neg) and all(1 <= k <= n for k in pos + neg)
        N = sum(L // k for k in pos) - sum(L // k for k in neg)
        wok.append(ok and abs(N) == X == b)
    conds = []
    for p in primes(n):
        q = p
        while q * p <= n: q *= p
        bits = 1  # bitset of reachable residues mod q
        mask = (1 << q) - 1
        for k in range(p, n + 1, p):
            t = (L // k) % q
            if t == 0: continue
            up = ((bits << t) | (bits >> (q - t))) & mask
            dn = ((bits >> t) | (bits << (q - t))) & mask
            bits = bits | up | dn
        R = frozenset(i for i in range(q) if bits >> i & 1)
        if len(R) < q: conds.append((len(R) / q, q, R))
    conds.sort(key=lambda c: c[0])
    found = []
    nodes = [0]
    def rec(i, r, M):
        nodes[0] += 1
        if M > X:
            if 1 <= r <= X and all(r % q in R for _, q, R in conds[i:]): found.append(r)
            return
        if i == len(conds):
            N = r if r > 0 else M
            while N <= X: found.append(N); N += M
            return
        _, q, R = conds[i]
        inv = pow(M, -1, q)
        for s in R:
            rec(i + 1, r + M * (((s - r) * inv) % q), M * q)
    rec(0, 0, 1)
    found.sort()
    status = 'EXACT' if found == [X] and wok and any(wok) else 'CHECK'
    print(f'n={n} B={X} witnesses={len(wok)} ok={sum(wok)} conditions={len(conds)} listed={found[:3]}{"..." if len(found)>3 else ""} nodes={nodes[0]} {status} [{time.time()-t0:.1f}s]', flush=True)
