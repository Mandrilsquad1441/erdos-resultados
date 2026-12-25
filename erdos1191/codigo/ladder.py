#!/usr/bin/env python3
# ladder.py -- exact rho_n for n = N0..N1 with rhoF (branch and bound + separate UNSAT certificate run)
import subprocess, sys, time
from fractions import Fraction as F
N0, N1 = int(sys.argv[1]), int(sys.argv[2])
prev = F(sys.argv[3]) if len(sys.argv) > 3 else F(1)      # rho_{N0-1}
for n in range(N0, N1 + 1):
    t = time.time()
    out = subprocess.run(['./rhoF', str(n), '3', '2', '2', str(prev.numerator), str(prev.denominator)],
                         capture_output=True, text=True).stdout.strip().split('\n')
    last = out[-1].split()
    assert last[0] == 'OPT'
    val = F(last[2].split('=')[1]); wit = out[-2]; nodes_bb = last[5].split('=')[1]; how = last[6]
    t1 = time.time() - t
    t = time.time()
    c = subprocess.run(['./rhoF', str(n), str(val.numerator), str(val.denominator), '1'],
                       capture_output=True, text=True).stdout.strip()
    t2 = time.time() - t
    assert c.startswith('UNSAT'), c
    print(f"n={n} rho={val} bb_nodes={nodes_bb} {how} bb_s={t1:.1f} cert: {c} cert_s={t2:.1f}\n  {wit}", flush=True)
    prev = val
