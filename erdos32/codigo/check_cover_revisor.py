#!/usr/bin/env python3
"""Exact checker for Erdos #32 shift covers (reviewer, TEAM-32).

Definition (Txena, xjtd39 / iamtxena/erdos-32-partial README):
  A subset of Z_{>=0} covers [2, N] iff every integer n with 2 <= n <= N
  can be written n = p + a with p prime and a in A.

Usage:
  python3 check_cover.py N a1 a2 ... ak
prints, for the set A: its size, whether it covers [2, N], and the first
integer n >= 2 that it fails to cover (searched up to N + 10000).
Primality is plain trial division (no sieve, no library), so this file
shares no code with the search program.
"""
import sys


def is_prime(m):
    if m < 2:
        return False
    if m < 4:
        return True
    if m % 2 == 0:
        return False
    d = 3
    while d * d <= m:
        if m % d == 0:
            return False
        d += 2
    return True


def covered(n, A):
    return any(a <= n - 2 and is_prime(n - a) for a in A)


def first_miss(A, limit):
    n = 2
    while n <= limit:
        if not covered(n, A):
            return n
        n += 1
    return None


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(2)
    N = int(sys.argv[1])
    A = [int(x) for x in sys.argv[2:]]
    if any(a < 0 for a in A):
        print("NEGATIVE SHIFT: not allowed")
        sys.exit(1)
    if len(set(A)) != len(A):
        print("DUPLICATE SHIFTS")
        sys.exit(1)
    fm = first_miss(A, N + 10000)
    ok = fm is None or fm > N
    print("k=%d N=%d covers=%s first_miss=%s" % (len(A), N, ok, fm))
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
