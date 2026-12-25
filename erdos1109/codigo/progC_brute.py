# brute.py -- literal checks of f(N) for small N, straight from the definition.
# f(N) = max |A|, A subset of {1..N}, every a+b (a, b in A, a = b allowed) squarefree.
# (1) N <= 18: enumerate all 2^N subsets.
# (2) N <= LIM: plain backtracking over 1..N (no mod-4 or residue reduction).
# Prints the transition points a(k) = least N with f(N) >= k.
import sys

def sqfree(x):
    p = 2
    while p * p <= x:
        if x % (p * p) == 0:
            return False
        p += 1
    return True

def f_all_subsets(N):
    best = 0
    for mask in range(1 << N):
        A = [i + 1 for i in range(N) if mask >> i & 1]
        if len(A) <= best:
            continue
        if all(sqfree(a + b) for i, a in enumerate(A) for b in A[i:]):
            best = len(A)
    return best

def f_backtrack(N):
    best = [0]
    els = list(range(1, N + 1))
    def rec(start, chosen):
        if len(chosen) > best[0]:
            best[0] = len(chosen)
        if len(chosen) + (N - start) <= best[0]:
            return
        for i in range(start, N):
            x = els[i]
            if sqfree(2 * x) and all(sqfree(x + y) for y in chosen):
                chosen.append(x)
                rec(i + 1, chosen)
                chosen.pop()
                if len(chosen) + (N - i - 1) <= best[0]:
                    return
    rec(0, [])
    return best[0]

if __name__ == "__main__":
    LIM = int(sys.argv[1]) if len(sys.argv) > 1 else 120
    for N in range(1, 19):
        a, b = f_all_subsets(N), f_backtrack(N)
        assert a == b, (N, a, b)
    print("all-subsets == backtracking for N <= 18")
    prev, trans = 0, []
    vals = []
    for N in range(1, LIM + 1):
        v = f_backtrack(N)
        vals.append(v)
        if v > prev:
            trans.append(N)
            prev = v
    print("f(N), N=1..%d:" % LIM, " ".join(map(str, vals)))
    print("transitions a(k):", " ".join(map(str, trans)))
