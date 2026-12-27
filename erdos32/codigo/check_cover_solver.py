#!/usr/bin/env python3
# Independent check from the definition: does the set A cover every n in [2,N] (n = p + a, p prime, a in A)?
# usage: check_cover.py N a1 a2 ...   -> prints whether A covers [2,N] and the first uncovered n overall
import sys
def is_prime(m):
    if m < 2: return False
    d = 2
    while d * d <= m:
        if m % d == 0: return False
        d += 1
    return True
N = int(sys.argv[1]); A = sorted(set(int(x) for x in sys.argv[2:]))
assert all(a >= 0 for a in A)
def covered(n): return any(is_prime(n - a) for a in A)
bad = [n for n in range(2, N + 1) if not covered(n)]
n = 2
while covered(n): n += 1
print(f"|A|={len(A)} A={A} covers[2,{N}]={'YES' if not bad else 'NO'} first_uncovered={n}")
