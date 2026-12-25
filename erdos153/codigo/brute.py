# brute.py -- literal brute force for small n: every n-subset of {0..D} that
# contains 0 and D, for every D up to the cutoff, is tested directly from the
# definitions (Sidon: all pair sums a_i+a_j, i<=j, distinct; S = sum of squared
# gaps of the sorted distinct sums).  No pruning other than the diameter
# cutoff L(t-1,2D) <= U, where U is the best value found for that n.
import itertools, sys

def L(m, s):
    q, r = divmod(s, m)
    return (m - r) * q * q + r * (q + 1) ** 2

def run(n, U):
    t = n * (n + 1) // 2
    best = None; arg = []
    D = n * (n - 1) // 2
    while L(t - 1, 2 * D) <= U:
        for mid in itertools.combinations(range(1, D), n - 2):
            A = (0,) + mid + (D,)
            s = [A[i] + A[j] for i in range(n) for j in range(i, n)]
            if len(set(s)) != t:
                continue
            s.sort()
            S = sum((s[i + 1] - s[i]) ** 2 for i in range(t - 1))
            if best is None or S < best:
                best = S; arg = [A]
            elif S == best:
                arg.append(A)
        D += 1
    return best, arg, D - 1

if __name__ == "__main__":
    # U: an upper bound used only for the cutoff; it must be >= the true minimum
    # (checked below: the minimum found must be <= U, otherwise the run is invalid).
    claims = {3: 8, 4: 18, 5: 42, 6: 74, 7: 126, 8: 198}
    for n in sorted(claims):
        U = claims[n]
        best, arg, Dmax = run(n, U)
        assert best is not None and best <= U
        print(f"n={n} min S={best} (searched D<= {Dmax}); minimizers incl. reflections: {arg}", flush=True)
