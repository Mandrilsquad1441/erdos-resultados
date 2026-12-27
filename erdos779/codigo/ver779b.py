# Verifier B for Erdos #779 witness records "n j k" (written separately from verifier A).
# Proves p = Q*k+1 and N = P+p prime, Q = first j primes multiplied, P = first n primes multiplied,
# via: every prime factor of x is 1 mod F (Pocklington), x <= 2F^3, 6 | F, gcd(F, R) = 1,
# R = 2Fs + r with 0 <= r < 2F, and (s == 0 or r^2 - 8s is not a perfect square).
import sys
from math import gcd, isqrt

def first_primes(count):
    out = []
    c = 2
    while len(out) < count:
        if all(c % q for q in out if q * q <= c):
            out.append(c)
        c += 1
    return out

def smooth_part(y, Q):
    """largest divisor of y composed of primes dividing Q (Q squarefree)"""
    F = 1
    g = gcd(y, Q)
    while g > 1:
        F *= g
        y //= g
        g = gcd(y, Q)
    return F, y

def powers_for_all(c, x, items):
    """items: list of (q, e). Given c = base^(F / prod q^e over items), return dict q -> base^(F/q) mod x.
    Iterative (explicit stack) product-tree descent."""
    res = {}
    stack = [(c, items)]
    while stack:
        cc, its = stack.pop()
        if len(its) == 1:
            q, e = its[0]
            res[q] = pow(cc, q ** (e - 1), x)
            continue
        mid = len(its) // 2
        left, right = its[:mid], its[mid:]
        pl = 1
        for q, e in left:
            pl *= q ** e
        pr = 1
        for q, e in right:
            pr *= q ** e
        stack.append((pow(cc, pr, x), left))
        stack.append((pow(cc, pl, x), right))
    return res

def certify(x, Q, qs, bases):
    F, R = smooth_part(x - 1, Q)
    if F * R != x - 1 or gcd(F, R) != 1: return "bad split"
    if F % 6: return "6 does not divide F"
    if x > 2 * F ** 3: return "x > 2F^3"
    items = []
    for q in qs:
        e = 0
        t = F
        while t % q == 0:
            t //= q
            e += 1
        if e: items.append((q, e))
    prodF = 1
    for q, e in items: prodF *= q ** e
    if prodF != F: return "F not factored"
    pending = dict(items)
    for a in bases:
        if not pending: break
        if pow(a, x - 1, x) != 1: return "Fermat fails (composite)"
        sub = sorted(pending.items())
        fs = 1
        for q, e in sub: fs *= q ** e
        c = pow(pow(a, R, x), F // fs, x)
        vals = powers_for_all(c, x, sub)
        for q, v in vals.items():
            if gcd(v - 1, x) == 1:
                del pending[q]
    if pending: return "no base for %d primes" % len(pending)
    s, r = divmod(R, 2 * F)
    if s != 0:
        d = r * r - 8 * s
        if d >= 0 and isqrt(d) ** 2 == d: return "square condition"
    return "ok"

def main():
    recs = []
    for line in open(sys.argv[1]):
        t = line.split()
        if len(t) >= 3 and t[2].isdigit(): recs.append((int(t[0]), int(t[1]), int(t[2])))
    maxn = max(r[0] for r in recs) + 60
    PR = first_primes(maxn)
    fails = 0
    for n, j, k in recs:
        P = 1
        for q in PR[:n]: P *= q
        Q = 1
        for q in PR[:j]: Q *= q
        p = Q * k + 1
        N = P + p
        cond = PR[n - 1] < p < P
        bases = PR[j:j + 30] + [2, 3, 5]
        a = certify(p, Q, PR[:j], bases)
        b = certify(N, Q, PR[:j], bases)
        ok = cond and a == "ok" and b == "ok"
        fails += not ok
        print(n, j, k, "OK" if ok else "FAIL", "range" if cond else "RANGE?", a, b, flush=True)
    print("checked", len(recs), "fails", fails)
    sys.exit(1 if fails else 0)

if __name__ == "__main__":
    main()
