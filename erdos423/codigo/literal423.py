# Literal definition of Hofstadter's sequence (Erdos 423): a(1)=1, a(2)=2, a(k) = least integer > a(k-1)
# that is a sum of at least two consecutive terms among a(1..k-1).  No sieve, no lemma:
# for each k every block sum of a(1..k-1) is recomputed from prefix sums.
import sys
K = int(sys.argv[1]) if len(sys.argv) > 1 else 1500
a = [1, 2]
while len(a) < K:
    pre = [0]
    for t in a: pre.append(pre[-1] + t)
    n = len(a); last = a[-1]; best = None
    for i in range(n):
        for j in range(i + 2, n + 1):       # block a[i..j-1], at least two terms
            s = pre[j] - pre[i]
            if s > last and (best is None or s < best): best = s
    a.append(best)
top = a[-1]
holes = sorted(set(range(1, top + 1)) - set(a))
for x in holes: print(x)
sys.stderr.write(f"terms={len(a)} last term={top} holes below it={len(holes)}\n")
