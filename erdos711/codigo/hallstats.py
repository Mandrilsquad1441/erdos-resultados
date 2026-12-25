"""hallstats.py -- for every deficient window listed by sweep_a, recompute from
the definition (verify711.py) f(n, a-1) and a Hall obstruction; tally them.
usage: python3 -I hallstats.py n t sweep_output.txt"""
import sys, re, collections
sys.path.insert(0, '.')
import verify711 as V
n, t = int(sys.argv[1]), int(sys.argv[2])
starts = [int(x) for x in re.findall(r'DEFICIENT a=(\d+)', open(sys.argv[3]).read())]
fs = collections.Counter(); hs = collections.Counter()
for a in starts:
    m = a - 1
    size, adj, mx = V.max_matching(n, m, m + t + 1)     # window a..a+t-1
    assert size < n
    S, X = V.hall_set(n, adj, mx)
    assert len(X) < len(S)
    fs[V.f(n, m)] += 1
    hs[(tuple(S), len(X))] += 1
print("windows:", len(starts), " f(n,a-1) values:", dict(fs))
for (S, nx), c in hs.most_common():
    print("Hall set", list(S), "-> %d positions" % nx, ":", c, "windows")
