#!/usr/bin/env python3
"""controls.py -- negative/positive controls comparing the two independent checkers.
Usage: python3 -I controls.py k witness.txt outdir nflips
  * all-zero colourings of [n] (every eligible set is monochromatic): direct 'tested' must equal 'mono'
    and the grower's k-level count;
  * 12 random colourings (various densities): direct mono count == grower k-level count;
  * nflips evenly spread single-bit flips of the witness: the two counts agree on every one;
  * the witness itself: both report 0, and both extensions to N+1 (colour 0 / colour 1) are reported.
"""
import os, random, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))


def direct(k, path):
    # k >= 5: sound prefix pruning (exhaustive over all eligible sets is too large)
    args = [os.path.join(HERE, 'verify_direct'), str(k), path] + (['prune'] if k >= 5 else [])
    out = subprocess.run(args, capture_output=True, text=True).stdout
    last = out.strip().splitlines()[-1]
    d = dict(x.split('=') for x in last.split())
    return int(d.get('tested', d.get('reached'))), int(d['mono'])


def partcount(k, n):
    out = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'partcount.py'), str(k), str(n)], capture_output=True, text=True).stdout
    return int(out.strip().split('=')[-1])


def grow(k, path):
    out = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'verify_grow.py'), str(k), path], capture_output=True, text=True).stdout
    line = [l for l in out.splitlines() if l.startswith('k=')][0]
    counts = eval(line.split('=')[-1])
    return counts[-1]


def main():
    k = int(sys.argv[1]); wit = sys.argv[2]; outdir = sys.argv[3]; nflips = int(sys.argv[4])
    os.makedirs(outdir, exist_ok=True)
    s = ''.join(ch for ch in open(wit).read() if ch in '01')
    N = len(s)
    log = []
    def w(name, txt):
        p = os.path.join(outdir, name); open(p, 'w').write(txt); return p
    # all-zero
    for n in ([40, 80, 120] if k == 4 else [40, 80]):
        p = w('zero_%d.txt' % n, '0' * n)
        t, m = direct(k, p); g = grow(k, p); dp = partcount(k, n)
        ok = (t == m == g == dp)
        log.append('all-zero n=%d: direct tested=%d mono=%d grow=%d DP=%d %s' % (n, t, m, g, dp, 'OK' if ok else 'FAIL'))
    # random
    rng = random.Random(531)
    for i in range(12):
        n = rng.choice([150, 250, N] if k == 4 else [300, 600]); p0 = rng.choice([0.5, 0.4, 0.3] if k == 4 else [0.5, 0.45])
        p = w('rand_%d.txt' % i, ''.join('1' if rng.random() < p0 else '0' for _ in range(n)))
        t, m = direct(k, p); g = grow(k, p)
        log.append('random #%d n=%d p=%.1f: direct mono=%d grow=%d %s' % (i, n, p0, m, g, 'OK' if m == g else 'FAIL'))
    # witness and extensions
    t, m = direct(k, wit); g = grow(k, wit); dp = partcount(k, N)
    log.append('witness N=%d: direct %s=%d mono=%d grow=%d, eligible sets (DP)=%d %s' % (N, 'tested' if k == 4 else 'reached', t, m, g, dp, 'OK' if m == g == 0 and (k != 4 or t == dp) else 'FAIL'))
    for c in '01':
        p = w('ext_%s.txt' % c, s + c)
        t, m = direct(k, p); g = grow(k, p)
        log.append('witness+%s (N=%d): direct mono=%d grow=%d %s' % (c, N + 1, m, g, 'agree' if m == g else 'FAIL'))
    # flips
    pos = sorted(set(1 + (i * (N - 1)) // max(1, nflips - 1) for i in range(nflips)))
    nagree = 0; nbreak = 0
    for q in pos:
        t2 = list(s); t2[q - 1] = '1' if s[q - 1] == '0' else '0'
        p = w('flip.txt', ''.join(t2))
        t, m = direct(k, p); g = grow(k, p)
        nagree += (m == g); nbreak += (m > 0)
        log.append('flip %d: direct mono=%d grow=%d' % (q, m, g))
    log.append('flips: %d positions, checkers agree on %d, %d flips create a monochromatic set' % (len(pos), nagree, nbreak))
    print('\n'.join(log))


if __name__ == '__main__':
    main()
