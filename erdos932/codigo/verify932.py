#!/usr/bin/env python3
# Erdos #932 -- independent checker of "good primes" (OEIS A387863), standard library only.
# Lane W11-01 (Claude Opus 5.5).  Run:  python3 -I verify932.py witnesses.txt
# Input: lines containing "p=<int>" (other fields ignored), or lines whose first token is p.
# For each p it checks FROM THE DEFINITION, without using how p was found:
#   1. p is prime and q (the next prime after p) is found by testing every integer > p;
#      every integer strictly between p and q is shown composite;
#   2. g = q - p; it lists every n in (p, q) whose prime factors are all < g, with the factorisation;
#   3. p is good iff that list has at least 2 elements.
# Primality: strong Miller-Rabin to the 13 prime bases 2..41 is a proof for n < psi_13 =
# 3317044064679887385961981 (J. Sorenson, J. Webster, Math. Comp. 86 (2017) 985-1003).
# A failed strong test is a proof of compositeness (any n).  Above psi_13 a number that passes all
# 13 tests counts as prime only with a Pocklington certificate (made by pock932.py), checked here.
import sys, math

PSI13 = 3317044064679887385961981
BASES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41)

def primes_upto(n):
    s = bytearray([1]) * (n + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(range(i*i, n + 1, i)))
    return [i for i in range(n + 1) if s[i]]

SMALL = primes_upto(5000)

def strong_test(n, a):
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    x = pow(a, d, n)
    if x == 1 or x == n - 1: return True
    for _ in range(s - 1):
        x = x * x % n
        if x == n - 1: return True
    return False

CERT = {}      # Pocklington certificates (only needed for n >= psi_13), read from an optional file
def load_certs(fn):
    for line in open(fn):
        if line.startswith('#') or not line.strip(): continue
        t = line.split(); N = int(t[0]); rows = []
        for item in t[1:]:
            le, a = item.split(':'); l, e = le.split('^'); rows.append((int(l), int(e), int(a)))
        CERT[N] = rows

def small_prime_by_trial(n):
    if n < 2: return False
    d = 2
    while d * d <= n:
        if n % d == 0: return False
        d += 1
    return True

def check_pocklington(N, depth=0):
    """Check a stored certificate for N (raises if missing or wrong)."""
    if N < 10 ** 7: return small_prime_by_trial(N)
    rows = CERT[N]
    F = 1
    for l, e, a in rows:
        assert (N - 1) % (l ** e) == 0
        F *= l ** e
        assert check_pocklington(l, depth + 1), 'factor not prime'
        assert pow(a, N - 1, N) == 1
        assert math.gcd(pow(a, (N - 1) // l, N) - 1, N) == 1
    assert (N - 1) % F == 0 and (F + 1) ** 2 > N
    return True

def is_prime(n):
    if n < 2: return False
    for p in SMALL[:30]:
        if n % p == 0: return n == p
    if not all(strong_test(n, a) for a in BASES): return False   # a failed strong test proves compositeness
    if n < PSI13: return True                                     # Sorenson-Webster: proof below psi_13
    if n not in CERT: raise ValueError(f'{n}: passes 13 strong tests, above psi_13, no certificate given')
    return check_pocklington(n)

def factor_small(n, bound):
    """Return the factorisation of n if all prime factors are < bound, else None."""
    f = []
    for p in SMALL:
        if p >= bound: break
        if n % p == 0:
            e = 0
            while n % p == 0: n //= p; e += 1
            f.append((p, e))
        if n == 1: return f
    return f if n == 1 else None

def check(p):
    assert is_prime(p), 'p not prime'
    q = p + 1
    while not is_prime(q): q += 1          # every integer in (p,q) was tested and found composite
    g = q - p
    good = []
    for n in range(p + 1, q):
        f = factor_small(n, g)
        if f is not None: good.append((n, f))
    return q, g, good

def main():
    if len(sys.argv) > 2: load_certs(sys.argv[2])
    seen = set(); ngood = 0; rows = []
    for line in open(sys.argv[1]):
        line = line.strip()
        if not line or line.startswith('#'): continue
        p = None
        for tok in line.split():
            if tok.startswith('p='): p = int(tok[2:])
        if p is None:
            tok = line.split()[0]
            if tok.isdigit(): p = int(tok)
        if p is None or p in seen: continue
        seen.add(p)
        q, g, good = check(p)
        ok = len(good) >= 2
        ngood += ok
        fs = ' ; '.join(str(n) + ' = ' + '*'.join(f'{a}^{e}' if e > 1 else str(a) for a, e in f) for n, f in good)
        rows.append((p, q, g, len(good), ok))
        print(f'{"GOOD" if ok else "NOT-GOOD"} p={p} q={q} g={g} count={len(good)} :: {fs}')
    print(f'checked {len(seen)} distinct p, good = {ngood}, not good = {len(seen) - ngood}')
    return 0 if ngood == len(seen) else 1

if __name__ == '__main__':
    sys.exit(main())
