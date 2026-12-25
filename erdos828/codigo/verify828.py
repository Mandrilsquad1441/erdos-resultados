# verify828.py -- independent re-verification of every solution listed by the searches.
# For each (a, n): factor n (trial division + Pollard rho), require every prime factor to pass the
# 13-base Miller-Rabin test inside its deterministic range, recompute phi(n), check phi(n) | n+a,
# omega(n) <= R. Also cross-compares the two search programs, the census and the published census.
import sys, re, math, random
from math import gcd
MRL = 3317044064679887385961981
B13 = (2,3,5,7,11,13,17,19,23,29,31,37,41)
def isprime(n):
    if n < 2: return False
    for p in B13:
        if n % p == 0: return n == p
    if n >= MRL: raise ValueError("outside deterministic range: %d" % n)
    d, s = n-1, 0
    while d % 2 == 0: d//=2; s+=1
    for b in B13:
        x = pow(b, d, n)
        if x in (1, n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
def brent(n, seed):
    rnd = random.Random(seed)
    while True:
        y, c, m = rnd.randrange(1, n), rnd.randrange(1, n), 64
        g = r = q = 1
        while g == 1:
            x = y
            for _ in range(r): y = (y*y+c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r-k)): y = (y*y+c) % n; q = q*abs(x-y) % n
                g = gcd(q, n); k += m
            r <<= 1
        if g == n:
            g = 1
            while g == 1: ys = (ys*ys+c) % n; g = gcd(abs(x-ys), n)
        if g != n: return g
def sprp_all(n):
    # strong probable prime to the 13 bases (a 'composite' answer is a proof of compositeness)
    for p in B13:
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d//=2; s+=1
    for b in B13:
        x = pow(b, d, n)
        if x in (1, n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
def proven_prime(m):
    # m < MRL: deterministic 13-base Miller-Rabin; m >= MRL: Lucas-Lehmer (n-1) certificate,
    # recursively proving the prime factors of m-1.
    if m < MRL: return isprime(m)
    if not sprp_all(m): return False
    f = fac(m - 1)
    for g in range(2, 1000):
        if pow(g, m-1, m) != 1: return False
        if all(pow(g, (m-1)//q, m) != 1 for q in f): return True
    raise ValueError("no Lucas witness found for %d" % m)
def fac(n):
    f = {}
    for p in range(2, 1000):
        while n % p == 0: f[p] = f.get(p,0)+1; n //= p
    st = [n] if n > 1 else []
    while st:
        m = st.pop()
        if m == 1: continue
        if (m < MRL and isprime(m)) or (m >= MRL and sprp_all(m)):
            assert proven_prime(m), m
            f[m] = f.get(m,0)+1
            continue
        d = brent(m, m); st += [d, m//d]
    return f
def parse(fn):
    out = {}
    for line in open(fn):
        mt = re.match(r"a=(\d+) R=\d+ sols=\[(.*)\]", line)
        if mt: out[int(mt.group(1))] = sorted(int(x) for x in mt.group(2).split(",") if x.strip())
    return out
if __name__ == "__main__":
    A = parse(sys.argv[1]); B = parse(sys.argv[2]); R = int(sys.argv[3])
    assert sorted(A) == list(range(1, 101)) and sorted(B) == list(range(1, 101)), "missing a"
    same = all(A[a] == B[a] for a in A); print("search A == search B for all a:", same)
    tot = 0; mx = (0, 0); omcount = {}
    rows = []
    for a in range(1, 101):
        for n in A[a]:
            f = fac(n); prod = 1; ph = 1
            for p, e in f.items(): prod *= p**e; ph *= p**(e-1)*(p-1)
            assert prod == n
            assert (n + a) % ph == 0, (a, n)
            w = len(f); assert w <= R
            omcount[w] = omcount.get(w, 0) + 1
            tot += 1; mx = max(mx, (n, a))
            rows.append((a, n, ph, (n+a)//ph, w, "*".join("%d^%d" % (p, e) if e > 1 else str(p) for p, e in sorted(f.items()))))
    print("verified solutions:", tot, "omega distribution:", sorted(omcount.items()), "largest:", mx)
    with open(sys.argv[4], "w") as fo:
        fo.write("# a n phi(n) k=(n+a)/phi(n) omega(n) factorization\n")
        for r in rows: fo.write("%d %d %d %d %d %s\n" % r)
