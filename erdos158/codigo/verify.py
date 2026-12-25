#!/usr/bin/env python3
# verify.py -- checker written from the definition only (standard library).
# B_2[2]: every integer n has at most two representations n = a + a' with a <= a', a, a' in A.
# 1) brute force without any pruning: L(k) for k <= KB (all subsets of {0..L} containing 0 and L)
# 2) checks every set listed in the files given on the command line (lines "SOL k=.. L=.. [..]")
# 3) negative controls
import sys, itertools, collections
def reps(A):
    c = collections.Counter()
    A = sorted(A)
    for i, x in enumerate(A):
        for y in A[i:]:
            c[x + y] += 1
    return c
def is_b22(A):
    return len(set(A)) == len(A) and max(reps(A).values()) <= 2
def brute_L(k, cap=40):
    if k == 1: return 0, [(0,)]
    for L in range(k - 1, cap):
        sols = [ (0,) + mid + (L,) for mid in itertools.combinations(range(1, L), k - 2) if is_b22((0,) + mid + (L,)) ]
        if sols: return L, sols
def canon(A):
    L = max(A); B = tuple(sorted(L - x for x in A)); return min(tuple(A), B)
if __name__ == "__main__":
    KB = 10
    expect = [0, 1, 2, 3, 5, 7, 10, 13, 17, 21, 26, 30, 36, 43, 50, 57, 66]
    cnt_expect = [1, 1, 1, 1, 2, 3, 7, 7, 17, 14, 10, 3, 1, 9, 2, 1, 2]
    for k in range(1, KB + 1):
        L, sols = brute_L(k)
        cs = {canon(s) for s in sols}
        print(f"brute k={k}: L={L} canonical optimal sets={len(cs)}", "OK" if (L == expect[k-1] and len(cs) == cnt_expect[k-1]) else "MISMATCH")
        assert L == expect[k-1] and len(cs) == cnt_expect[k-1]
    # negative controls
    assert not is_b22([0, 1, 2, 3, 4])            # 4 = 0+4 = 1+3 = 2+2
    assert not is_b22([0, 1, 2, 3, 4, 5, 6])
    assert is_b22([0, 1, 2, 3]) and is_b22([0, 1, 2, 3, 5, 7])
    print("negative controls OK")
    bad = 0; allseen = {}
    for fn in sys.argv[1:]:
        seen = {}
        for line in open(fn):
            if not line.startswith("SOL"): continue
            p = line.split()
            k = int(p[1].split('=')[1]); L = int(p[2].split('=')[1]); A = eval(p[3])
            ok = (len(A) == k and A == sorted(A) and A[0] == 0 and A[-1] == L and is_b22(A))
            mx = max(reps(A).values())
            if not ok: bad += 1
            seen.setdefault((k, L), set()).add(canon(A))
        for kk, vv in seen.items(): allseen.setdefault(kk, set()).update(vv)
        for (k, L), s in sorted(seen.items()):
            print(f"{fn}: k={k} span={L}: {len(s)} canonical sets, all B_2[2]: {'yes' if not bad else 'NO'}")
            if len(s) <= 12:
                for A in sorted(s): print("   ", list(A))
    # 4) L(19) >= 77: a 19-point set of span 76 would be S u {76} with S an optimal 18-point set
    #    (span 75, min 0).  Test every optimal 18-point set read above and its mirror.
    for (k, L), s in sorted(allseen.items()):
        if (k, L) == (18, 75):
            for A in sorted(s):
                for B in (list(A), sorted(75 - x for x in A)):
                    if is_b22(B + [76]): bad += 1; print("EXTENDS:", B)
                    x = 76
                    while not is_b22(B + [x]): x += 1
                    print(f"    {B}: S+[76] is B_2[2]: {is_b22(B + [76])}; least x>75 with S+[x] B_2[2]: {x}")
    print("ALL CHECKS PASS" if not bad else "FAILURES")
    sys.exit(1 if bad else 0)
