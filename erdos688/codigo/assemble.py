#!/usr/bin/env python3
"""Collect the coverings found by ls688 (q=3) and bb688 (q=5, block tops) into one file."""
import json, re, sys, os
H = os.path.dirname(os.path.abspath(__file__))
out = []


def isp(m):
    return m > 1 and all(m % d for d in range(2, int(m ** 0.5) + 1))


def complete(q, P, a):
    """bb688 prints only the primes fixed before U became empty; the rest get class 0."""
    d = dict(tok.split(':') for tok in a.split())
    return ' '.join('%d:%s' % (p, d.get(str(p), '0')) for p in range(q, P + 1) if isp(p))

for ln in open(os.path.join(H, 'covers_q3.txt')):
    m = re.match(r'COVER n=(\d+) q=(\d+) P=(\d+) : (.*)', ln.strip())
    out.append('%s %s %s %s' % (m.group(1), m.group(2), m.group(3), m.group(4).strip()))
for lg, n, P in [('run240.log', 240, 239), ('run250.log', 250, 241)]:
    for ln in open(os.path.join(H, lg)):
        if ln.startswith('COVER found:'):
            a = ln[len('COVER found:'):].replace('(rest arbitrary)', '').strip()
            out.append('%d 5 %d %s' % (n, P, complete(5, P, a)))
for jf in sys.argv[1:]:
    for ln in open(jf):
        r = json.loads(ln)
        if r['res'] == 'YES':
            a = r['cover'][len('COVER found:'):].replace('(rest arbitrary)', '').strip()
            out.append('%d %d %d %s' % (r['n'], r['q'], r['P'], complete(r['q'], r['P'], a)))
print('# n q P  then p:a = residue class a (mod p) for every prime q<=p<=P; it covers [1,n]')
print('\n'.join(out))
