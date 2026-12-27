#!/usr/bin/env python3
"""Compares outputs of several programs (lines "M u ..." or "M CAP ...") with a reference output and
with public values (CSV with columns M,u,fuente).
Usage: python3 -I compara.py controles.csv REF=ref.txt NAME1=file1 NAME2=file2 ...
Exit code 1 on any disagreement."""
import sys, csv
def load(fn):
    d, cap = {}, []
    for line in open(fn):
        p = line.split()
        if len(p) < 2: continue
        if p[1] == "CAP": cap.append(int(p[0])); continue
        d[int(p[0])] = int(p[1])
    return d, cap
pairs = [a.split("=", 1) for a in sys.argv[2:]]
refname, reffile = pairs[0]
R, _ = load(reffile)
print(f"reference {refname}: {len(R)} values, odd M from {min(R)} to {max(R)}")
bad = 0
for name, fn in pairs[1:]:
    X, cap = load(fn)
    mis = [m for m in X if R.get(m) != X[m]]
    bad += len(mis)
    print(f"{refname} vs {name}: {len(X)} values compared, {len(mis)} disagreements {mis[:5]}, "
          f"{len(cap)} stopped by node cap {cap[:30]}")
pub = [(int(r["M"]), int(r["u"]), r["fuente"]) for r in csv.DictReader(open(sys.argv[1]))]
mis = [(M, u, s, R.get(M)) for M, u, s in pub if R.get(M) != u]
bad += len(mis)
print(f"{refname} vs public values: {len(pub)} compared, {len(mis)} disagreements {mis[:5]}")
sys.exit(1 if bad else 0)
