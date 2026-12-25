# brute force: full trial-division factorisation of p-1 .. q for one witness (lane W11-01)
import math, sys
p = int(sys.argv[1])
def fac(n):
    f = []; d = 2
    while d * d <= n:
        while n % d == 0: f.append(d); n //= d
        d += 1 if d == 2 else 2
    if n > 1: f.append(n)
    return f
assert fac(p) == [p]
q = p + 1
while len(fac(q)) > 1: q += 1
g = q - p
adm = [n for n in range(p + 1, q) if max(fac(n)) < g]
print(p, q, g, adm)
