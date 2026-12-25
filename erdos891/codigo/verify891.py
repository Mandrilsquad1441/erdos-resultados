# verify891.py -- Program V (Python 3 standard library only), independent checks.
# (a) literal definition for k=2,3,4,5: omega by trial division, all n <= NMAX.
# (b) maximality of every bad interval listed for k=8,9,10: omega(lo-1) >= k+1 and
#     omega(hi+P_k) >= k+1 by trial division, and the first interval is [1, P_{k+1}-P_k].
# (c) random centres R = p_1^a_1...p_k^a_k in [1e15,1e30] for k=5..10: find right and left
#     witnesses with |d| <= P_k/2 and omega >= k+1, using only trial division up to 2000
#     and a cofactor test (no residue tricks, no candidate lemma: all d with at least k-1
#     of the first k primes dividing d are tried in increasing order).
import sys, random
def _primes(n):
    f = bytearray([1])*(n+1); f[0] = f[1] = 0
    for i in range(2, int(n**0.5)+1):
        if f[i]: f[i*i::i] = bytearray(len(f[i*i::i]))
    return [i for i in range(n+1) if f[i]]
PR = _primes(1000000)
def omega(n):
    c = 0
    for p in PR:
        if p*p > n: break
        if n % p == 0:
            c += 1
            while n % p == 0: n //= p
    if n > 1:
        if n > PR[-1]**2: raise ValueError("too large for full factorisation")
        c += 1
    return c
def bad_literal(k, nmax):
    P = 1
    for p in PR[:k]: P *= p
    om = [0]*(nmax+P+1)
    for m in range(1, nmax+P+1): om[m] = omega(m)
    bad = []
    for n in range(1, nmax+1):
        if all(om[m] <= k for m in range(n, n+P)): bad.append(n)
    return bad
def intervals(lst):
    out = []
    for x in lst:
        if out and out[-1][1] == x-1: out[-1][1] = x
        else: out.append([x, x])
    return out
def read_bad(fn):
    iv = []
    for line in open(fn):
        if line.startswith('BAD'):
            _, a, b = line.split(); iv.append([int(a), int(b)])
    return iv
def omega_lb(V, B=2000):
    """certified lower bound for omega(V): distinct primes <= B found, +1 if cofactor > 1"""
    c = 0
    for p in PR:
        if p > B: break
        if V % p == 0:
            c += 1
            while V % p == 0: V //= p
    return c + (1 if V > 1 else 0)
def main():
    random.seed(891)
    # (a)
    for k, nmax in ((2, 6000), (3, 10000), (4, 60000), (5, 300000)):
        lit = intervals(bad_literal(k, nmax))
        fn = sys.argv[1] % k  # dense output file pattern
        dense = [iv for iv in read_bad(fn) if iv[0] <= nmax]
        dense = [[a, min(b, nmax)] for a, b in dense]
        print('(a) k=%d literal bad intervals up to %d: %s ; matches dense output: %s' % (k, nmax, len(lit), lit == dense))
    # (b)
    for k, fn in ((8, sys.argv[2]), (9, sys.argv[3]), (10, sys.argv[4])):
        P = 1
        for p in PR[:k]: P *= p
        Pn = P*PR[k]
        iv = read_bad(fn)
        ok = iv[0] == [1, Pn-P]
        for a, b in iv:
            if a > 1: ok &= omega(a-1) >= k+1
            ok &= omega(b+P) >= k+1
        tot = sum(b-a+1 for a, b in iv)
        print('(b) k=%d: %d intervals, total %d, last %d, first=[1,P_{k+1}-P_k]: %s, all endpoints maximal: %s' % (k, len(iv), tot, iv[-1][1], iv[0] == [1, Pn-P], ok))
    # (c)
    X = 10**30
    for k, nsamp in ((5, 3000), (6, 3000), (7, 3000), (8, 3000), (9, 3000), (10, 3000)):
        ps = PR[:k]; P = 1
        for p in ps: P *= p
        # candidates: d <= P/2 with at least k-1 of the first k primes dividing d
        cs = set()
        for q in ps:
            b = P//q
            for d in range(b, P//2+1, b):
                if sum(1 for p in ps if d % p == 0) >= k-1: cs.add(d)
        cs = sorted(cs)
        good = 0
        for _ in range(nsamp):
            R = 0
            while R < 10**15:
                R = P; order = ps[:]; random.shuffle(order)
                for p in order:
                    emax = 0
                    while R*p**(emax+1) <= X: emax += 1
                    R *= p**random.randint(0, emax)
            r = next((d for d in cs if omega_lb(R+d) >= k+1), None)
            l = next((d for d in cs if omega_lb(R-d) >= k+1), None)
            if r is not None and l is not None: good += 1
        print('(c) k=%d: %d random centres in [1e15,1e30], both witnesses found for %d' % (k, nsamp, good))
main()
