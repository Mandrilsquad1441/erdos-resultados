# cert_big.py -- arbitrary-precision certifier (Implementation C) for the odd
# greedy algorithm on A/b with A/b < 2/3, b odd, gcd(A,b)=1.
# Method: one composite modulus K (shrinking), exact divisions only, no
# modular inverses:  y = b_t mod K;  b_{t+1} = b_t (b_t + c) / (a g), so
#   y' = (y (y + c) mod K) / (a g),   K' = K / (a g),
# valid because (a g) | K and (a g) | b_t (b_t + c).
# If at some step K is not divisible by what is needed (2a, a*c, a*g), the run
# is restarted with a larger K (more primes, higher exponents). Never guesses.
# Usage: python3 -I cert_big.py A file_with_b_values   (or b values as args)
import sys
from math import gcd

def primes_upto(n):
    s = bytearray([1]) * (n + 1); s[0] = s[1] = 0
    for i in range(2, int(n ** 0.5) + 1):
        if s[i]:
            s[i * i::i] = bytearray(len(s[i * i::i]))
    return [i for i in range(n + 1) if s[i]]

def make_modulus(P, depth):
    # product over primes p<=P of p^(e_p), e_p = depth * ceil(log_p(2P)) (generous)
    K = 1
    for p in primes_upto(P):
        e = 1
        while p ** (e + 1) <= 2 * P:
            e += 1
        K *= p ** (e * depth)
    return K

class Fail(Exception):
    pass

def largest_prime_factor(m):
    q, lp = 2, 1
    while q * q <= m:
        while m % q == 0:
            lp, m = q, m // q
        q += 1
    return max(lp, m) if m > 1 else lp

def run(A, b, K, maxsteps=100000):
    y = b % K
    a = A
    nums = []
    terms = 0
    while True:
        nums.append(a)
        if a == 1:
            terms += 1
            return terms, nums
        if K % (2 * a):
            raise Fail(("2a", largest_prime_factor(2 * a)))
        r = y % (2 * a)
        assert r % 2 == 1 and r != a
        c = a - r if r < a else 3 * a - r
        if K % (a * c):
            raise Fail(("ac", largest_prime_factor(a * c)))
        u = y % (a * c)
        w = (u * (u + c)) % (a * c)
        assert w % a == 0
        s = (w // a) % c
        g = gcd(c, s)
        d = a * g
        if K % d:
            raise Fail(("ag", largest_prime_factor(d)))
        z = (y * (y + c)) % K
        assert z % d == 0
        y = z // d
        K = K // d
        a = c // g
        terms += 1
        if terms > maxsteps:
            raise Fail(("steps", 0))

def certify(A, b):
    # P = largest prime used, depth = exponent multiplier.  On failure: if the
    # missing divisor has a prime factor > P, enlarge P; otherwise double depth.
    P, depth = 64, 8
    while True:
        try:
            return run(A, b, make_modulus(P, depth)) + ((P, depth),)
        except Fail as e:
            kind, q = e.args[0]
            if kind == "steps":
                raise RuntimeError("step cap b=%d" % b)
            if q > P:
                while P < q:
                    P *= 2
            else:
                depth *= 2
            if P > 1 << 20 or depth > 1 << 12:
                raise RuntimeError("giving up b=%d" % b)

if __name__ == "__main__":
    A = int(sys.argv[1])
    args = sys.argv[2:]
    if len(args) == 1 and not args[0].isdigit():
        bs = [int(l) for l in open(args[0]) if l.strip()]
    else:
        bs = [int(x) for x in args]
    for b in bs:
        assert b % 2 == 1 and gcd(A, b) == 1 and 3 * A < 2 * b
        t, nums, par = certify(A, b)
        print(b, t, ",".join(map(str, nums)), "P=%d depth=%d" % par)
        sys.stdout.flush()
