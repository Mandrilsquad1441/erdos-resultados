# Literal brute force for g_3(n) = max{a+b+c-n : a,b,c>=1, a!b!c! | n!}, 0 <= n <= NB.
# Uses exact integer factorials and the remainder test, nothing else.
import sys
from math import factorial
NB = int(sys.argv[1]) if len(sys.argv) > 1 else 90
fact = [factorial(i) for i in range(NB + 1)]
res = []
for n in range(NB + 1):
    F = fact[n]
    best = None
    # a >= b >= c >= 1; a! | n! forces a <= max(n,1)
    for a in range(1, max(n, 1) + 1):
        if F % fact[a]:
            continue
        r1 = F // fact[a]
        for b in range(1, a + 1):
            if r1 % fact[b]:
                continue
            r2 = r1 // fact[b]
            for c in range(1, b + 1):
                if r2 % fact[c] == 0:
                    v = a + b + c - n
                    if best is None or v > best:
                        best = v
    res.append(best)
    print(n, best)
