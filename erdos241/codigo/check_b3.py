#!/usr/bin/env python3
"""Independent checker: reads lines 'k span : a1 a2 ... ak' (or just integers) and verifies that the
set has k distinct elements, min 0, max = span, and all C(k+2,3) sums a+b+c (a<=b<=c) are distinct.
Method: explicit enumeration with itertools.combinations_with_replacement and a Python set."""
import sys, itertools
def check(A):
    A = sorted(A)
    k = len(A)
    if len(set(A)) != k: return False, "repeated element"
    sums = [a+b+c for a,b,c in itertools.combinations_with_replacement(A,3)]
    if len(sums) != (k+2)*(k+1)*k//6: return False, "count"
    if len(set(sums)) != len(sums): return False, "collision"
    return True, "ok"
bad = 0; n = 0
for line in open(sys.argv[1]):
    line=line.strip()
    if not line or line.startswith('#'): continue
    head, _, tail = line.partition(':')
    k, span = map(int, head.split())
    A = list(map(int, tail.split()))
    ok, why = check(A)
    ok = ok and len(A)==k and min(A)==0 and max(A)==span
    n += 1
    if not ok: bad += 1; print("FAIL", line, why)
print(f"checked {n} sets, failures {bad}")
