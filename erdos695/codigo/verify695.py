#!/usr/bin/env python3
"""verify695.py -- independent check of prime chains for Erdos #695 (standard library only).

Input: a file with one chain per line, integers separated by spaces (q1 q2 ... qh).
For each chain it checks
  (1) strictly increasing and q_{i+1} = 1 (mod q_i);
  (2) every q_i is prime, PROVED (not only probable):
      - q_i < 10^6: trial division;
      - otherwise Pocklington's criterion with the factor F = q_{i-1} of q_i - 1:
        q_{i-1} is prime (proved earlier in the chain), q_{i-1}^2 > q_i, and some base a
        has a^(q_i - 1) = 1 (mod q_i) and gcd(a^((q_i - 1)/q_{i-1}) - 1, q_i) = 1.
        (Pocklington: then every prime factor r of q_i has r = 1 mod q_{i-1}, so r > sqrt(q_i).)
Prints h, q_h, q_h^(1/h) and PASS/FAIL per chain. Exit status 0 iff all pass.
"""
import sys
from math import gcd, isqrt


def is_prime_td(n):
    if n < 2:
        return False
    if n % 2 == 0:
        return n == 2
    r = isqrt(n)
    d = 3
    while d <= r:
        if n % d == 0:
            return False
        d += 2
    return True


def pocklington(n, f):
    """n - 1 divisible by the proven prime f with f*f > n: find a base proving n prime."""
    if (n - 1) % f != 0 or f * f <= n:
        return None
    for a in range(2, 200):
        if pow(a, n - 1, n) != 1:
            return None          # Fermat fails: n is composite
        if gcd(pow(a, (n - 1) // f, n) - 1, n) == 1:
            return a
    return None


def check(chain):
    msgs = []
    for i in range(1, len(chain)):
        if not chain[i] > chain[i - 1]:
            return False, "not increasing at %d" % i
        if (chain[i] - 1) % chain[i - 1] != 0:
            return False, "q%d - 1 not divisible by q%d" % (i + 1, i)
    for i, q in enumerate(chain):
        if q < 10 ** 6:
            if not is_prime_td(q):
                return False, "q%d=%d not prime" % (i + 1, q)
        else:
            if i == 0:
                return False, "first term too large for trial division"
            a = pocklington(q, chain[i - 1])
            if a is None:
                return False, "no Pocklington certificate for q%d=%d" % (i + 1, q)
            msgs.append(a)
    return True, "bases " + ",".join(map(str, msgs))


def main():
    ok_all = True
    for line in open(sys.argv[1]):
        if not line.strip() or line.startswith('#'):
            continue
        ch = [int(x) for x in line.split()]
        ok, msg = check(ch)
        h = len(ch)
        print("h=%d q_h=%d q_h^(1/h)=%.6f %s (%s)" % (h, ch[-1], ch[-1] ** (1.0 / h), "PASS" if ok else "FAIL", msg))
        ok_all &= ok
    print("ALL PASS" if ok_all else "SOME FAIL")
    sys.exit(0 if ok_all else 1)


if __name__ == "__main__":
    main()
