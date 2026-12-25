#!/usr/bin/env python3
"""tables663.py agreed.txt public_rows.txt -> markdown tables + consistency checks.
Checks (elementary consequences of the definition, see Lemma 4 of the write-up):
  M_k(Q) <= M_k(Q') for Q < Q'  (monotone in Q)
  M_{k+1}(Q) <= M_k(Q) - 1 when M_k(Q) >= 2  (shift: n..n+k contains n+1..n+k)
and that every public row (Balsa k=3,4,5; Aleznox k=6) present in agreed.txt is equal."""
import sys
from math import log

rows = {}
for line in open(sys.argv[1]):
    f = line.split()
    if len(f) >= 4 and f[0].isdigit():
        rows[(int(f[0]), int(f[1]))] = int(f[3])
pub = {}
for line in open(sys.argv[2]):
    f = line.split()
    pub[(int(f[0]), int(f[1]))] = int(f[2])

ok = True
# public agreement
same = 0
for key, v in pub.items():
    if key in rows:
        same += 1
        if rows[key] != v:
            ok = False; print("PUBLIC MISMATCH", key, v, rows[key])
print("public rows reproduced: %d of %d present" % (same, len(pub)), file=sys.stderr)
# monotone in Q
allrows = dict(pub); allrows.update(rows)
ks = sorted(set(k for k, _ in allrows))
for k in ks:
    Qs = sorted(Q for kk, Q in allrows if kk == k)
    for a, b in zip(Qs, Qs[1:]):
        if allrows[(k, a)] > allrows[(k, b)]:
            ok = False; print("NOT MONOTONE", k, a, b)
# shift in k
nshift = 0
for (k, Q), v in allrows.items():
    if (k + 1, Q) in allrows and v >= 2:
        nshift += 1
        if not allrows[(k + 1, Q)] <= v - 1:
            ok = False; print("SHIFT FAIL", k, Q)
print("shift inequalities checked: %d" % nshift, file=sys.stderr)
print("CONSISTENCY", "OK" if ok else "FAIL", file=sys.stderr)

def q_of(n, k):
    p = 2
    while True:
        if all(p % d for d in range(2, int(p ** .5) + 1)):
            if not any((n + i) % p == 0 for i in range(1, k + 1)):
                return p
        p += 1

def grp(n):
    s = str(n); out = []
    while len(s) > 3:
        out.append(s[-3:]); s = s[:-3]
    out.append(s)
    return "\\,".join(reversed(out))

for k in sorted(set(k for k, _ in rows)):
    Qs = sorted(Q for kk, Q in rows if kk == k and (kk, Q) not in pub)
    if not Qs:
        continue
    print("\n#### k = %d\n" % k)
    print("| $Q$ | $M_{%d}(Q)$ | $q(M,%d)$ | $Q/\\ln M$ |" % (k, k))
    print("|---:|---:|---:|---:|")
    for Q in Qs:
        n = rows[(k, Q)]
        print("| %d | $%s$ | %d | %s |" % (Q, grp(n), q_of(n, k), ("%.3f" % (Q / log(n))).replace('.', ',') if n > 1 else "—"))
