#!/usr/bin/env python3
# check_witness.py -- exact check of the witnesses in a table file with lines "n num/den b_0 ... b_n"
import sys
from fractions import Fraction as F
ok = True
for line in open(sys.argv[1]):
    t = line.split()
    if not t or t[0].startswith('#'): continue
    n = int(t[0]); v = F(t[1]); b = list(map(int, t[2:]))
    assert len(b) == n + 1 and b[0] == 0 and all(b[i] < b[i + 1] for i in range(n)), n
    d = [b[j] - b[i] for i in range(n + 1) for j in range(i + 1, n + 1)]
    assert len(set(d)) == len(d) == (n + 1) * n // 2, ("repeated difference", n)
    val = max(F(b[k], k * k) for k in range(1, n + 1))
    assert val == v, (n, val, v)
    # largest value of the form m/k^2 (k<=n) strictly below v
    pred = max(F(-((-v.numerator * k * k) // v.denominator) - 1, k * k) for k in range(1, n + 1))
    print(f"n={n} ruler OK ({len(d)} distinct differences), max b_k/k^2 = {val} = {float(val):.6f}, predecessor in S_n: {pred}")
print("ALL OK")
