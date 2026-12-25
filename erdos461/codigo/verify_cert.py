import sys
def crt(res):
    n, M = 0, 1
    for r, m in res:
        k = ((r - n) * pow(M, -1, m)) % m
        n += M * k; M *= m
    return n, M
def primes_below(t): return [p for p in range(2, t) if all(p % d for d in range(2, int(p**0.5) + 1))]
def smooth_part(m, t):
    s = 1
    for p in primes_below(t):
        while m % p == 0: m //= p; s *= p
    return s
line = sys.argv[1]
t = int(line.split()[0].split('=')[1])
res = []
for tok in line.split('residues:')[1].split():
    p, pk, r = map(int, tok.split(':')); res.append((r, pk))
n, M = crt(res)
labels = [smooth_part(n + i, t) for i in range(1, t + 1)]
print("t=%d n=%d digits=%d f=%d" % (t, n, len(str(n)), len(set(labels))))
