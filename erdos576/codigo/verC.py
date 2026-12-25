# verC.py : independent Q3 detector (pure Python, standard library only).
# Generic vertex-by-vertex backtracking for injective homomorphisms (= subgraph
# embeddings) of the cube Q3 into G.  Q3 has vertices 0..7, i ~ j iff i XOR j is a
# power of two.  Vertices of Q3 are placed in the order 0,1,2,3,4,5,6,7; each is
# chosen among the common neighbours (in G) of the images of its already placed
# cube-neighbours.  No bitsets, no use of the K_{4,4}-minus-matching description.
# Usage: python3 -I verC.py graph.txt [--count]
#   default: stop at the first embedding (exit code 2 if found, 0 if Q3-free)
#   --count: count all embeddings (each copy of Q3 gives 48 = |Aut(Q3)| embeddings)
import sys

def load(fn):
    with open(fn) as f:
        tok = f.read().split()
    n, m = int(tok[0]), int(tok[1])
    vals = list(map(int, tok[2:]))
    if len(vals) != 2 * m:
        raise SystemExit("edge count mismatch: header says %d, file has %d numbers" % (m, len(vals)))
    adj = [set() for _ in range(n)]
    for k in range(m):
        u, v = vals[2 * k], vals[2 * k + 1]
        if not (0 <= u < n and 0 <= v < n):
            raise SystemExit("vertex out of range")
        if u == v:
            raise SystemExit("loop")
        if v in adj[u]:
            raise SystemExit("duplicate edge %d %d" % (u, v))
        adj[u].add(v)
        adj[v].add(u)
    return n, m, adj

CUBE_ADJ = {i: [j for j in range(8) if bin(i ^ j).count("1") == 1] for i in range(8)}
ORDER = list(range(8))
EARLIER = {i: [j for j in CUBE_ADJ[i] if j < i] for i in range(8)}

def search(n, adj, count_all):
    img = [None] * 8
    used = set()
    total = 0

    def rec(k):
        nonlocal total
        if k == 8:
            total += 1
            return not count_all
        if k == 0:
            cand = range(n)
        else:
            nb = EARLIER[k]
            cand = set(adj[img[nb[0]]])
            for j in nb[1:]:
                cand &= adj[img[j]]
        for w in cand:
            if w in used:
                continue
            img[k] = w
            used.add(w)
            stop = rec(k + 1)
            used.discard(w)
            if stop:
                return True
        img[k] = None
        return False

    found = rec(0)
    return total, (list(img) if found and not count_all else None)

def main():
    fn = sys.argv[1]
    count_all = "--count" in sys.argv
    n, m, adj = load(fn)
    total, emb = search(n, adj, count_all)
    if count_all:
        print("n=%d m=%d embeddings=%d copies=%s" % (n, m, total, total / 48))
        sys.exit(0 if total == 0 else 2)
    if total:
        # double-check the embedding edge by edge
        for i in range(8):
            for j in CUBE_ADJ[i]:
                assert emb[j] in adj[emb[i]]
        assert len(set(emb)) == 8
        print("Q3 FOUND n=%d m=%d embedding %s" % (n, m, emb))
        sys.exit(2)
    print("PASS n=%d m=%d Q3-free" % (n, m))
    sys.exit(0)

if __name__ == "__main__":
    main()
