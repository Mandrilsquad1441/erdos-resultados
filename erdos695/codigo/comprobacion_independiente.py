# coordinator's own check for #695 (written without reading the lane's verifier).
# each line: a chain q1<...<qh.  Checks: strictly increasing, q_{i+1} = 1 mod q_i, every term prime.
# Primality: strong Miller-Rabin to the first 13 prime bases (deterministic below 3.3e24, which covers every
# term here), plus a Pocklington certificate built from the chain itself: q_{i+1}-1 = c*q_i with q_i > sqrt(q_{i+1})
# certified prime, so a^(q_{i+1}-1) = 1 and gcd(a^c - 1, q_{i+1}) = 1 proves q_{i+1} prime.
import sys
from math import gcd, isqrt
def mr(n):
    if n < 2: return False
    sp = [2,3,5,7,11,13,17,19,23,29,31,37,41]
    for p in sp:
        if n % p == 0: return n == p
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in sp:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
def pock(q, p):
    # q-1 = c*p, p prime, p > sqrt(q)-1  =>  find a with a^(q-1)=1, gcd(a^c-1,q)=1
    c = (q - 1) // p
    if (q - 1) % p or (p + 1) ** 2 <= q: return None
    for a in range(2, 200):
        if pow(a, q - 1, q) == 1 and gcd(pow(a, c, q) - 1, q) == 1: return a
    return None
pub = {24: 102340420623911299, 26: 11989855155001502477, 27: 167857972170021034679, 28: 3506325202899107096567}
for line in open(sys.argv[1]):
    c = [int(x) for x in line.split()]
    if not c: continue
    h = len(c)
    inc = all(c[i] < c[i+1] for i in range(h - 1))
    cong = all((c[i+1] - 1) % c[i] == 0 for i in range(h - 1))
    prime = all(mr(q) for q in c)
    cert = c[0] == 2 and all(pock(c[i+1], c[i]) is not None or (c[i+1] < 10**6 and all(c[i+1] % d for d in range(2, isqrt(c[i+1]) + 1))) for i in range(h - 1))
    note = f' public bound {pub[h]} -> ratio {pub[h]/c[-1]:.3f}' if h in pub else ''
    print(f'h={h} last={c[-1]} increasing={inc} congruences={cong} MR13={prime} pocklington_chain={cert}{note}')
