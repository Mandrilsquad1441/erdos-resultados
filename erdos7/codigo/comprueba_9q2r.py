#!/usr/bin/env python3
"""Checks, against a table of computed values with columns M,u:
  - Theorem 1:     u(9 q^2 r)  = 5q^2 r - 9q^2 - 9qr - 9r + 7q + 7,
  - Conjecture 5:  u(27 q^2 r) = 14q^2 r - 27q^2 - 27qr - 27r + 25q + 25,
  - the same pattern u(3^a q^2 r) = L q^2 r - n(q^2 + qr + r) + (n-2)(q+1), n = 3^a, L = (n+1)/2,
    for a = 1 (inside Fang's exclusive range) and a = 4 (where it fails; differences printed),
  - Fang's u(9qr) = 5qr - 9q - 9r + 7,
where q, r are distinct primes >= 5.  Usage: python3 -I comprueba_9q2r.py table.csv"""
import sys, csv
def fac(n):
    f = {}; p = 2
    while p * p <= n:
        while n % p == 0: f[p] = f.get(p, 0) + 1; n //= p
        p += 1
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
res = {a: [0, []] for a in (1, 2, 3, 4)}; ok2 = bad2 = 0
for row in csv.DictReader(open(sys.argv[1])):
    M, u = int(row["M"]), int(row["u"]); f = fac(M); a = f.get(3, 0)
    o = sorted(p for p in f if p != 3)
    if a == 0 or len(o) != 2 or min(o) < 5: continue
    if sorted(f[p] for p in o) == [1, 2] and a in res:
        q = [p for p in o if f[p] == 2][0]; r = [p for p in o if f[p] == 1][0]
        n = 3 ** a; L = (n + 1) // 2
        v = L*q*q*r - n*(q*q + q*r + r) + (n - 2)*(q + 1)
        if v == u: res[a][0] += 1
        else: res[a][1].append((M, q, r, u - v))
    elif a == 2 and [f[p] for p in o] == [1, 1]:
        q, r = o; v = 5*q*r - 9*q - 9*r + 7
        if v == u: ok2 += 1
        else: bad2 += 1
names = {1: "u(3q^2r)  (Fang T2 range)", 2: "u(9q^2r)  Theorem 1", 3: "u(27q^2r) Conjecture 5", 4: "u(81q^2r) same pattern"}
for a in (1, 2, 3, 4):
    print(names[a] + ": cases", res[a][0] + len(res[a][1]), "agree", res[a][0], "differ (M,q,r,u-formula)", res[a][1][:8])
print("u(9qr) Fang: cases", ok2 + bad2, "agree", ok2)
