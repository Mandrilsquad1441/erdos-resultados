# stats.py -- statistics of a g_3 table (lines "n g a b c", n = 0..N).
# usage: python3 -I stats.py table.txt
import sys, math, hashlib
from collections import Counter
g = []
for line in open(sys.argv[1]):
    f = line.split()
    assert int(f[0]) == len(g)
    g.append(int(f[1]))
N = len(g) - 1
print("N =", N)
seq = "".join("%d %d\n" % (n, v) for n, v in enumerate(g)).encode()
print("sha256 of the lines 'n g_3(n)' for n=0..N:", hashlib.sha256(seq).hexdigest())
pref = [0] * (N + 1)
s = 0
for n in range(N + 1):
    s += g[n]
    pref[n] = s
print("\nx | g3(x) | A400982(x)=sum_{n<=x} g3(n) | sum/(x ln x) | mean on (x/2,x] | mean/ln x | sd on (x/2,x] | max_{n<=x} g3")
for x in [10**3, 10**4, 10**5, 2 * 10**5, 5 * 10**5, 10**6]:
    if x > N:
        continue
    lo = x // 2 + 1
    w = g[lo:x + 1]
    m = sum(w) / len(w)
    sd = math.sqrt(sum((v - m) ** 2 for v in w) / len(w))
    print(x, g[x], pref[x], "%.6f" % (pref[x] / (x * math.log(x))), "%.4f" % m, "%.4f" % (m / math.log(x)), "%.4f" % sd, max(g[1:x + 1]))
# least n >= 1 with g3(n) = k, and records
first = {}
for n in range(1, N + 1):
    first.setdefault(g[n], n)
print("\nleast n with g3(n) = k:")
print(" ".join("%d:%d" % (k, first[k]) for k in sorted(first)))
best = 0
rec = []
for n in range(1, N + 1):
    if g[n] > best:
        best = g[n]
        rec.append((n, g[n]))
print("\nrecords (n, g3(n)) with g3(n) > g3(m) for all 1<=m<n:")
print(rec)
mx = max(g[1:])
print("\nmax g3 on [1,N] =", mx, "attained at", [n for n in range(1, N + 1) if g[n] == mx])
r = max((g[n] / math.log(n), n) for n in range(2, N + 1))
print("max g3(n)/ln n on [2,N] = %.6f at n = %d (g=%d); all n attaining it: %s" % (r[0], r[1], g[r[1]], [n for n in range(2, N + 1) if g[n] * math.log(r[1]) == g[r[1]] * math.log(n)]))
second = sorted(((g[n] / math.log(n), n) for n in range(2, N + 1)), reverse=True)[:5]
print("top five ratios:", [("%.5f" % a, b, g[b]) for a, b in second])
e = max((g[n] - 2 * math.log2(n), n) for n in range(2, N + 1))
print("max g3(n) - 2 log2 n on [2,N] = %.5f at n = %d" % e)
e = max((g[n] - 2 * math.log2(n), n) for n in range(1000, N + 1))
print("max g3(n) - 2 log2 n on [1000,N] = %.5f at n = %d" % e)
print("\nmin g3 on (N/2,N] =", min(g[N // 2 + 1:]))
c = Counter(g[N // 2 + 1:])
print("distribution of g3 on (N/2,N]:", sorted(c.items()))
