#!/usr/bin/env python3
# Erdos #932 -- second, independent primality proof for the gap endpoints p and q of each witness:
# a recursive Pocklington (1914) certificate.  Standard library only.  Lane W11-01 (Claude Opus 5.5).
# Run:  python3 -I pock932.py witnesses.txt [certificates_out.txt]   (reads every "p=" and "q=" field)
#
# Pocklington's criterion used: let N-1 = F*R where F is completely factored into primes that are
# themselves proved prime.  If for every prime l | F there is a with a^(N-1) = 1 (mod N) and
# gcd(a^((N-1)/l) - 1, N) = 1, then every prime factor r of N satisfies r = 1 (mod F); so if
# (F+1)^2 > N, N is prime.  Base case: N < 10^7, proved by trial division up to sqrt(N).
# Factoring N-1 uses trial division and Pollard-Brent rho; rho only finds factors, it is not trusted:
# every factor used is re-proved prime by this same procedure.
import sys, math, random

def small_primes(n):
    s = bytearray([1]) * (n + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(range(i*i, n + 1, i)))
    return [i for i in range(n + 1) if s[i]]
SP = small_primes(100000)
BASE = 10 ** 7

def trial_prime(n):
    if n < 2: return False
    r = math.isqrt(n)
    for p in SP:
        if p > r: return True
        if n % p == 0: return False
    d = SP[-1] + 2
    while d <= r:
        if n % d == 0: return False
        d += 2
    return True

def probable_prime(n):          # only used to decide how to split, never as a proof
    if n < 2: return False
    for p in SP[:20]:
        if n % p == 0: return n == p
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True

def rho(n):
    if n % 2 == 0: return 2
    rnd = random.Random(n)
    while True:
        y, c, m = rnd.randrange(1, n), rnd.randrange(1, n), 256
        g, r, q = 1, 1, 1
        while g == 1:
            x = y
            for _ in range(r): y = (y * y + c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r - k)):
                    y = (y * y + c) % n; q = q * abs(x - y) % n
                g = math.gcd(q, n); k += m
            r *= 2
        if g == n:
            g = 1
            while g == 1:
                ys = (ys * ys + c) % n; g = math.gcd(abs(x - ys), n)
        if g != n: return g

def factor(n, out):
    for p in SP:
        if p * p > n: break
        while n % p == 0: out.append(p); n //= p
    stack = [n] if n > 1 else []
    while stack:
        m = stack.pop()
        if m == 1: continue
        if probable_prime(m): out.append(m); continue
        d = rho(m); stack += [d, m // d]
    return out

proved = {}
cert = {}   # N -> list of (l, e, a)
def prove(N, depth=0):
    """Return True only if N is proved prime (raises if the certificate cannot be built)."""
    if N in proved: return proved[N]
    if N < BASE:
        proved[N] = trial_prime(N); return proved[N]
    fs = factor(N - 1, [])
    pp = {}
    for f in fs: pp[f] = pp.get(f, 0) + 1
    assert math.prod(l ** e for l, e in pp.items()) == N - 1
    F, used = 1, []
    for l in sorted(pp, reverse=True):
        if (F + 1) ** 2 > N: break
        F *= l ** pp[l]; used.append(l)
    if (F + 1) ** 2 <= N: raise RuntimeError('factored part too small')
    rows = []
    for l in used:
        if not prove(l, depth + 1): raise RuntimeError(f'factor {l} of N-1 is not prime')
        for a in range(2, 1000):
            if pow(a, N - 1, N) != 1:
                proved[N] = False; return False          # Fermat witness: N composite
            if math.gcd(pow(a, (N - 1) // l, N) - 1, N) == 1: break
        else: raise RuntimeError('no base found')
        rows.append((l, pp[l], a))
    cert[N] = rows
    proved[N] = True
    return True

def main():
    nums = []
    for line in open(sys.argv[1]):
        for tok in line.split():
            if tok.startswith('p=') or tok.startswith('q='): nums.append(int(tok[2:]))
    nums = sorted(set(nums))
    bad = 0
    for N in nums:
        ok = prove(N)
        print(('PRIME ' if ok else 'NOT-PRIME ') + str(N))
        bad += not ok
    print(f'Pocklington: {len(nums) - bad} of {len(nums)} endpoints proved prime; certificates built for {len(proved)} numbers')
    if len(sys.argv) > 2:
        with open(sys.argv[2], 'w') as f:
            f.write('# Pocklington certificates: N  l1^e1:a1  l2^e2:a2 ...   (N-1 = F*R, F = prod l^e, (F+1)^2 > N;\n')
            f.write('# a^(N-1) = 1 mod N and gcd(a^((N-1)/l)-1, N) = 1; every l < 10^7 is checked by trial division,\n')
            f.write('# every larger l has its own line)\n')
            for N in sorted(cert):
                f.write(str(N) + ' ' + ' '.join(f'{l}^{e}:{a}' for l, e, a in cert[N]) + '\n')
        print('certificates written to', sys.argv[2])
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
