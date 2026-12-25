# check_witness.py -- independent check of explicit sets for Erdos #1109.
# For each line "k N e1 e2 ... ek" (k elements, max must equal N):
# checks distinctness, size, max, and that every a+b (a <= b) is squarefree,
# by full factorisation (trial division).  Negative control: replacing the
# smallest element by 9 must be rejected (9+9 = 18 is not squarefree).
import sys

def factor(x):
    f, p = {}, 2
    while p * p <= x:
        while x % p == 0:
            f[p] = f.get(p, 0) + 1
            x //= p
        p += 1
    if x > 1:
        f[x] = f.get(x, 0) + 1
    return f

def bad_sums(A):
    return [(a, b) for i, a in enumerate(A) for b in A[i:] if max(factor(a + b).values()) >= 2]

ok_all = True
for line in open(sys.argv[1]):
    t = line.split()
    if not t or t[0].startswith('#'):
        continue
    k, N, A = int(t[0]), int(t[1]), sorted(map(int, t[2:]))
    ok = len(A) == k and len(set(A)) == k and A[-1] == N and A[0] >= 1
    bs = bad_sums(A)
    ok = ok and not bs
    ctrl = sorted([9] + A[1:])
    ctrl_rejected = len(bad_sums(ctrl)) > 0
    ok_all = ok_all and ok and ctrl_rejected
    print("k=%d N=%d size=%d max=%d sums=%d nonsquarefree=%d control_rejected=%s -> %s"
          % (k, N, len(A), A[-1], k * (k + 1) // 2, len(bs), ctrl_rejected, "OK" if ok else "FAIL"))
print("ALL OK" if ok_all else "SOME FAILURE")
