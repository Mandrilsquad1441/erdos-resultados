# sample_windows.py C_ventanas_1e12.txt : compares 9000 random odd n of the three windows with a direct Miller-Rabin count
import random, sys
def mr(n):
    if n < 2: return False
    for p in (2, 3, 5, 7, 11, 13):
        if n % p == 0: return n == p
    d = n - 1; s = 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2, 3, 5, 7, 11, 13):
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
f = lambda n: sum(mr(n - (1 << k)) for k in range(n.bit_length()) if (1 << k) < n)
W = {int(l.split()[1]): int(l.split()[2]) for l in open(sys.argv[1])}
wins = [(137438000001, 137440000000), (549755000001, 549757000000), (999998000001, 1000000000000)]
random.seed(7); bad = 0; tot = 0
for lo, hi in wins:
    for _ in range(3000):
        n = random.randrange(lo, hi + 1) | 1
        if n > hi: continue
        v = f(n); tot += 1
        if (v >= 8) != (n in W) or (v >= 8 and W[n] != v): bad += 1
print('sampled', tot, 'bad', bad, 'listed', len(W))
