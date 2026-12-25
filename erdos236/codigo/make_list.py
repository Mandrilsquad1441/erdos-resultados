# make_list.py B_out THR : writes "n f k-list" for all N-lines with f >= THR, recomputing f with Miller-Rabin
import sys
def mr(n):
    if n < 2: return False
    for p in (2, 3, 5, 7, 11, 13):
        if n % p == 0: return n == p
    d = n - 1; s = 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2, 3, 5, 7, 11, 13):          # deterministic below 3.47e12
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
thr = int(sys.argv[2]); bad = 0
rows = sorted((int(l.split()[1]), int(l.split()[2])) for l in open(sys.argv[1]) if l.startswith('N '))
print("# n f(n) exponentes k con n-2^k primo  (todo n <= 10^12 con f(n) >= %d; recalculado con Miller-Rabin)" % thr)
for n, f in rows:
    if f < thr: continue
    ks = [k for k in range(n.bit_length()) if (1 << k) < n and mr(n - (1 << k))]
    if len(ks) != f: bad += 1
    print(n, f, ",".join(map(str, ks)))
print("# mismatches", bad)
