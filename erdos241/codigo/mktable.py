#!/usr/bin/env python3
"""Reads the output lines of gfsets2 ('S q=29 k=30 span=16785 : 0 ...'), keeps for every k the
smallest span (first one found on ties) and writes
  testigos.txt : 'k span : a_1 ... a_k'    (input for check_b3.py / check_b3)
  resumen.txt  : 'k span tipo q'
usage: python3 mktable.py kmin kmax out_dir file1 [file2 ...]"""
import re, sys
kmin, kmax, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
pat = re.compile(r'^([SB]) q=(\d+) k=(\d+) span=(\d+) :([ 0-9]*)$')
best = {}
for fn in sys.argv[4:]:
    for line in open(fn):
        m = pat.match(line.strip())
        if not m:
            continue
        t, q, k, sp = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
        if not kmin <= k <= kmax:
            continue
        A = list(map(int, m.group(5).split()))
        assert len(A) == k and A[0] == 0 and max(A) == sp, line[:60]
        if k not in best or sp < best[k][0]:
            best[k] = (sp, t, q, A)
with open(out + '/testigos.txt', 'w') as f:
    f.write('# k span : elementos de un conjunto B_3 con minimo 0 y maximo span\n')
    for k in sorted(best):
        sp, t, q, A = best[k]
        f.write('%d %d : %s\n' % (k, sp, ' '.join(map(str, A))))
with open(out + '/resumen.txt', 'w') as f:
    for k in sorted(best):
        sp, t, q, A = best[k]
        f.write('%d %d %s %d\n' % (k, sp, 'Singer' if t == 'S' else 'Bose', q))
print(open(out + '/resumen.txt').read(), end='')
