# selfsim4.py - log-periodicity of y(ln n) for S(0,4), re-implementing the test of
# segno-seerinx/stanley-phases selfsim.py: compare y(x) with y(x - c) on a window of length 0.9
# in x = ln n ending at the last term, for shifts c in [0.35, 0.65); report the c of least rms
# (after removing the mean offset) and the mean offset. n = j+1 (segno indexing), a_0 dropped.
import numpy as np, sys
a = np.fromfile(sys.argv[1], dtype='<u8').astype(np.float64)
nmax = [int(v) for v in sys.argv[2:]] or [len(a)]
for N in nmax:
    s = a[1:N]; n = np.arange(2, N + 1, dtype=np.float64)
    x = np.log(n); y = np.log(s) - 2 * x + np.log(x)
    hi = x[-1] - 0.01; grid = np.linspace(hi - 0.9, hi, 3000); ref = np.interp(grid, x, y)
    rows = []
    for c in np.arange(0.35, 0.65, 0.002):
        r = np.interp(grid - c, x, y) - ref; rows.append((c, r.std(), r.mean()))
    c, rms, off = min(rows, key=lambda t: t[1])
    print('n_max=%d: best period %.3f in ln n (ratio %.4f), rms %.4f; one period earlier higher by %+.4f'
          % (N, c, np.exp(c), rms, off))
