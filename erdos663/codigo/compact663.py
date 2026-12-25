#!/usr/bin/env python3
"""compact663.py agreed.txt public_rows.txt -> compact markdown tables for the write-up,
plus min/max of Q/ln M over new rows and the number of equalities M_{k+1}(Q) = M_k(Q) - 1."""
import sys
from math import log
rows = {}
for line in open(sys.argv[1]):
    f = line.split()
    rows[(int(f[0]), int(f[1]))] = int(f[3])
pub = set()
for line in open(sys.argv[2]):
    f = line.split(); pub.add((int(f[0]), int(f[1])))
def isp(x): return x > 1 and all(x % d for d in range(2, int(x**.5) + 1))
def q_of(n, k):
    p = 2
    while True:
        if isp(p) and not any((n + i) % p == 0 for i in range(1, k + 1)): return p
        p += 1
def grp(n):
    s = str(n); out = []
    while len(s) > 3: out.append(s[-3:]); s = s[:-3]
    out.append(s); return "\\,".join(reversed(out))
def cell(k, Q):
    if (k, Q) not in rows or (k, Q) in pub: return "·"
    n = rows[(k, Q)]
    return "$" + grp(n) + ("^*" if q_of(n, k) > Q else "") + "$"
new = [key for key in rows if key not in pub]
print("new rows:", len(new), " by k:", {k: sum(1 for kk, _ in new if kk == k) for k in range(3, 11)}, file=sys.stderr)
rat = [(Q / log(rows[(k, Q)]), k, Q) for (k, Q) in new if rows[(k, Q)] > 1 and Q >= 73]
print("ratio Q/lnM over new rows with Q>=73: min %.3f %s max %.3f %s" % (min(rat)[0], min(rat)[1:], max(rat)[0], max(rat)[1:]), file=sys.stderr)
eq = [(k, Q) for (k, Q) in rows if (k + 1, Q) in rows and rows[(k, Q)] >= 2 and rows[(k + 1, Q)] == rows[(k, Q)] - 1]
print("equalities M_{k+1}=M_k-1:", len(eq), sorted(eq), file=sys.stderr)
Qs = [Q for Q in range(13, 114) if isp(Q)]
print("| $Q$ | $M_7(Q)$ | $M_8(Q)$ | $M_9(Q)$ | $M_{10}(Q)$ |")
print("|---:|---:|---:|---:|---:|")
for Q in Qs:
    print("| %d | %s |" % (Q, " | ".join(cell(k, Q) for k in (7, 8, 9, 10))))
print()
print("| $Q$ | $M_4(Q)$ | $M_5(Q)$ | $M_6(Q)$ |")
print("|---:|---:|---:|---:|")
for Q in [Q for Q in range(73, 110) if isp(Q)]:
    print("| %d | %s |" % (Q, " | ".join(cell(k, Q) for k in (4, 5, 6))))
