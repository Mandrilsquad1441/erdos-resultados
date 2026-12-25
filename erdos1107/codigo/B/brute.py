# brute.py -- literal brute force in Python (independent of both C programs).
# usage: python3 brute.py r N dumpfile
# Computes for n < N the minimal number of r-full summands (capped at r+2)
# and compares it byte-for-byte with the dump written by verifyB --dump.
import sys
r = int(sys.argv[1]); N = int(sys.argv[2]); dump = sys.argv[3]
def is_rfull(m):
    p = 2
    while p * p <= m:
        if m % p == 0:
            e = 0
            while m % p == 0:
                m //= p; e += 1
            if e < r:
                return False
        p += 1
    return m == 1
L = [m for m in range(1, N) if is_rfull(m)]
cap = r + 2
best = [0] * N
for n in range(1, N):
    b = cap
    for c in L:
        if c > n: break
        v = best[n - c] + 1
        if v < b:
            b = v
            if b == 1: break
    best[n] = b
d = open(dump, 'rb').read()
if len(d) < N:
    print("dump too short", len(d)); sys.exit(1)
bad = [n for n in range(N) if d[n] != best[n]]
print("python brute r=%d N=%d: %d r-full numbers < N; mismatches with verifyB dump: %d" % (r, N, len(L), len(bad)))
print("exceptions (not sums of <= %d) below N:" % (r + 1), [n for n in range(1, N) if best[n] > r + 1][:60])
if bad: print("first mismatches:", bad[:20]); sys.exit(1)
