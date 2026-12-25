# Literal brute force from the definition: count sets A ⊆ [0, L] with 0 ∈ A, |A| = m,
# such that at most one integer n has two or more representations n = a + b, a <= b in A.
# (Every translation class of m-sets of diameter <= L is counted exactly once.)
import sys
from collections import Counter
def count(m, L):
    tot = 0
    def ok(A):
        c = Counter(A[i] + A[j] for i in range(len(A)) for j in range(i, len(A)))
        return sum(1 for v in c.values() if v > 1) <= 1
    def rec(A):
        nonlocal tot
        if len(A) == m:
            tot += 1; return
        for x in range(A[-1] + 1, L + 1):
            B = A + [x]
            if ok(B): rec(B)
    rec([0]); return tot
if __name__ == "__main__":
    m, L = int(sys.argv[1]), int(sys.argv[2])
    print(count(m, L))
