#!/usr/bin/env python3
# Combine the PARTIAL lines printed by "verify879 cert lo hi" (ranges must tile [2,N]) and finish the certificate
# with Python integers.  Usage: python3 -I combine_chunks.py cert_N.txt chunks.log
import sys, re
tok = open(sys.argv[1]).read().split(); it = iter(tok)
assert next(it) == 'N'; N = int(next(it)); next(it); next(it)
assert next(it) == 'SMALL'; ns = int(next(it)); small = [(int(next(it)), int(next(it))) for _ in range(ns)]
assert next(it) == 'BETA'; nb = int(next(it)); beta = [(int(next(it)), int(next(it))) for _ in range(nb)]
assert next(it) == 'PAIRS'; npairs = int(next(it)); pairs = [(int(next(it)), int(next(it)), int(next(it))) for _ in range(npairs)]
rng = []; large = 0; cnt = 0; m3 = m2 = None
for line in open(sys.argv[2]):
    assert not line.startswith('FAIL') and 'VIOLATION' not in line, line
    m = re.match(r'PARTIAL N=(\d+) lo=(\d+) hi=(\d+) large_prime_sum=(\d+) large_prime_count=(\d+) violations=(\d+) min_slack_omega3>=(-?\d+) min_slack_two_small>=(-?\d+)', line)
    if not m: continue
    n, lo, hi, s, c, viol, a3, a2 = map(int, m.groups())
    assert n == N and viol == 0
    rng.append((lo, hi)); large += s; cnt += c
    m3 = a3 if m3 is None else min(m3, a3); m2 = a2 if m2 is None else min(m2, a2)
rng.sort(); assert rng[0][0] == 2 and rng[-1][1] == N and all(rng[i][1] + 1 == rng[i + 1][0] for i in range(len(rng) - 1)), rng
def base(p):
    b = p
    while b * p <= N: b *= p
    return b
basesum = sum(base(p) for p, _ in small)
usum = sum(u for _, u in small); betasum = sum(b for _, b in beta)
assert all(u >= base(p) for p, u in small)
pairsum = sum(p ** a * q for p, a, q in pairs); removed = sum(q + base(p) for p, a, q in pairs)
assert all(p ** a * q <= N for p, a, q in pairs) and len({p for p, a, q in pairs}) == npairs == len({q for p, a, q in pairs})
S = 1 + basesum + large - removed + pairsum
D = 1 + usum + large + betasum
H = sum(p for p, _ in small) + large + N * ns
print("N=%d chunks=%d large primes=%d primal=%d dual=%d min_slack_omega3>=%d min_slack_two_small>=%d H-G=%d" % (N, len(rng), cnt, S, D, m3, m2, H - S))
assert S == D
print("CERTIFIED G(%d)=%d" % (N, S))
