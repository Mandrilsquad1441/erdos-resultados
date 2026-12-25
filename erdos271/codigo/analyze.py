# analyze.py - descriptive statistics of a certified S(0,4) prefix (zero-based: a_0=0, a_1=4)
# q_j = a_j ln j / j^2 ; y_j = ln q_j = ln a_j - 2 ln j + ln ln j
import numpy as np, sys, hashlib
fn = sys.argv[1]
raw = open(fn, 'rb').read()
a = np.frombuffer(raw, dtype='<u8')
K = len(a) - 1
print('K =', K, ' a_K =', int(a[K]))
print('sha256(le64 a_0..a_K) =', hashlib.sha256(raw).hexdigest())
for k in (20000, 200000, 483415, 1000000, 2000000, 2068908, 2300000):
    if k <= K: print('sha256(le64 a_0..a_%d) = %s' % (k, hashlib.sha256(raw[:8 * (k + 1)]).hexdigest()))
af = a.astype(np.float64)
j = np.arange(len(a), dtype=np.float64)
q = np.full(len(a), np.nan); q[2:] = af[2:] * np.log(j[2:]) / j[2:] ** 2
print('\ncheckpoints j, a_j, q_j:')
for c in (10000, 20000, 50000, 100000, 200000, 300000, 483415, 500000, 750000, 1000000, 1250000, 1500000, 1750000, 2000000, 2068908, 2250000, 2300000, 2500000, 2750000, 3000000, 3250000, 3500000, K):
    if c <= K: print('  %9d %15d %.6f' % (c, int(a[c]), q[c]))
print('\ndyadic blocks [2^m, 2^(m+1)) (last block truncated at K): min q (at j, a_j) / max q (at j)')
m = 10
while (1 << m) <= K:
    lo, hi = 1 << m, min((1 << (m + 1)) - 1, K)
    seg = q[lo:hi + 1]; i0 = int(np.argmin(seg)) + lo; i1 = int(np.argmax(seg)) + lo
    print('  m=%2d [%8d,%8d] min %.6f at %8d (a=%d)  max %.6f at %8d' % (m, lo, hi, q[i0], i0, int(a[i0]), q[i1], i1))
    m += 1
# range statistics
for lo in (20001, 200001, 483416, 2068909):
    if lo < K:
        seg = q[lo:]; i0 = int(np.argmin(seg)) + lo; i1 = int(np.argmax(seg)) + lo
        print('\nover %d <= j <= %d: min q %.6f at j=%d (a_j=%d), max q %.6f at j=%d (a_j=%d)' % (lo, K, q[i0], i0, int(a[i0]), q[i1], i1, int(a[i1])))
# gaps
g = np.diff(a.astype(np.int64))
rec = []; best = 0
for i in range(len(g)):
    if g[i] > best: best = g[i]; rec.append(i)
print('\nrecord gaps a_{j+1}-a_j (last 8): ' + '; '.join('j=%d a_j=%d gap=%d' % (i, int(a[i]), int(g[i])) for i in rec[-8:]))
top = np.argsort(g[1000:])[::-1][:12] + 1000
print('12 largest gaps for j>=1000 (j, a_j, a_{j+1}, gap, ratio a_{j+1}/a_j): ' + '; '.join('%d %d %d %d %.4f' % (i, int(a[i]), int(a[i+1]), int(g[i]), af[i+1]/af[i]) for i in sorted(top)))
rr = af[1001:] / af[1000:-1]; ir2 = int(np.argmax(rr)) + 1000
print('largest ratio a_{j+1}/a_j for j>=1000: j=%d, %d -> %d, ratio %.4f' % (ir2, int(a[ir2]), int(a[ir2+1]), rr[ir2-1000]))
rel = g[2:] / (2 * af[2:-1] / j[2:-1]); ir = int(np.argmax(rel[1000:])) + 1002
print('largest relative gap (gap / (2 a_j / j)) for j>=1002: j=%d, a_j=%d, gap=%d, ratio %.2f' % (ir, int(a[ir]), int(g[ir]), rel[ir - 2]))
# Sothanaphan coordinates: his k = j+1 (he plots seq[1:] against k=2..N), f = ln a - 2 ln k + ln ln k, skipping first 20 values
k = j[1:] + 1; s = af[1:]
f = np.log(s) - 2 * np.log(k) + np.log(np.log(k))
f = f[20:]; kk = k[20:]
print('\nSothanaphan coordinates (k=j+1, k>=22): max f = %.4f at k=%d (his upper line -0.64)' % (f.max(), int(kk[np.argmax(f)])))
d = f - (-0.1 * np.log(kk) - 0.14); idd = int(np.argmin(d))
print('  min over k of f - (-0.1 ln k - 0.14) = %.4f at k=%d (f=%.4f); negative means below his lower line' % (d[idd], int(kk[idd]), f[idd]))
for lo in (20000, 200000, 483416, 2068909):
    msk = kk > lo
    if msk.sum() < 2: continue
    print('  for k>%d: max f %.4f, min f %.4f at k=%d' % (lo, f[msk].max(), f[msk].min(), int(kk[msk][np.argmin(f[msk])])))

# counting function S(x) = #{j : a_j <= x}
print('\ncounting function S(x) = #{j: a_j <= x}:')
for e in range(4, 13):
    for mlt in (1, 2, 5):
        x = mlt * 10 ** e
        if x > a[K]: break
        Sx = int(np.searchsorted(a, np.uint64(x), side='right'))
        print('  x=%d: S(x)=%d  S/sqrt(x)=%.4f  S/sqrt(x ln x)=%.4f' % (x, Sx, Sx / np.sqrt(x), Sx / np.sqrt(x * np.log(x))))
