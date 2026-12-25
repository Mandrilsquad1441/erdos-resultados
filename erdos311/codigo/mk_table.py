#!/usr/bin/env python3
"""mk_table.py -- turns the output of check311.py into (1) the plateau table in Markdown, (2) a JSON file with one row per N.
usage: mk_table.py CHECK_OUTPUT OUT_JSON  > plateaus.md"""
import sys, json
from fractions import Fraction
from math import log
rows = []
for line in open(sys.argv[1]):
    p = [x.strip() for x in line.split('|')]
    if len(p) == 6 and p[0].isdigit():
        num, den = p[1].split('/')
        rows.append(dict(N=int(p[0]), num=num, den=den, side=p[2], witness=[int(x) for x in p[5].split(',')]))
for r in rows:   # exact re-check of every row, independent of the other scripts
    e = sum(Fraction(1, a) for a in r['witness']) - 1
    assert abs(e) == Fraction(int(r['num']), int(r['den'])) and (e > 0) == (r['side'] == 'over') and max(r['witness']) <= r['N']
json.dump(dict(problem="Erdos #311", description="delta(N) = min nonzero |1 - sum_{n in A} 1/n|, A subset of {1..N}; one explicit witness per N",
               rows=rows), open(sys.argv[2], 'w'), indent=0)
def rate(r, N): return -(log(int(r['num'])) - log(int(r['den']))) / N
print("| $N$ | $\\delta(N)$ | lado | $-\\log\\delta(N)/N$ |")
print("|---|---|---|---|")
i = 0
while i < len(rows):
    j = i
    while j + 1 < len(rows) and rows[j+1]['num'] == rows[i]['num'] and rows[j+1]['den'] == rows[i]['den'] and rows[j+1]['N'] == rows[j]['N'] + 1:
        j += 1
    a, b = rows[i]['N'], rows[j]['N']
    rng = f"{a}" if a == b else f"{a}–{b}"
    rt = f"{rate(rows[i], a):.4f}" if a == b else f"{rate(rows[i], a):.4f} → {rate(rows[i], b):.4f}"
    print(f"| {rng} | {rows[i]['num']}/{rows[i]['den']} | {'+' if rows[i]['side']=='over' else '−'} | {rt} |")
    i = j + 1
