# Independent check of the Erdos #932 witnesses (Claude Opus 5.5), from the definition only.
# p is good if at least two integers n with p < n < q (q = next prime) have every prime factor < g = q - p.
# For each listed p: (1) p and q are proved prime: deterministic Miller-Rabin with the first 13 prime
# bases below psi_13 = 3317044064679887385961981 (Sorenson-Webster), above it a Pocklington proof
# built here from my own factorisation of N-1 (Pollard-Brent); the lane's certificates are not used.
# (2) every m with p < m < q is shown composite (a small factor or a Fermat base-2 witness).
# (3) the n with P+(n) < g are counted by trial division with all primes < g (exact).
import sys, math, random
random.seed(932)
PSI13 = 3317044064679887385961981
B13 = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41]
def mr(n, bases):
    if n < 2: return False
    for b in B13:
        if n % b == 0: return n == b
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in bases:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
SMALL = [q for q in range(2, 100000) if all(q % r for r in range(2, int(q ** .5) + 1))]
def brent(n):
    if n % 2 == 0: return 2
    while True:
        y, c, m = random.randrange(1, n), random.randrange(1, n), 256
        g, r, q = 1, 1, 1
        while g == 1:
            x = y
            for _ in range(r): y = (y * y + c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r - k)): y = (y * y + c) % n; q = q * abs(x - y) % n
                g = math.gcd(q, n); k += m
            r *= 2
        if g == n:
            while True:
                ys = (ys * ys + c) % n; g = math.gcd(abs(x - ys), n)
                if g > 1: break
        if g != n: return g
def factor(n, out):
    for q in SMALL:
        while n % q == 0: out.append(q); n //= q
        if q * q > n: break
    stack = [n] if n > 1 else []
    while stack:
        m = stack.pop()
        if m == 1: continue
        if is_proved_prime(m): out.append(m); continue
        f = brent(m); stack += [f, m // f]
    return out
PROOFS = {'mr13': 0, 'pocklington': 0}
def is_proved_prime(n):
    if n < PSI13: return mr(n, B13)
    if not mr(n, B13 + [43, 47, 53]): return False
    fs = sorted(set(factor(n - 1, [])))   # every factor proved prime recursively
    for q in fs:
        for a in range(2, 200):
            if pow(a, n - 1, n) != 1: return False
            if math.gcd(pow(a, (n - 1) // q, n) - 1, n) == 1: break
        else: raise RuntimeError('no Pocklington base for %d' % n)
    return True                            # F = N-1 completely factored, so Pocklington/Lucas proves N prime
def proved_prime(n):
    ok = is_proved_prime(n)
    if ok: PROOFS['mr13' if n < PSI13 else 'pocklington'] += 1
    return ok
def composite(m):
    for q in SMALL[:200]:
        if m % q == 0: return m != q
    return pow(2, m - 1, m) != 1           # Fermat witness: proves m composite
def smooth_count(p, q, g):
    ps = [r for r in SMALL if r < g]; cnt = []
    for n in range(p + 1, q):
        r = n
        for pr in ps:
            if r % pr == 0:
                while r % pr == 0: r //= pr
                if r == 1: break
        if r == 1: cnt.append(n)
    return cnt
W = {}
for line in open(sys.argv[1]):
    if not line.startswith('W '): continue
    kv = dict(t.split('=', 1) for t in line.split()[1:] if '=' in t)
    p, q, g, c = int(kv['p']), int(kv['q']), int(kv['g']), int(kv['count'])
    if p in W: assert W[p] == (q, g, c), p
    W[p] = (q, g, c)
bad = 0; dec = {}
for p in sorted(W):
    q, g, c = W[p]
    if q - p != g or not proved_prime(p) or not proved_prime(q) or not all(composite(m) for m in range(p + 1, q)):
        bad += 1; print('FAIL primes/gap', p); continue
    ns = smooth_count(p, q, g)
    if len(ns) < 2 or len(ns) != c: bad += 1; print('FAIL count', p, len(ns), c); continue
    k = len(str(p)) - 1; dec.setdefault(k, []).append(p)
print(f'{len(W)} distinct p; good and matching the lane\'s q, g and count: {len(W) - bad}; failures: {bad}')
print('primality proofs:', PROOFS)
print('above 1.01e14:', sum(1 for p in W if p > 101 * 10 ** 12), '; smallest of them:', min(p for p in W if p > 101 * 10 ** 12))
for k in sorted(dec): print(f'  decade 10^{k}: {len(dec[k]):3d} found, smallest {min(dec[k])}')
print('largest p:', max(W))
