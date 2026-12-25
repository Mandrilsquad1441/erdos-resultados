#!/usr/bin/env python3
"""Independent check (pure Python, math.isqrt) of the witness table for Erdos #33's finite version.

q(N) = min |D|, D subset of {0..N}, {0..N} subset of D + {0,1,4,9,...}.
Input: a file with lines  "k a(k) d1,d2,...,dk"  (a(k) = largest N coverable by k offsets).
Checks for every line: |D| = k, D subset of [0, a(k)], D covers [0, a(k)] (u = d + m^2),
and the same statement in the positive convention (u+1 = (d+1) + m^2 for 1 <= u+1 <= a(k)+1).
It also reports the largest M such that D covers [0, M] (must equal a(k) when a(k)+1 is
proved impossible for k offsets), and prints the resulting table of q(N).
"""
import math, sys

def covers(D, N):
    Ds = set(D)
    for u in range(N + 1):
        if not any((u - m * m) in Ds for m in range(math.isqrt(u) + 1)):
            return False
    return True

def covers_positive(D, X):
    B = set(d + 1 for d in D)
    for x in range(1, X + 1):
        if not any((x - m * m) in B for m in range(math.isqrt(x - 1) + 1) if x - m * m >= 1):
            return False
    return True

rows = []
for line in open(sys.argv[1]):
    line = line.strip()
    if not line or line.startswith('#'):
        continue
    k, a, ds = line.split()
    k, a = int(k), int(a)
    D = [int(x) for x in ds.split(',')]
    assert len(D) == k == len(set(D)), (k, D)
    assert all(0 <= d <= a for d in D), (k, D)
    assert covers(D, a), ('does not cover', k, a)
    assert covers_positive(D, a + 1), ('positive convention fails', k, a)
    M = a
    while covers(D, M + 1):
        M += 1
    rows.append((k, a, M))
    print(f"k={k:2d} a(k)={a:3d}  witness OK in both conventions; this witness covers [0,{M}]")

# assemble the q(N) table. Usage: check_witnesses.py witnesses.txt KP
# KP = largest k for which the exhaustive search proved that {0..N_k+1} has no cover by k translates.
# Rows k <= KP are exact thresholds; row KP+1 is exact on (N_KP, N_{KP+1}] because q >= KP+1 there;
# rows beyond only give upper bounds.
KP = int(sys.argv[2]) if len(sys.argv) > 2 else 0
prev = -1
print(f"\nq(N) table (exhaustive non-coverability proofs assumed for k <= {KP}):")
for k, a, M in rows:
    if k <= KP + 1:
        print(f"  N = {prev+1:3d} .. {a:3d}  ->  q(N) = {k}   (exact)")
    else:
        print(f"  N <= {a:3d}  ->  q(N) <= {k}   (upper bound only)")
    prev = a
