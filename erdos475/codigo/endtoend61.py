"""End-to-end test of the p = 61 proof pipeline (lane W6-03), pure Python.
For random sets T of F_61^* with |T| <= 53 it applies, exactly as in the proof:
 zero-sum reduction T -> S, quadratic-residue normalisation S -> c, (A, B),
 search for a partition i with a walk of A in U_i and of B in W_i, gluing,
 unscaling and undoing the reduction; the final ordering of T is checked
 directly against the definition. Usage: python3 -I endtoend61.py parts_file n_tests seed
"""
import random, sys
p = 61
Q = {x * x % p for x in range(1, p)}
N = set(range(1, p)) - Q
assert (p - 1) in Q and 2 in N and len(Q) == 30
parts = [int(l, 16) for l in open(sys.argv[1]) if l.strip()]
U = [{v for v in range(2, p) if (m >> v) & 1} for m in parts]
W = [set(range(2, p)) - u for u in U]
inv = lambda x: pow(x, p - 2, p)

def valid(order, T):
    if sorted(order) != sorted(T):
        return False
    s, seen = 0, set()
    for x in order:
        s = (s + x) % p
        if s in seen:
            return False
        seen.add(s)
    return True

def walk(X, region, tries=30, limit=20000):
    X = list(X)
    for _ in range(tries):
        random.shuffle(X)
        out, used, sums = [], set(), set()
        cnt = [0]
        def rec(s):
            if len(out) == len(X) - 1:
                last = [x for x in X if x not in used][0]
                out.append(last)
                return True
            cnt[0] += 1
            if cnt[0] > limit:
                return False
            for x in X:
                if x in used:
                    continue
                ns = (s + x) % p
                if ns in region and ns not in sums:
                    used.add(x); sums.add(ns); out.append(x)
                    if rec(ns):
                        return True
                    used.discard(x); sums.discard(ns); out.pop()
            return False
        if rec(0):
            return out
    return None

fallback = 0
def direct(T, tries=500, limit=200000):
    T = list(T)
    for _ in range(tries):
        random.shuffle(T); out, used, sums = [], set(), set(); cnt = [0]
        def rec(s):
            if len(out) == len(T): return True
            cnt[0] += 1
            if cnt[0] > limit: return False
            for x in T:
                if x in used: continue
                t = (s + x) % p
                if t in sums: continue
                used.add(x); sums.add(t); out.append(x)
                if rec(t): return True
                used.discard(x); sums.discard(t); out.pop()
            return False
        if rec(0): return out
    return None

def order_zero_sum(S):
    S = set(S); S0 = set(S)
    t = sum(x for x in S if x in Q) % p
    c = 1
    if t in N or (t == 0 and not (S & Q)):
        c = 2
        S = {2 * x % p for x in S}
        t = sum(x for x in S if x in Q) % p
    X = {x for x in S if x in Q}
    Y = {(-x) % p for x in S if x in N}
    assert sum(X) % p == t and sum(Y) % p == t
    if t == 0:
        a = min(X)
        X = X - {a}
        Y = Y | {(-a) % p}
        t = (-a) % p
    assert t in Q
    ci = inv(t)
    A = {ci * x % p for x in X}
    B = {ci * y % p for y in Y}
    assert A <= Q and B <= (N | {1}) and sum(A) % p == 1 and sum(B) % p == 1
    for i in range(len(U)):
        wa = walk(A, U[i])
        if wa is None:
            continue
        wb = walk(B, W[i])
        if wb is None:
            continue
        glued = wa + [(-b) % p for b in reversed(wb)]
        cc = c * ci % p                      # glued orders cc*S_original
        back = inv(cc)
        return [back * x % p for x in glued]
    # no common partition: only the 30 listed exceptions (B = N u {1}) should get here
    global fallback
    fallback += 1
    print("fallback: |A|=%d |B|=%d B==N1: %s" % (len(A), len(B), B == (N | {1})))
    return direct(sorted(S0))

def order_any(T):
    T = set(T)
    s = sum(T) % p
    if s == 0:
        return order_zero_sum(T)
    X = T | {0}
    a = next(x for x in X if (x - s) % p not in X)
    b = (a - s) % p
    S = (T - {a}) | {b} if a != 0 else T | {b}
    assert sum(S) % p == 0 and 0 not in S
    o = order_zero_sum(S)
    if o is None:
        return None
    j = o.index(b)
    o = o[j:] + o[:j]
    o[0] = a
    if a == 0:
        o = o[1:]
    return o

random.seed(int(sys.argv[3]))
ntest = int(sys.argv[2]); bad = 0; fails = 0
for it in range(ntest):
    size = random.choice(list(range(1, 9)) + list(range(9, 46, 3)) + list(range(46, 54)))
    T = random.sample(range(1, p), size)
    o = order_any(T)
    if o is None:
        fails += 1
        print("no common partition found (search) for", sorted(T))
    elif not valid(o, T):
        bad += 1
        print("INVALID", sorted(T), o)
# targeted: the 30 exceptional zero-sum sets A u N u {-1}, scaled by random units
if len(sys.argv) > 4:
    for line in open(sys.argv[4]):
        if line.startswith("exception A="):
            A = eval(line.split("=")[1].split(" pattern")[0])
            c = random.randrange(1, p)
            T = [c * x % p for x in set(A) | N | {p - 1}]
            o = order_any(T)
            ntest += 1
            if o is None: fails += 1; print("targeted: none", A)
            elif not valid(o, T): bad += 1; print("targeted INVALID", A)
print(f"tests={ntest} invalid={bad} search_failures={fails} fallbacks={fallback}")
