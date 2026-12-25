"""verify711.py -- literal check, from the definition of Erdos #711, for given
starting points: f(n,m) = least L such that the open interval (m, m+L) contains
distinct a_1..a_n with k | a_k.  For each m it computes f(n,m) by trying
L = n+1, n+2, ... with a maximum bipartite matching (augmenting paths), and it
prints a Hall obstruction (a set S of moduli whose multiples in the longest
deficient interval occupy fewer than |S| positions).
usage: python3 -I verify711.py n m [m ...]
"""
import sys


def max_matching(n, lo, hi):
    # integers x with lo < x < hi; moduli 1..n
    xs = list(range(lo + 1, hi))
    adj = {k: [x for x in xs if x % k == 0] for k in range(1, n + 1)}
    match_x = {}

    def aug(k, seen):
        for x in adj[k]:
            if x in seen:
                continue
            seen.add(x)
            if x not in match_x or aug(match_x[x], seen):
                match_x[x] = k
                return True
        return False

    size = 0
    for k in range(n, 0, -1):
        if aug(k, set()):
            size += 1
    return size, adj, match_x


def hall_set(n, adj, match_x):
    # Konig: moduli reachable from an unmatched modulus by alternating paths
    matched_k = {k: x for x, k in match_x.items()}
    start = [k for k in range(1, n + 1) if k not in matched_k]
    S, X, stack = set(start), set(), list(start)
    while stack:
        k = stack.pop()
        for x in adj[k]:
            if x not in X:
                X.add(x)
                k2 = match_x[x]          # every reachable x is matched (max matching)
                if k2 not in S:
                    S.add(k2)
                    stack.append(k2)
    return sorted(S), sorted(X)


def f(n, m):
    L = n + 1
    while True:
        size, _, _ = max_matching(n, m, m + L)
        if size == n:
            return L
        L += 1


def main():
    n = int(sys.argv[1])
    for ms in sys.argv[2:]:
        m = int(ms)
        L = f(n, m)
        size, adj, mx = max_matching(n, m, m + L - 1)
        S, X = hall_set(n, adj, mx)
        assert len(X) < len(S) and all(all(x in X for x in adj[k]) for k in S)
        print("n=%d m=%d f(n,m)=%d ; in (m, m+%d) max matching %d < %d ; Hall set S=%s has multiples only at offsets %s (from m)"
              % (n, m, L, L - 1, size, n, S, [x - m for x in X]))


if __name__ == "__main__":
    main()
