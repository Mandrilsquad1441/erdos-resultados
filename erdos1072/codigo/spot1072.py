# Spot check in pure Python (forward scan, Python integers, trial-division primality) of f(p) for given primes,
# compared with a table "p f".  Usage: spot1072.py table p1 p2 ...
import sys
tab = {}
for line in open(sys.argv[1]):
    p, f = line.split(); tab[int(p)] = int(f)
def isprime(n): return n > 1 and all(n % d for d in range(2, int(n**0.5) + 1))
bad = 0
for p in map(int, sys.argv[2:]):
    assert isprime(p)
    x, n = 1, 0
    while True:
        n += 1; x = x * n % p
        if x == p - 1: break
    ok = tab.get(p) == n; bad += not ok
    print(p, n, tab.get(p), 'OK' if ok else 'MISMATCH')
print('mismatches:', bad)
