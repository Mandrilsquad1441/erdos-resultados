"""Independent pure-Python check of witness graphs (graph6, complements H).
For each H on n vertices and given r: builds G = complement(H) explicitly and
checks, from the definition, that G has no K_{r,r}: for every r-subset A of V,
the common G-neighbourhood of A has at most r-1 vertices.  Also prints e(G).
Also checks that the witness is tight in the weak sense that deleting any
single edge of H (adding it to G) creates a K_{r,r} (so the test can fail).
usage: python3 -I verify_witness.py r file.g6 [maxgraphs]"""
import sys, itertools
def parse(s):
    s = s.strip(); n = ord(s[0]) - 63; bits = []
    for ch in s[1:]:
        v = ord(ch) - 63
        bits += [(v >> k) & 1 for k in range(5, -1, -1)]
    E = []; p = 0
    for j in range(1, n):
        for i in range(j):
            if bits[p]: E.append((i, j))
            p += 1
    return n, E
def has_krr(n, Gadj, r):
    full = (1 << n) - 1
    # DFS over r-sets A in increasing order with common neighbourhood mask
    def rec(start, k, common):
        if bin(common).count('1') < r: return False
        if k == r: return True
        for v in range(start, n - (r - k) + 1):
            if rec(v + 1, k + 1, common & Gadj[v]): return True
        return False
    return rec(0, 0, full)
def main():
    r = int(sys.argv[1]); fn = sys.argv[2]
    lim = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
    ok = 0; cnt = 0
    for line in open(fn):
        if not line.strip(): continue
        cnt += 1
        if cnt > lim: break
        n, E = parse(line)
        Hset = set(E)
        Gadj = [0] * n
        for i in range(n):
            for j in range(n):
                if i != j and (min(i, j), max(i, j)) not in Hset: Gadj[i] |= 1 << j
        eG = sum(bin(x).count('1') for x in Gadj) // 2
        free = not has_krr(n, Gadj, r)
        # tightness: re-adding any H-edge to G must create K_{r,r}
        tight = True
        for (i, j) in E:
            Gadj[i] |= 1 << j; Gadj[j] |= 1 << i
            if not has_krr(n, Gadj, r): tight = False
            Gadj[i] &= ~(1 << j); Gadj[j] &= ~(1 << i)
        print(f"n={n} r={r} e(H)={len(E)} e(G)={eG} Krr_free={free} every_H_edge_needed={tight}")
        ok += free
    print(f"SUMMARY {fn}: {ok}/{min(cnt,lim)} K_{{r,r}}-free")
main()
