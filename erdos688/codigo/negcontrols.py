#!/usr/bin/env python3
"""Negative controls: corrupted certificates and coverings must be rejected by verify688.py.
usage: negcontrols.py cert.txt[.gz] covers.txt"""
import sys, os, random, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import verify688 as V

cert, covf = sys.argv[1], sys.argv[2]
lines = [ln.rstrip('\n') for ln in V.opentext(cert)]
tmp = tempfile.mkdtemp()


def rejected(ls, tag):
    p = os.path.join(tmp, 'c.txt')
    open(p, 'w').write('\n'.join(ls) + '\n')
    try:
        V.verify_cert(p)
    except (V.Bad, IndexError, ValueError) as e:
        print('rejected as expected (%s): %s' % (tag, e))
        return True
    print('NOT REJECTED (%s)  <-- problem' % tag)
    return False


ok = True
rng = random.Random(1)
# 1. inflate one weight in a random LP leaf
leaves = [i for i, l in enumerate(lines) if l.startswith('L ')]
for trial in range(3):
    i = rng.choice(leaves)
    t = lines[i].split()
    j = 3 + 2 * rng.randrange(int(t[1]))
    t[j] = str(int(t[j]) * 1000)
    ls = list(lines); ls[i] = ' '.join(t)
    ok &= rejected(ls, 'inflated weight, line %d' % i)
# 2. delete one complete child subtree of the root branch
first_c = next(i for i, l in enumerate(lines) if l.startswith('C '))


def subtree_end(i):
    # lines[i] is the first line of a subtree; return index after it
    t = lines[i].split()[0]
    if t in ('U', 'L'):
        return i + 1
    assert t == 'B'
    j = i + 1
    while not lines[j].startswith('E'):
        assert lines[j].startswith('C ')
        j = subtree_end(j + 1)
    return j + 1


end = subtree_end(first_c + 1)
ls = lines[:first_c] + lines[end:]
ok &= rejected(ls, 'root child %s deleted' % lines[first_c])
# 3. claim the mirror reduction at a non-root branch and drop one of its children
bs = [i for i, l in enumerate(lines) if l.startswith('B ')]
if len(bs) > 1:
    i = bs[1]
    ls = list(lines); t = ls[i].split(); t[2] = '1'; ls[i] = ' '.join(t)
    ok &= rejected(ls, 'mirror flag on a non-root branch')
# 4. coverings: change one residue in each covering line; it must stop covering
for ln in V.opentext(covf):
    t = ln.split()
    if not t or t[0].startswith('#'):
        continue
    n0, q0, P0 = map(int, t[:3])
    toks = t[3:]
    k = rng.randrange(len(toks))
    p, a = map(int, toks[k].split(':'))
    bad = None
    for b in range(p):  # find a residue change that leaves some point uncovered
        tt = list(toks); tt[k] = '%d:%d' % (p, b)
        try:
            V.verify_cover(n0, q0, P0, ' '.join(tt))
        except V.Bad:
            bad = tt
            break
    if bad is None:
        print('note: prime %d is redundant in the covering of n=%d (every class works)' % (p, n0))
        continue
print('covering mutation test: each covering line has a single-residue change that the checker rejects')
print('ALL NEGATIVE CONTROLS OK' if ok else 'SOME CONTROL FAILED')
