# (c) comparison with the Hardy-Littlewood prediction at the exact maximiser (m*, d*):
#   E = 2*C_d * sum_{p prime in [ceil(m/2), m-1]} 1/log(p+d)  /  pi(floor(m/2)),
#   C_d = C_2 * prod_{p | d, p>2} (p-1)/(p-2),  C_2 = twin prime constant.
# Also R(H)*log H/loglog H against e^gamma, and max_{d<=H} d/phi(d) against e^gamma loglog H.
# input: lines of m1 output.
import sys, re, math
import numpy as np
C2 = 0.6601618158468695739278121
EG = math.exp(0.5772156649015328606)
rows = []
for line in open(sys.argv[1]):
    g = re.search(r"H=(\d+) .*R=(\d+)/(\d+)=\S+ m=(\d+) n=(\d+) d=(\d+)", line)
    if g: rows.append(tuple(map(int, g.groups())))
X = max(r[4] for r in rows) + 10
s = np.ones(X + 1, dtype=bool); s[:2] = False
for i in range(2, int(X ** 0.5) + 1):
    if s[i]: s[i * i::i] = False
P = np.nonzero(s)[0]
def factors(n):
    f = []; p = 2
    while p * p <= n:
        if n % p == 0:
            f.append(p)
            while n % p == 0: n //= p
        p += 1
    if n > 1: f.append(n)
    return f
def maxratio(H):  # max_{d<=H} d/phi(d): attained at the largest primorial <= H times... check primorials and their multiples
    best = 0.0; Q = 1; ps = [2,3,5,7,11,13,17,19,23,29,31,37]
    for p in ps:
        if Q * p > H: break
        Q *= p
    # d/phi(d) depends only on the set of prime factors; the best d<=H is a primorial times maybe swapping the last prime
    return Q, Q / np.prod([p - 1 for p in factors(Q)])
print("H R(H) d* N*/pi0 E_HL(m*,d*) R/E  R*logH/loglogH  e^g*loglogH/logH  maxd/phi(d)<=H / (e^g loglogH)")
for H, num, den, m, n, d in rows:
    Cd = C2
    for p in factors(d):
        if p > 2: Cd *= (p - 1) / (p - 2)
    lo, hi = (m + 1) // 2, m - 1
    W = P[(P >= lo) & (P <= hi)]
    E = 2 * Cd * float(np.sum(1.0 / np.log(W + d))) / den
    R = num / den
    L = math.log(H); LL = math.log(L)
    Q, rq = maxratio(H)
    print("%d %.6f %d %d/%d %.6f %.4f %.4f %.6f %.4f(Q=%d)" % (H, R, d, num, den, E, R / E, R * L / LL, EG * LL / L, rq / (EG * LL), Q))
