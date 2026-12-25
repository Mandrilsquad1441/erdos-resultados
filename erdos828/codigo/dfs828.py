# dfs828.py -- complete list of n with phi(n) | n+a and omega(n) = r, for fixed a >= 1.
# Exhaustive depth-first search over increasing prime supports (see writeup for the bounds).
import sys, math, random
from math import gcd, isqrt
MR_LIMIT = 3317044064679887385961981  # Sorenson-Webster: first 13 prime bases deterministic below this
SMALLP = [2,3,5,7,11,13,17,19,23,29,31,37,41]
def is_prime(n):
    if n < 2: return False
    for p in SMALLP:
        if n % p == 0: return n == p
    assert n < MR_LIMIT, n
    d, s = n-1, 0
    while d % 2 == 0: d//=2; s+=1
    for b in SMALLP:
        x = pow(b, d, n)
        if x == 1 or x == n-1: continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
def rho(n):
    if n % 2 == 0: return 2
    rnd = random.Random(n)
    while True:
        y, c, m = rnd.randrange(1,n), rnd.randrange(1,n), 128
        g = r = q = 1
        while g == 1:
            x = y
            for _ in range(r): y = (y*y + c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r-k)):
                    y = (y*y + c) % n; q = q*abs(x-y) % n
                g = gcd(q, n); k += m
            r *= 2
        if g == n:
            g = 1
            while g == 1:
                ys = (ys*ys + c) % n; g = gcd(abs(x-ys), n)
        if g != n: return g
def factor(n, out):
    if n == 1: return
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        while n % p == 0: out[p] = out.get(p,0)+1; n//=p
    if n == 1: return
    if is_prime(n): out[n] = out.get(n,0)+1; return
    d = rho(n); factor(d, out); factor(n//d, out)
def divisors_below(n, bound):
    f = {}; factor(n, f)
    ds = [1]
    for p, e in f.items():
        ds = [d*p**i for d in ds for i in range(e+1) if d*p**i < bound]
    # check factorisation
    prod = 1
    for p, e in f.items(): prod *= p**e
    assert prod == n
    return ds
def phi_of(fac):
    r = 1
    for p, e in fac: r *= p**(e-1)*(p-1)
    return r
def vp(a, p):
    c = 0
    while a % p == 0: a//=p; c+=1
    return c
class Search:
    def __init__(self, a):
        self.a = a; self.sols = set(); self.nodes = 0; self.factored = 0; self.maxD = 0
        self.apr = [p for p in range(2, a+1) if a % p == 0 and is_prime(p)]
    def record(self, fac):
        n = 1
        for p, e in fac: n *= p**e
        ph = phi_of(fac)
        if (n + self.a) % ph == 0: self.sols.add(n)
    def exps(self, p):
        # allowed exponents: p^(e-1) | a
        e = 1; out = [1]
        while self.a % p**e == 0: e += 1; out.append(e)
        return out
    def ok_prefix(self, M, Phi):
        return self.a % gcd(M, Phi) == 0
    def pmax(self, M, Phi, t):
        a = self.a; kmin = M//Phi + 1
        # largest integer p>=2 with kmin*Phi*(p-1)^t <= M*p^t + a ; F decreasing
        def ok(p): return kmin*Phi*(p-1)**t <= M*p**t + a
        if not ok(2): return 1
        lo, hi = 2, 4
        while ok(hi): lo, hi = hi, hi*2
        while hi - lo > 1:
            mid = (lo+hi)//2
            if ok(mid): lo = mid
            else: hi = mid
        return lo
    def run(self, r):
        self.go([], 1, 1, 1, r)
    def go(self, fac, M, Phi, pl, t):
        self.nodes += 1
        if not self.ok_prefix(M, Phi): return
        if t == 0: self.record(fac); return
        if t == 1: self.one(fac, M, Phi, pl); return
        if t == 2: self.two(fac, M, Phi, pl); return
        P = self.pmax(M, Phi, t)
        p = pl + 1
        while p <= P:
            if is_prime(p):
                for e in self.exps(p):
                    self.go(fac+[(p,e)], M*p**e, Phi*p**(e-1)*(p-1), p, t-1)
            p += 1
    def one(self, fac, M, Phi, pl):
        a = self.a
        # exponent 1: q = (k Phi + a)/(k Phi - M), k >= kmin, q >= pl+1
        kmin = M//Phi + 1
        kmax = (a + (pl+1)*M)//(Phi*pl) if pl >= 1 else None
        k = kmin
        while k <= kmax:
            num, den = k*Phi + a, k*Phi - M
            if den > 0 and num % den == 0:
                q = num//den
                if q > pl and M % q != 0 and is_prime(q): self.record(fac+[(q,1)])
            k += 1
        # exponent >= 2: q | a
        for q in self.apr:
            if q > pl:
                for e in self.exps(q)[1:]: self.record(fac+[(q,e)])
    def two(self, fac, M, Phi, pl):
        a = self.a
        kmin = M//Phi + 1
        # k <= (M/Phi)((pl+1)/pl)^2 + a/(Phi pl^2)
        kmax = (M*(pl+1)**2 + a)//(Phi*pl*pl)
        for k in range(kmin, kmax+1):
            A = k*Phi - M; B = k*Phi; D = k*Phi*(M+a) - M*a
            if A <= 0 or D <= 0: continue
            self.factored += 1; self.maxD = max(self.maxD, D)
            s = isqrt(D)
            for d1 in divisors_below(D, s+1):
                if d1*d1 >= D: continue
                if (d1 + B) % A: continue
                d2 = D//d1
                if (d2 + B) % A: continue
                p = (d1+B)//A; q = (d2+B)//A
                if p > pl and q > p and is_prime(p) and is_prime(q):
                    self.record(fac+[(p,1),(q,1)])
        # cases with an exponent >= 2 among the last two primes (such primes divide a)
        for p in self.apr:
            if p > pl:
                for e in self.exps(p)[1:]:
                    M2, P2 = M*p**e, Phi*p**(e-1)*(p-1)
                    if self.ok_prefix(M2, P2):
                        self.one(fac+[(p,e)], M2, P2, p)      # p smaller, q > p any exponent
                        self.one_lower(fac, [(p,e)], M2, P2, pl, p)  # other prime in (pl, p)
    def one_lower(self, fac, extra, M2, P2, pl, cap):
        # single remaining prime q with exponent 1, pl < q < cap
        a = self.a
        for q in range(pl+1, cap):
            if is_prime(q):
                self.record(fac+[(q,1)]+extra)
                for e in self.exps(q)[1:]: self.record(fac+[(q,e)]+extra)
def solve(a, R):
    allsol = {}
    stats = []
    for r in range(0, R+1):
        S = Search(a); S.run(r)
        for n in S.sols: allsol[n] = r
        stats.append((r, len(S.sols), S.nodes, S.factored, S.maxD))
    return allsol, stats
if __name__ == "__main__":
    a0, a1, R = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
    for a in range(a0, a1+1):
        sols, stats = solve(a, R)
        print("a=%d R=%d sols=%s" % (a, R, sorted(sols)))
        print("  stats", stats)
        sys.stdout.flush()
