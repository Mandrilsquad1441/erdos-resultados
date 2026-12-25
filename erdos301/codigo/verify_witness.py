"""verify_witness.py -- independent exact check (Python, fractions.Fraction) that a
set A of positive integers contains no solution of 1/a = 1/b_1 + ... + 1/b_k
(k >= 2, distinct elements of A).  Written separately from rel.c / exact.c.

Method, for each a in A: the possible b are the elements of A larger than a
(each 1/b < 1/a).  They are decided one at a time, ordered by decreasing largest
prime factor P(b) (ties by decreasing b).  When the last element with P(b) = p
has been decided, the remainder r = 1/a - (sum chosen so far) must have
p-adic valuation >= 0, because every later element is coprime to p.  We also
require 0 <= r <= (sum of the undecided elements).  r == 0 with >= 2 chosen
elements is a solution.

usage: python3 -I verify_witness.py N "a1 a2 ..."   (or a file name)
"""
import sys
from fractions import Fraction


def lpf(n):
    p, best = 2, 1
    while n > 1:
        if n % p == 0:
            best = p
            n //= p
        else:
            p += 1
    return best


def vp_nonneg(fr, p):
    # p-adic valuation of a Fraction is >= 0  <=>  p does not divide the reduced denominator
    return fr.denominator % p != 0


def find_solution(a, A):
    cands = sorted([b for b in A if b > a], key=lambda b: (-lpf(b), -b))
    n = len(cands)
    tail = [Fraction(0)] * (n + 1)
    for i in range(n - 1, -1, -1):
        tail[i] = tail[i + 1] + Fraction(1, cands[i])
    # last index of each prime group
    last_of = {}
    for i, b in enumerate(cands):
        last_of[lpf(b)] = i
    chosen = []
    sys.setrecursionlimit(10000)

    def rec(i, r):
        if r == 0:
            return len(chosen) >= 2
        if i == n or r < 0 or r > tail[i]:
            return False
        b = cands[i]
        p = lpf(b)
        for take in (True, False):
            r2 = r - Fraction(1, b) if take else r
            if r2 < 0:
                continue
            if last_of[p] == i and not vp_nonneg(r2, p):
                continue
            if take:
                chosen.append(b)
            if rec(i + 1, r2):
                return True
            if take:
                chosen.pop()
        return False

    if rec(0, Fraction(1, a)):
        return list(chosen)
    return None


def main():
    N = int(sys.argv[1])
    arg = sys.argv[2]
    try:
        txt = open(arg).read()
    except OSError:
        txt = arg
    A = sorted(set(int(x) for x in txt.replace(',', ' ').split()))
    assert all(1 <= x <= N for x in A), "element out of range"
    bad = 0
    for a in A:
        s = find_solution(a, A)
        if s is not None:
            assert Fraction(1, a) == sum(Fraction(1, b) for b in s) and len(set(s)) == len(s) >= 2
            print("SOLUTION 1/%d = %s" % (a, " + ".join("1/%d" % b for b in s)))
            bad += 1
    print("N=%d |A|=%d elements_with_a_solution=%d -> %s" % (N, len(A), bad, "RELATION-FREE" if bad == 0 else "NOT FREE"))


if __name__ == "__main__":
    main()
