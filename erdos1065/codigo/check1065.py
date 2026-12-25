# Third, pure-Python check of the #1065 window counts: primes p in (N, N+H] by Miller-Rabin
# (first 12 prime bases, deterministic below 3.3e24), then the classification from the definition:
# A1 iff p-1 = 2^k*q with q prime (k >= 0); A2 iff p-1 = 2^k*3^l*q with q prime (k,l >= 0).
import sys
def isprime(n):
    if n < 2: return False
    P = [2,3,5,7,11,13,17,19,23,29,31,37]
    for q in P:
        if n % q == 0: return n == q
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in P:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
def in_A1(p):  # exists k >= 0, q prime with p = 2^k q + 1
    n = p - 1; k = 0
    while n % 2 == 0:
        if isprime(n): return True   # q = n (n = 2 allowed)
        n //= 2; k += 1
    return isprime(n)
def in_A2(p):
    n = p - 1
    t = n
    # try all 2^k 3^l dividing p-1
    k2 = 1
    while n % k2 == 0:
        k3 = 1
        while n % (k2 * k3) == 0:
            if isprime(n // (k2 * k3)): return True
            k3 *= 3
        k2 *= 2
    return False
N, H = int(sys.argv[1]), int(sys.argv[2])
c = a1 = a2 = 0
for p in range(N + 1, N + H + 1):
    if isprime(p):
        c += 1; a1 += in_A1(p); a2 += in_A2(p)
print(N, H, c, a1, a2)
