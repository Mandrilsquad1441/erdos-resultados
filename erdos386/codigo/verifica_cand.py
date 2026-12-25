# Exact check of every CAND line printed by bloq3/bloq4 (standard library only):
# recomputes C(n,k) with math.comb and the product of all primes in [pa, pb] (trial division),
# and prints the pairs for which they are equal.
import sys, math, re
def isprime(m):
    if m < 2: return False
    d = 2
    while d * d <= m:
        if m % d == 0: return False
        d += 1
    return True
ok = []; bad = []
for fn in sys.argv[1:]:
    for line in open(fn):
        m = re.match(r'CAND n=(\d+) k=(\d+) primes (\d+)\.\.(\d+) len=(\d+)', line)
        if not m: continue
        n, k, pa, pb, ln = map(int, m.groups())
        ps = [p for p in range(pa, pb + 1) if isprime(p)]
        P = math.prod(ps)
        (ok if (len(ps) == ln and math.comb(n, k) == P) else bad).append((n, k))
print('exact solutions:', sorted(set(ok)), 'false candidates:', bad)
