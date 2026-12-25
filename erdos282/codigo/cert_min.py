# cert_min.py A b : numeradores del algoritmo voraz impar para A/b (b impar, 2b>3A), por el lema 3 (i)
import sys
from math import gcd
def run(A, b, K):  # devuelve la sucesion, o el divisor m que falta en K
    y, a, out = b % K, A, [A]
    while a > 1:
        if K % (2 * a): return 2 * a
        r = y % (2 * a); c = a - r if r < a else 3 * a - r
        if K % (a * c): return a * c
        u = y % (a * c); g = gcd(c, (u * (u + c) % (a * c)) // a); d = a * g
        if K % d: return d
        z = y * (y + c) % K; assert z % d == 0
        y, K, a = z // d, K // d, c // g; out.append(a)
    return out
A, b = int(sys.argv[1]), int(sys.argv[2]); assert b % 2 and gcd(A, b) == 1 and 2 * b > 3 * A
P, dep = 64, 8
while True:
    ps = [p for p in range(2, P + 1) if all(p % q for q in range(2, int(p ** .5) + 1))]
    K = 1
    for p in ps:
        e = 1
        while p ** (e + 1) <= 2 * P: e += 1
        K *= p ** (e * dep)
    s = run(A, b, K)
    if isinstance(s, list): print(b, len(s), ",".join(map(str, s))); break
    for p in ps:
        while s % p == 0: s //= p
    if s > 1: P *= 2      # falta un primo mayor que P
    else: dep *= 2        # falta exponente
