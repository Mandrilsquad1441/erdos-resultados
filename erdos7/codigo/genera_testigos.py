#!/usr/bin/env python3
"""Turns the output of program A (lines "M u nodes=... w: d:r ...") into explicit witnesses:
one residue for EVERY divisor d > 1 of M.  Convention used by A: prime divisors get 0, composite
divisors d < M get the listed unit residue, and the divisor M (if M is composite) gets the smallest
residue left uncovered by the others.  Output: one JSON object per line
{"M":..,"n":(M-1)/2,"u":..,"classes":{"d":r,...}}."""
import sys, json
def is_prime(n):
    if n < 2: return False
    i = 2
    while i * i <= n:
        if n % i == 0: return False
        i += 1
    return True
lo, hi = int(sys.argv[2]), int(sys.argv[3])
out = open(sys.argv[4], "w")
for line in open(sys.argv[1]):
    head, _, tail = line.strip().partition(" w:")
    parts = head.split()
    M, u = int(parts[0]), int(parts[1])
    if not (lo <= M <= hi): continue
    cls = {}
    for d in range(2, M + 1):
        if M % d == 0 and is_prime(d): cls[d] = 0
    for tok in tail.split():
        d, r = tok.split(":"); cls[int(d)] = int(r)
    if M not in cls:
        cov = bytearray(M)
        for d, r in cls.items():
            for y in range(r, M, d): cov[y] = 1
        unc = [y for y in range(M) if not cov[y]]
        cls[M] = unc[0] if unc else 0
    out.write(json.dumps({"M": M, "n": (M - 1) // 2, "u": u,
                          "classes": {str(d): cls[d] for d in sorted(cls)}}) + "\n")
out.close()
