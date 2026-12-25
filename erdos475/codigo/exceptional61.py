"""Lane W6-03, p = 61: third, independent check (pure Python).
(1) Exact (exhaustive) success pattern, on the 5 partitions, of every A subset Q with
    sum(A) = 1 and |A| <= 7.
(2) The sets A that fail exactly in BOTH partitions 3 and 4 (the only partitions in which
    B* = N u {1} has a walk) are listed; for each with -1 not in A, a valid ordering of the
    zero-sum set A u N u {-1} is found directly and checked against the definition.
(3) Walks of B* in W_3 and W_4 are exhibited and checked.
(4) A valid ordering of the whole of F_61^* is found and checked.
Usage: python3 -I exceptional61.py parts_file
"""
import sys, random, itertools
p = 61
Q = sorted({x * x % p for x in range(1, p)}); N = sorted(set(range(1, p)) - set(Q))
assert len(Q) == 30 and (p - 1) in Q and 2 in N
parts = [int(l, 16) for l in open(sys.argv[1]) if l.strip()]
U = [frozenset(v for v in range(2, p) if (m >> v) & 1) for m in parts]
W = [frozenset(range(2, p)) - u for u in U]

def walk_exact(X, region):
    """exhaustive: ordering of X whose partial sums except the last are distinct and in region"""
    X = list(X); n = len(X); out = []
    def rec(used, s, sums):
        if len(out) == n - 1:
            out.append(next(x for i, x in enumerate(X) if not used >> i & 1)); return True
        for i, x in enumerate(X):
            if used >> i & 1: continue
            t = (s + x) % p
            if t in region and t not in sums:
                out.append(x); sums.add(t)
                if rec(used | 1 << i, t, sums): return True
                out.pop(); sums.discard(t)
        return False
    return out if rec(0, 0, set()) else None

def check_walk(w, X, region):
    if sorted(w) != sorted(X): return False
    s, seen = 0, set()
    for k, x in enumerate(w):
        s = (s + x) % p
        if k < len(w) - 1:
            if s not in region or s in seen: return False
            seen.add(s)
    return s == 1

def valid(order, T):
    if sorted(order) != sorted(T): return False
    s, seen = 0, set()
    for x in order:
        s = (s + x) % p
        if s in seen: return False
        seen.add(s)
    return True

def find_order(T, seed=1, tries=2000, limit=200000):
    rng = random.Random(seed); T = list(T); tot = sum(T) % p
    for _ in range(tries):
        rng.shuffle(T); out = []; sums = set(); used = set(); cnt = [0]
        def rec(s):
            if len(out) == len(T): return True
            cnt[0] += 1
            if cnt[0] > limit: return False
            for x in T:
                if x in used: continue
                t = (s + x) % p
                if t in sums: continue
                if t == tot and len(out) < len(T) - 1: continue
                used.add(x); sums.add(t); out.append(x)
                if rec(t): return True
                used.discard(x); sums.discard(t); out.pop()
            return False
        if rec(0) and valid(out, T): return list(out)
    return None

fam = [A for r in range(1, 8) for A in itertools.combinations(Q, r) if sum(A) % p == 1]
print("A subsets of Q with sum 1 and size <= 7:", len(fam))
exc = []
from collections import Counter
cnt = Counter()
for A in fam:
    pat = 0
    for i in range(len(U)):
        w = walk_exact(A, U[i])
        if w is not None:
            assert check_walk(w, A, U[i]); pat |= 1 << i
    cnt[(len(A), pat)] += 1
    if not (pat >> 3 & 1) and not (pat >> 4 & 1): exc.append((A, pat))
for k in sorted(cnt): print("exact pattern size %d pat %d count %d" % (k[0], k[1], cnt[k]))
print("A failing exactly in both U_3 and U_4:", len(exc))
Bstar = N + [1]
for i in (3, 4):
    w = walk_exact(Bstar, W[i]) if False else None
    # B* has 31 elements: exhaustive is too slow, use randomized search + checker
    rng = random.Random(i)
    for _ in range(200):
        X = Bstar[:]; rng.shuffle(X); out = []; sums = set(); used = set(); c = [0]
        def rec(s):
            if len(out) == len(X) - 1:
                out.append(next(x for x in X if x not in used)); return True
            c[0] += 1
            if c[0] > 100000: return False
            for x in X:
                if x in used: continue
                t = (s + x) % p
                if t in W[i] and t not in sums:
                    used.add(x); sums.add(t); out.append(x)
                    if rec(t): return True
                    used.discard(x); sums.discard(t); out.pop()
            return False
        if rec(0) and check_walk(out, Bstar, W[i]):
            print("B* walk in W_%d:" % i, out); break
    else:
        print("no B* walk found in W_%d" % i)
bad = 0
for A, pat in exc:
    if (p - 1) in A:
        print("exception", A, "contains -1: pair cannot arise from a set"); continue
    S = sorted(set(A) | set(N) | {p - 1})
    assert len(S) == len(A) + 31 and sum(S) % p == 0
    o = find_order(S, seed=len(A))
    if o is None: bad += 1; print("NO ORDER FOUND", A)
    else: print("exception A=%s pattern %d: S=A u N u {-1}, |S|=%d, ordering %s" % (A, pat, len(S), o))
full = find_order(list(range(1, p)), seed=7)
print("ordering of F_61^*:", full, "valid:", full is not None and valid(full, list(range(1, p))))
print("exceptions without direct ordering:", bad)
