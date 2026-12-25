# Exact reference: odd greedy with the "not used before" rule, using Fractions.
# Usage: python3 -I exact_ref.py A BMAX  -> prints "b terms numerators..." for all odd b<=BMAX, gcd(A,b)=1, A<b
import sys
from fractions import Fraction
from math import gcd

def odd_greedy_distinct(x, cap=10000):
    used = set()
    nums = []
    terms = 0
    while x > 0:
        nums.append(x.numerator)
        # least odd n not used with 1/n <= x
        n = -(-x.denominator // x.numerator)  # ceil(1/x)
        if n % 2 == 0:
            n += 1
        while n in used:
            n += 2
        assert Fraction(1, n) <= x
        used.add(n)
        x = x - Fraction(1, n)
        assert x.denominator % 2 == 1
        terms += 1
        if terms > cap:
            raise RuntimeError("cap")
    return terms, nums

if __name__ == "__main__":
    A = int(sys.argv[1]); BMAX = int(sys.argv[2])
    for b in range(A + 1, BMAX + 1):
        if b % 2 == 0 or gcd(A, b) != 1:
            continue
        t, nums = odd_greedy_distinct(Fraction(A, b))
        print(b, t, ",".join(map(str, nums)))
