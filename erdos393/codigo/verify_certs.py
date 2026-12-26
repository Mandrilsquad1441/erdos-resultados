#!/usr/bin/env python3
# Checks every certificate line "n=.. f=.. ... cert=a1,a2,...": distinct increasing positive integers,
# span a_t - a_1 == f, exact product == n!. Standard library only.
# usage: python3 -I verify_certs.py certificates.txt
import sys, math
bad = 0; cnt = 0
for line in open(sys.argv[1]):
    line = line.strip()
    if not line or line.startswith('#'): continue
    parts = dict(kv.split('=', 1) for kv in line.split() if '=' in kv)
    n, f = int(parts['n']), int(parts['f'])
    c = parts.get('cert', 'TRIVIAL')
    if c == 'TRIVIAL': a = list(range(2, n + 1))
    else: a = [int(z) for z in c.split(',')]
    ok = (all(a[i] < a[i + 1] for i in range(len(a) - 1)) and a[0] >= 1 and a[-1] - a[0] == f
          and math.prod(a) == math.factorial(n))
    cnt += 1
    if not ok: bad += 1; print("FAIL", n, f)
print(f"certificates checked: {cnt}, failures: {bad}")
