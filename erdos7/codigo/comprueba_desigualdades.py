#!/usr/bin/env python3
"""Tests every inequality used in the lower-bound proof of Theorem 1 (section 4) on random choices of unit
classes for M = 9 q^2 r, biased towards coincidences.  For the order 9, q^2, qr, q^2r, 3q, 3r, 3q^2, 9r, rest it
computes each term |C_i cap (C_1 u ... u C_{i-1})| exactly and checks the bound claimed for it in the case at hand,
and that the total excess is >= r + 4q + 7.  Usage: python3 -I comprueba_desigualdades.py q r trials"""
import random, sys
random.seed(1)
q, r, N = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
A = [a for a in range(9) if a % 3]; B = [b for b in range(q*q) if b % q]; C = list(range(1, r))
G = [(a, b, c) for a in A for b in B for c in C]
divs = ['9','q2','qr','q2r','3q','3r','3q2','9r','3qr','3q2r','9q','9q2','9qr','9q2r']
def box(d, ch):
    a3, aq, ar = ch  # chosen residues (mod 9, mod q^2, mod r)
    e3 = 2 if d.startswith('9') else (1 if d.startswith('3') else 0)
    eq = 2 if 'q2' in d else (1 if 'q' in d else 0)
    er = 1 if 'r' in d else 0
    return frozenset(x for x in G if (e3 == 0 or x[0] % 3**e3 == a3 % 3**e3) and (eq == 0 or x[1] % q**eq == aq % q**eq) and (er == 0 or x[2] == ar))
bad = 0; cases = {'B': 0, 'C': 0, 'A': 0}
for it in range(N):
    small = random.random() < 0.7
    ch = {d: (random.choice(A), random.choice(B[:3*q] if small else B), random.choice(C[:3] if small else C)) for d in divs}
    bx = {d: box(d, ch[d]) for d in divs}
    order = ['9','q2','qr','q2r','3q','3r','3q2','9r'] + [d for d in divs if d not in ('9','q2','qr','q2r','3q','3r','3q2','9r')]
    U = set(); term = {}
    for d in order:
        term[d] = len(bx[d] & U); U |= bx[d]
    E = sum(len(bx[d]) for d in divs) - len(U)
    assert E == sum(term.values())
    P = ch['9'][0] % 3
    ok = term['q2'] + term['qr'] + term['q2r'] >= r + q
    if ch['3q'][0] % 3 == P:
        cases['B'] += 1; ok &= term['3q'] >= q*(r-1)
    elif ch['3r'][0] % 3 == P:
        cases['C'] += 1; ok &= term['3r'] >= q*(q-1) + 2
    else:
        cases['A'] += 1; ok &= term['3q'] + term['3r'] >= 3*q + 3 and term['3q2'] >= 3 and term['9r'] >= 1
    ok &= E >= r + 4*q + 7
    if not ok: bad += 1; print('FAIL', ch, term)
print('q,r =', q, r, 'trials', N, 'cases', cases, 'failures', bad)
