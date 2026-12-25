# verify_lines.py -- checks lines "n g a b c" (any n): a+b+c = n+g, a>=b>=c>=1, a!b!c! | n!.
# Primes p with p*p <= n+g are checked directly with Legendre's formula; a larger prime p has
# v_p(x!) = floor(x/p) for x <= n+g, so it can only fail if p divides one of n+1..n+g
# (otherwise floor(a/p)+floor(b/p)+floor(c/p) <= floor((n+g)/p) = floor(n/p)); those are checked too.
import sys
from math import isqrt
def leg(m, p):
    e = 0
    while m:
        m //= p
        e += m
    return e
def primes_upto(L):
    s = bytearray([1]) * (L + 1); s[0:2] = b'\x00\x00'
    for i in range(2, isqrt(L) + 1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(L + 1) if s[i]]
lines = [list(map(int, l.split()[:5])) for l in open(sys.argv[1]) if l.strip() and l.split()[0].isdigit()]
P = primes_upto(isqrt(max(n + g for n, g, *_ in lines)) + 1)
bad = 0
for n, g, a, b, c in lines:
    S = n + g
    ok = (a + b + c == S) and a >= b >= c >= 1
    for p in P:
        if p * p > S or not ok: break
        if leg(a, p) + leg(b, p) + leg(c, p) > leg(n, p): ok = False
    for m in range(n + 1, S + 1):
        if not ok: break
        x = m
        for p in P:
            if p * p > x: break
            while x % p == 0: x //= p
        if x > 1 and x * x > S and leg(a, x) + leg(b, x) + leg(c, x) > leg(n, x): ok = False
    print(n, g, "OK" if ok else "FAIL")
    bad += not ok
print("checked", len(lines), "bad", bad)
