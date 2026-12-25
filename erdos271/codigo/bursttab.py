# bursttab.py - table of troughs/peaks (burst definition re-implemented in bursts.py) with exact a-values.
import numpy as np, sys, re
a = np.fromfile(sys.argv[1], dtype='<u8')
txt = open(sys.argv[2]).read()
T = [tuple(map(float, t)) for t in re.findall(r'\((\d+), (-?[\d.]+)\)', txt.split('troughs (n, y):')[1].split('\n')[0])]
P = [tuple(map(float, t)) for t in re.findall(r'\((\d+), (-?[\d.]+)\)', txt.split('peaks   (n, y):')[1].split('\n')[0])]
def y(n):   # segno indexing: a_n(there) = a_{n-1}(here)
    v = float(a[n - 1]); return np.log(v) - 2 * np.log(n) + np.log(np.log(n))
print('| trough n | a | y | peak n | a | y |')
for (nt, _), (npk, _) in zip(T, P):
    nt, npk = int(nt), int(npk)
    print('| %d | %d | %.4f | %d | %d | %.4f |' % (nt, int(a[nt - 1]), y(nt), npk, int(a[npk - 1]), y(npk)))
yp = [y(int(p[0])) for p in P]; yt = [y(int(t[0])) for t in T]
print('peaks strictly decreasing from index:', next(i for i in range(len(yp)) if all(yp[k+1] < yp[k] for k in range(i, len(yp)-1))), 'of', len(yp))
print('troughs strictly decreasing from index:', next(i for i in range(len(yt)) if all(yt[k+1] < yt[k] for k in range(i, len(yt)-1))), 'of', len(yt))
k = np.arange(1001, len(a) + 1, dtype=np.float64); s = a[1000:].astype(np.float64)
f = np.log(s) - 2 * np.log(k) + np.log(np.log(k)); d = f + 0.1 * np.log(k) + 0.14
print('k>=1001: max f %.4f (k=%d); min f-(-0.1 ln k-0.14) = %.4f at k=%d' % (f.max(), int(k[np.argmax(f)]), d.min(), int(k[np.argmin(d)])))
m = k >= 20001
print('k>=20001: max f %.4f (k=%d); min f-(-0.1 ln k-0.14) = %.4f at k=%d' % (f[m].max(), int(k[m][np.argmax(f[m])]), d[m].min(), int(k[m][np.argmin(d[m])])))
