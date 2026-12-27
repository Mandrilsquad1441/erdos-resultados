# Independent witness checker (coordinator): for each record, the classes must be exactly one per divisor d>1 of M,
# and the number of x in Z/M outside every class (counted from the definition) must equal the stated u.
import json, sys
def divisors(M): return {d for d in range(2, M+1) if M % d == 0}
tot = bad = 0
for fn in sys.argv[1:]:
    for line in open(fn):
        if not line.strip(): continue
        rec = json.loads(line); M = rec['M']; cl = {int(k): v for k, v in rec['classes'].items()}
        cov = bytearray(M)
        for d, c in cl.items():
            c %= d; cov[c::d] = b'\x01' * len(range(c, M, d))
        ok = set(cl) == divisors(M) and M - sum(cov) == rec['u']
        tot += 1; bad += (not ok)
        if not ok and bad < 5: print('BAD', fn.split('/')[-1], M)
print(f'witnesses={tot} bad={bad}')
