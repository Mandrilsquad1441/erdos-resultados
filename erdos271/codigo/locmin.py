# locmin.py - true local minima of y(n) = ln a_{n-1} - 2 ln n + ln ln n (segno/Sothanaphan index n = j+1)
# between consecutive burst peaks (peaks from bursts.py output), and local maxima between consecutive troughs.
import numpy as np, sys, re
a = np.fromfile(sys.argv[1], dtype='<u8').astype(np.float64)
txt = open(sys.argv[2]).read()
peaks = [int(m) for m in re.findall(r'\((\d+), -?[\d.]+\)', txt.split('peaks')[1].split('\n')[0])]
n = np.arange(1, len(a) + 1, dtype=np.float64)          # n = j + 1
y = np.full(len(a), np.nan); y[2:] = np.log(a[2:]) - 2 * np.log(n[2:]) + np.log(np.log(n[2:]))
print('local minima of y between consecutive burst peaks (n, a_{n-1}, y) and slope vs previous:')
prev = None
for p0, p1 in zip(peaks[:-1], peaks[1:]):
    seg = y[p0 - 1:p1 - 1]; i = int(np.nanargmin(seg)) + p0 - 1
    s = '' if prev is None else '  dy/dln n = %+.3f' % ((y[i] - y[prev]) / (np.log(i + 1) - np.log(prev + 1)))
    print('  n=%8d a=%15d y=%.4f%s' % (i + 1, int(a[i]), y[i], s)); prev = i
