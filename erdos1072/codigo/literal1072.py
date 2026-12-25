# Literal check of f(p) = min{n >= 1 : p | n! + 1} with exact (non-modular) factorials, p < LIMIT.
import sys
LIMIT = int(sys.argv[1]); tab = {}
for fn in sys.argv[2:]:
    for line in open(fn):
        p, f = map(int, line.split()); tab.setdefault(fn, {})[p] = f
primes = [p for p in range(2, LIMIT) if all(p % d for d in range(2, int(p**0.5) + 1))]
fact = [1]
for n in range(1, LIMIT): fact.append(fact[-1] * n)   # exact n!
bad = 0
for p in primes:
    f = next(n for n in range(1, p) if (fact[n] + 1) % p == 0)
    for fn, t in tab.items():
        if t.get(p) != f: bad += 1; print('MISMATCH', fn, p, t.get(p), f)
for fn, t in tab.items():
    extra = [p for p in t if p < LIMIT and p not in set(primes)]
    if extra: bad += len(extra); print('NOT PRIME OR EXTRA', fn, extra[:5])
print('primes checked:', len(primes), 'max p:', primes[-1], 'mismatches:', bad)
