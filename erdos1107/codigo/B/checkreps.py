# checkreps.py -- independent check of explicit representations written by verifyB.
#   python3 checkreps.py FILE [r]
# FILE is either a --reps file  (first line "# r=R ...", then lines "n k s_1 ... s_k")
#            or a --fails file  (lines "n stageA|stageB s_1 ... s_k" or "n UNRESOLVED"; give r)
# Verifies k <= r+1, s_1 + ... + s_k == n, and that every s_i is r-full by trial-division
# factoring with all primes p <= s_i^(1/r) (a prime q of an r-full m has q^r <= m), remainder 1.
import sys
fn = sys.argv[1]
lines = [l for l in open(fn).read().split('\n') if l.strip()]
r = None
if lines and lines[0].startswith('#'):
    r = int(lines[0].split('r=')[1].split()[0]); lines = lines[1:]
if len(sys.argv) > 2: r = int(sys.argv[2])
if r is None: sys.exit("give r")
reps = []; unresolved = []
for l in lines:
    t = l.split()
    if t[1] == 'UNRESOLVED': unresolved.append(int(t[0])); continue
    if t[1].startswith('stage'): s = list(map(int, t[2:])); reps.append((int(t[0]), len(s), s))
    else: reps.append((int(t[0]), int(t[1]), list(map(int, t[2:]))))
if not reps:
    print("checkreps: %s: no representations; %d UNRESOLVED lines" % (fn, len(unresolved))); sys.exit(0)
mx = max(max(x[2]) for x in reps)
B = int(round(mx ** (1.0 / r))) + 2
while B ** r < mx: B += 1
sieve = bytearray([1]) * (B + 1); sieve[0] = sieve[1] = 0
for i in range(2, int(B ** 0.5) + 1):
    if sieve[i]: sieve[i*i::i] = bytearray(len(sieve[i*i::i]))
primes = [i for i in range(B + 1) if sieve[i]]
def rfull(m):
    for p in primes:
        if p ** r > m: break
        if m % p == 0:
            e = 0
            while m % p == 0:
                m //= p; e += 1
            if e < r: return False
    return m == 1
bad = 0
for n, k, s in reps:
    ok = (k == len(s)) and (1 <= k <= r + 1) and sum(s) == n and all(v >= 1 and rfull(v) for v in s)
    if not ok:
        bad += 1
        if bad <= 20: print("BAD:", n, k, s)
print("checkreps: %s: r=%d, %d representations checked (n from %d to %d), %d bad; %d UNRESOLVED lines"
      % (fn, r, len(reps), min(x[0] for x in reps), max(x[0] for x in reps), bad, len(unresolved)))
sys.exit(1 if bad else 0)
