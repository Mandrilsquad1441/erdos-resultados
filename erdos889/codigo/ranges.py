#!/usr/bin/env python3
# Reads the logs of engA / engB and checks that the certified ranges [A,B) join without a gap
# from START to END, and lists every "OPEN" value.  usage: python3 -I ranges.py LOGDIR START END
import sys, re, os
d, start, end = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
rs, opens = [], []
for f in sorted(os.listdir(d)):
    if not f.endswith(".log"): continue
    t = open(os.path.join(d, f)).read()
    m = re.search(r"A=(\d+) B=(\d+)", t)
    if not m or "RESULT" not in t: print("unfinished:", f); continue
    rs.append((int(m.group(1)), int(m.group(2)), f))
    opens += [int(x) for x in re.findall(r"^OPEN (\d+)", t, re.M)]
    n_open = int(re.search(r"open=(\d+)", t).group(1))
    assert n_open == len(re.findall(r"^OPEN (\d+)", t, re.M)), f
    assert (n_open == 0) == ("RESULT: v0(n)>=3 for every n in [A,B)" in t), f
rs.sort()
pos = start
for a, b, f in rs:
    if a > pos: print("GAP [%d,%d)" % (pos, a)); sys.exit(1)
    pos = max(pos, b)
print("logs: %d; covered [%d, %d); need up to %d: %s" % (len(rs), start, pos, end, "OK" if pos > end else "INCOMPLETE"))
print("open values:", sorted(opens))
