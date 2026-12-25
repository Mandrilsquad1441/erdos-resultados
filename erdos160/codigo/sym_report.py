# For each colouring file: is there a permutation pi of colours with c(N+1-x) = pi(c(x)) for all x?
# If so, report pi (as pairs swapped) and whether it is an involution; also colour class sizes.
import sys
from collections import Counter
for fn in sys.argv[1:]:
    s = open(fn).read().strip()
    c = [int(t) for t in s.split()] if ' ' in s else [int(ch, 36) for ch in s]
    N = len(c); pi = {}; ok = True
    for x in range(N):
        a, b = c[x], c[N - 1 - x]
        if pi.setdefault(a, b) != b: ok = False
    if ok and len(set(pi.values())) != len(pi): ok = False
    if not ok:
        print(f"{fn}: N={N} no reflection symmetry"); continue
    inv = all(pi[pi[a]] == a for a in pi)
    swaps = sorted({tuple(sorted((a, pi[a]))) for a in pi if pi[a] != a})
    print(f"{fn}: N={N} c(N+1-x)=pi(c(x)), pi involution={inv}, swapped pairs={swaps}, fixed={sorted(a for a in pi if pi[a]==a)}, class sizes={sorted(Counter(c).values(), reverse=True)}")
