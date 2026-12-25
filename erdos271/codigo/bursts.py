# bursts.py - peaks/troughs of y = ln a - 2 ln n + ln ln n, using the burst definition of
# segno-seerinx/stanley-phases (envelope2.py), re-implemented here. Index convention there: n = j+1
# (a_1 = 0), i.e. a_n(there) = a_{n-1}(here, zero-based).
import numpy as np, sys
fn = sys.argv[1]
a = np.fromfile(fn, dtype='<u8').astype(np.float64)   # a_0..a_K, exact below 2^53
s = a; n = np.arange(1, len(s) + 1.0)                   # segno indexing
m = n >= 300; n = n[m]; s = s[m]; x = np.log(n); y = np.log(s) - 2 * x + np.log(x)
g = np.diff(s); loc = 2 * s[:-1] / n[:-1]
big = np.where(g > 8 * loc)[0]; B = []
for i in big:
    if B and i - B[-1][-1] < 0.01 * n[i]: B[-1].append(i)
    else: B.append([i])
B = [b for b in B if len(b) >= 3 or n[b[0]] < 2000]
main = []
for b in B:
    if main and n[b[0]] / n[main[-1][0]] < 1.3: main[-1] = main[-1] + b
    else: main.append(b)
# drop a burst whose end is the last index (incomplete: the peak after it is not yet seen)
T = [(n[b[0]], y[b[0]]) for b in main if b[-1] + 1 < len(n)]
P = [(n[b[-1] + 1], y[b[-1] + 1]) for b in main if b[-1] + 1 < len(n)]
T = [t for t in T if t[0] >= 1000]; P = [p for p in P if p[0] >= 1000]
print('bursts (segno n):', [int(t[0]) for t in T])
print('spacing:', ' '.join('%.3f' % (T[k+1][0] / T[k][0]) for k in range(len(T) - 1)))
print('troughs (n, y):', ' '.join('(%d, %.3f)' % t for t in T))
print('peaks   (n, y):', ' '.join('(%d, %.3f)' % p for p in P))
print('trough dy:', ' '.join('%+.3f' % (T[k+1][1] - T[k][1]) for k in range(len(T) - 1)))
print('trough dy/dlnn:', ' '.join('%+.3f' % ((T[k+1][1] - T[k][1]) / np.log(T[k+1][0] / T[k][0])) for k in range(len(T) - 1)))
print('last burst raw end index (segno n):', int(n[main[-1][-1]]), ' n_max', int(n[-1]))
