"""Literal brute force for Erdos #475 on small primes (lane W6-03).
Every nonempty subset A of {1,...,p-1} (no symmetry reduction) is given an
ordering with pairwise distinct nonempty partial sums mod p, found by plain
backtracking; each ordering is re-checked. Usage: python3 -I brute_small.py p
"""
import sys

def find(A, p):
    A = sorted(A)
    t = len(A)
    used = [False] * t
    sums = set()
    out = []
    def rec(s):
        if len(out) == t:
            return True
        for i in range(t):
            if not used[i]:
                ns = (s + A[i]) % p
                if ns not in sums:
                    used[i] = True; sums.add(ns); out.append(A[i])
                    if rec(ns):
                        return True
                    used[i] = False; sums.discard(ns); out.pop()
        return False
    return out if rec(0) else None

def check(order, A, p):
    if sorted(order) != sorted(A):
        return False
    s, seen = 0, set()
    for x in order:
        s = (s + x) % p
        if s in seen:
            return False
        seen.add(s)
    return True

p = int(sys.argv[1])
assert all(p % d for d in range(2, p))
bad = 0
cnt = 0
for mask in range(1, 1 << (p - 1)):
    A = [x for x in range(1, p) if (mask >> (x - 1)) & 1]
    o = find(A, p)
    cnt += 1
    if o is None or not check(o, A, p):
        bad += 1
        print("NO ORDERING", A)
print(f"p={p} subsets={cnt} failures={bad}")
