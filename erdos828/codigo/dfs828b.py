# dfs828b.py -- second, independently organised exhaustive search for phi(n) | n+a, omega(n) <= R, a >= 1.
# Organisation (different from dfs828.py):
#  * n = h*s, where h = product of p^e over primes p | a with e >= 2 (finitely many choices), s squarefree, gcd(s,h)=1;
#  * the quotient k = (n+a)/phi(n) is fixed in an outer loop (2 <= k <= a+6);
#  * primes of s are chosen in increasing order with a lower bound (n/phi(n) < k) and an upper bound
#    (k <= (M/Phi)(p/(p-1))^t + a/(Phi (p-1)^t)); the last prime of s is solved linearly and the last two by
#    factoring (k*Phi-M)^2-type products.
import sys
from math import gcd, isqrt
LIMS = 10**7
_sv = bytearray([1]) * (LIMS + 1); _sv[0] = _sv[1] = 0
for _i in range(2, int(LIMS**0.5) + 1):
    if _sv[_i]: _sv[_i*_i::_i] = bytearray(len(range(_i*_i, LIMS + 1, _i)))
def mr(n):
    if n <= LIMS: return n >= 0 and _sv[n] == 1
    if n < 2: return False
    small = (2,3,5,7,11,13,17,19,23,29,31,37,41)
    for p in small:
        if n % p == 0: return n == p
    if n >= 3317044064679887385961981: raise ValueError("MR range")
    d = n - 1; s = 0
    while not d & 1: d >>= 1; s += 1
    for b in small:
        y = pow(b, d, n)
        if y in (1, n-1): continue
        for _ in range(s - 1):
            y = y * y % n
            if y == n - 1: break
        else:
            return False
    return True
def floyd_rho(n, c):
    x = y = 2; d = 1
    while d == 1:
        x = (x*x + c) % n; y = (y*y + c) % n; y = (y*y + c) % n
        d = gcd(abs(x - y), n)
    return d
def factorize(n):
    f = {}
    def rec(m):
        if m == 1: return
        if mr(m): f[m] = f.get(m, 0) + 1; return
        for q in (2, 3, 5, 7, 11, 13):
            if m % q == 0: f[q] = f.get(q,0)+1; rec(m // q); return
        c = 1
        while True:
            d = floyd_rho(m, c)
            if d != m: break
            c += 1
        rec(d); rec(m // d)
    rec(n)
    return f
def all_divisors(n):
    ds = [1]
    for p, e in factorize(n).items():
        ds = [d * p**i for d in ds for i in range(e + 1)]
    return ds
def totient(n):
    r = n; m = n; p = 2
    while p * p <= m:
        if m % p == 0:
            while m % p == 0: m //= p
            r -= r // p
        p += 1
    if m > 1: r -= r // m
    return r
class Run:
    def __init__(self, a, R):
        self.a = a; self.R = R; self.found = set()
        self.pa = [p for p in range(2, a + 1) if a % p == 0 and mr(p)]
    def hparts(self):
        # all h = prod p^e with p | a, e >= 2, p^(e-1) | a
        res = [(1, 1, [])]
        for p in self.pa:
            new = []
            for (h, ph, ps) in res:
                new.append((h, ph, ps))
                e = 2
                while self.a % p**(e-1) == 0:
                    new.append((h * p**e, ph * p**(e-1) * (p-1), ps + [p])); e += 1
            res = new
        return res
    def check(self, n, phin):
        if (n + self.a) % phin == 0: self.found.add(n)
    def main(self):
        for (h, ph, hp) in self.hparts():
            if len(hp) > self.R: continue
            forb = set(hp)
            for k in range(2, self.a + 7):
                for t in range(0, self.R - len(hp) + 1):
                    self.dfs(h, ph, 1, t, k, forb)
    def dfs(self, M, Phi, last, t, k, forb):
        a = self.a
        if a % gcd(M, Phi): return
        if t == 0:
            if M + a == k * Phi: self.found.add(M)
            return
        if k * Phi <= M: return            # need n/phi(n) < k, and n/phi(n) > M/Phi
        if t == 1: return self.last1(M, Phi, last, k, forb)
        if t == 2: return self.last2(M, Phi, last, k, forb)
        p = max(last + 1, (k * Phi) // (k * Phi - M) + 1)   # (M/Phi) p/(p-1) < k
        while True:
            # upper bound: k*Phi*(p-1)^t <= M*p^t + a
            if k * Phi * (p - 1)**t > M * p**t + a: break
            if p not in forb and mr(p):
                self.dfs(M * p, Phi * (p - 1), p, t - 1, k, forb)
            p += 1
    def last1(self, M, Phi, last, k, forb):
        # k*Phi*(q-1) = M*q + a  ->  q = (k*Phi + a)/(k*Phi - M)
        A = k * Phi - M; num = k * Phi + self.a
        if num % A == 0:
            q = num // A
            if q > last and q not in forb and mr(q) and M % q != 0: self.found.add(M * q)
    def last2(self, M, Phi, last, k, forb):
        A = k * Phi - M; B = k * Phi; D = B * (M + self.a) - M * self.a
        if D <= 0: return
        r = isqrt(D)
        hiP = (r + B) // A + 1
        if hiP - last < 4000:
            # few candidates for the smaller prime p: test them directly, d1 = A*p - B < sqrt(D)
            for p in range(last + 1, hiP + 1):
                d1 = A * p - B
                if d1 <= 0: continue
                if d1 * d1 >= D: break
                if D % d1: continue
                d2 = D // d1
                if (d2 + B) % A: continue
                q = (d2 + B) // A
                if q > p and p not in forb and q not in forb and mr(p) and mr(q):
                    self.found.add(M * p * q)
            return
        for d1 in all_divisors(D):
            if d1 > r or d1 * d1 == D: continue
            d2 = D // d1
            if (d1 + B) % A or (d2 + B) % A: continue
            p, q = (d1 + B) // A, (d2 + B) // A
            if last < p < q and p not in forb and q not in forb and mr(p) and mr(q):
                self.found.add(M * p * q)
if __name__ == "__main__":
    a0, a1, R = map(int, sys.argv[1:4])
    for a in range(a0, a1 + 1):
        X = Run(a, R); X.main()
        for n in X.found:
            assert (n + a) % totient(n) == 0 if n < 10**12 else True
        print("a=%d R=%d sols=%s" % (a, R, sorted(X.found))); sys.stdout.flush()
