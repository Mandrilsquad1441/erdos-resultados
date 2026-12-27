#!/usr/bin/env python3
"""abel_controles.py — negative controls for abel_ver.py: damages the certificate file in nine ways
(line deleted, two edges given the same colour, five random colour changes, line duplicated, declared
number of colours changed) and checks that abel_ver.py rejects each damaged file.
Usage: python3 -I abel_controles.py cert_abel.txt   (abel_ver.py must be in the same folder as this file)"""
import os, random, subprocess, sys, tempfile
here = os.path.dirname(os.path.abspath(__file__))
L = [x for x in open(sys.argv[1]).read().split('\n') if x]
rng = random.Random(5)
tmp = tempfile.mkdtemp()
def accepted(lines):
    p = os.path.join(tmp, 'c.txt')
    open(p, 'w').write('\n'.join(lines) + '\n')
    r = subprocess.run([sys.executable, '-I', os.path.join(here, 'abel_ver.py'), p], capture_output=True, text=True)
    return 'VERIFIED' in r.stdout
res = [("line deleted", accepted(L[:100] + L[101:]))]
f = L[50].split(';'); c = f[5].split(); c[1] = c[0]; f[5] = ' ' + ' '.join(c)
res.append(("two edges with the same colour", accepted(L[:50] + [';'.join(f)] + L[51:])))
for t in range(5):
    i = rng.randrange(len(L)); f = L[i].split(';'); c = f[5].split(); j = rng.randrange(len(c)); k = int(f[4])
    c[j] = str((int(c[j]) + 1 + rng.randrange(k - 1)) % k); f[5] = ' ' + ' '.join(c)
    res.append(("random colour change, line %d" % i, accepted(L[:i] + [';'.join(f)] + L[i + 1:])))
res.append(("line duplicated", accepted(L + [L[3]])))
f = L[7].split(';'); f[4] = ' 99 '
res.append(("declared k = 99", accepted(L[:7] + [';'.join(f)] + L[8:])))
assert accepted(L), "the undamaged file must be accepted"
for name, ok in res: print("%-40s %s" % (name, "ACCEPTED (BAD)" if ok else "rejected"))
print("ALL CONTROLS REJECTED" if not any(ok for _, ok in res) else "SOME CONTROL ACCEPTED")
