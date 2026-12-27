#!/usr/bin/env python3
# Adds up the per-level counts of the shards of one census (see the sharding note in census1.c / census2.c)
# and prints them in the format of an unsharded run.   usage: python3 sum_shards.py shard0.txt shard1.txt ...
import sys, re
tot = {}; dead = {}; depth = None; best = None
for fn in sys.argv[1:]:
    L = open(fn).read().strip().split("\n")
    m = re.match(r"shard depth=(\d+) index=(\d+) of (\d+)", L[1])
    d, n = int(m.group(1)), int(m.group(3))
    assert depth in (None, d) and n == len(sys.argv) - 1
    depth = d
    for l in L:
        if l.startswith("len "):
            _, k, _, t, _, c = l.split(); k = int(k); dead[k] = t
            if k < depth:
                assert tot.get(k, int(c)) == int(c); tot[k] = int(c)   # levels above the split are complete in every shard
            else:
                tot[k] = tot.get(k, 0) + int(c)
        if l.startswith("Kstar="):
            K = int(re.search(r"Kstar=(\d+)", l).group(1)); chain = [int(x) for x in l.split("first:")[1].split()]
            nd = re.search(r"next_deadline=(\d+)", l).group(1)
            if best is None or K > best[0] or (K == best[0] and chain < best[2]): best = (K, nd, chain)
for k in sorted(tot): print("len %d deadline %s count %d" % (k, dead[k], tot[k]))
K = max(tot)
print("Kstar=%d first: %s" % (K, " ".join(map(str, best[2]))))
