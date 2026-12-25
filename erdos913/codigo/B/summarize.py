#!/usr/bin/env python3
"""summarize.py -- recompute the per-decade table from list/omega files written by b913,
independently of the C program's own table printing.  Also merges partial runs (-units).
Streaming (constant memory): every input file must be strictly increasing (b913 writes
them sorted); several files are merged with heapq.merge.

usage: python3 summarize.py [--write OUT] FILE [FILE ...]
  FILE lines are either "n" (list file) or "n omega" (omega file).
  --write OUT : also write the merged list (one n per line) to OUT.
"""
import sys
import heapq


def rows(fn):
    prev = -1
    with open(fn) as fh:
        for line in fh:
            p = line.split()
            n = int(p[0])
            if n <= prev:
                sys.exit("%s: not strictly increasing at %d" % (fn, n))
            prev = n
            yield n, (int(p[1]) if len(p) > 1 else 0)


files, out = [], None
args = sys.argv[1:]
while args:
    a = args.pop(0)
    if a == "--write":
        out = args.pop(0)
    else:
        files.append(a)
fo = open(out, "w") if out else None
P, k, cnt, last, prev, dups = 1, 0, 0, 0, -1, 0
hist = {}
lines = []


def emit():
    line = "C(10^%d) = %d  last=%d" % (k, cnt, last)
    if any(hist.get(o, 0) for o in range(1, 11)):
        line += "  omega: " + " ".join(str(hist.get(o, 0)) for o in range(1, 11))
    lines.append(line)


for n, om in heapq.merge(*[rows(f) for f in files]):
    if n == prev:
        dups += 1
        continue
    prev = n
    while n > P:
        emit()
        P *= 10
        k += 1
    cnt += 1
    last = n
    hist[om] = hist.get(om, 0) + 1
    if fo:
        fo.write("%d\n" % n)
emit()
if fo:
    fo.close()
print("# %d solutions read from %d file(s), duplicates: %d" % (cnt, len(files), dups))
print("\n".join(lines))
