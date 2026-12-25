"""Direct check of a witness: r-graph on n points, every k-subset spans <= s-1 edges.
usage: python3 -I check_witness.py r k s n "e1 e2 ..."   (edges as strings of vertex symbols 0-9a-f)
Independent of the search programs: plain itertools over all k-subsets."""
import sys
from itertools import combinations

def parse(tok):
    return frozenset(int(c, 16) for c in tok)

def check(r, k, s, n, edges):
    E = [parse(t) for t in edges]
    assert all(len(e) == r for e in E), "edge of wrong size"
    assert len(set(E)) == len(E), "repeated edge"
    assert all(max(e) < n for e in E), "vertex out of range"
    worst = 0
    for Q in combinations(range(n), k):
        q = set(Q)
        c = sum(1 for e in E if e <= q)
        worst = max(worst, c)
        if c > s - 1:
            return False, len(E), worst
    return True, len(E), worst

if __name__ == "__main__":
    r, k, s, n = map(int, sys.argv[1:5])
    ok, m, worst = check(r, k, s, n, sys.argv[5].split())
    print("r=%d k=%d s=%d n=%d edges=%d max_edges_in_a_k_set=%d admissible=%s" % (r, k, s, n, m, worst, ok))
    sys.exit(0 if ok else 1)
