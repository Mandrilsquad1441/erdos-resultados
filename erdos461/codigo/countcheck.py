# compare per-period counts of minimizers: dfs461b (refl=0) vs lb461b (normalized to Q_t) vs brute461 (t<=13)
import subprocess, sys, re
def primes(t): return [p for p in range(2, t) if all(p % d for d in range(2, int(p**0.5) + 1))]
m = {3:2,4:3,5:3,6:4,7:4,8:5,9:5,10:6,11:6,12:7,13:7}
for t in range(14, 44): m[t] = t // 2 + 1
out = []
for t in range(3, int(sys.argv[1]) + 1):
    a = subprocess.run(['./dfs461b', str(t), str(m[t]), '0', '0'], capture_output=True, text=True).stdout
    b = subprocess.run(['./lb461b', str(t), str(m[t])], capture_output=True, text=True).stdout
    fa = int(re.search(r'min_f=(\d+)', a).group(1)); ca = int(re.search(r'count_mod_Qt=(\d+)', a).group(1))
    fb = int(re.search(r'min=(\d+)', b).group(1)); cb = int(re.search(r'count=(\d+)', b).group(1))
    for p in primes(t):
        if 2 * p >= t: cb *= p
    line = 't=%d A:min=%d count/Qt=%d  B:min=%d count/Qt=%d  %s' % (t, fa, ca, fb, cb, 'SAME' if (fa, ca) == (fb, cb) else 'DIFF')
    if t <= 13:
        Q = 1
        for p in primes(t):
            a_ = 1
            while p ** a_ < t: a_ += 1
            Q *= p ** a_
        c = subprocess.run(['./brute461', str(t), '0', str(Q), str(m[t])], capture_output=True, text=True).stdout
        fc = int(re.search(r'min_f=(\d+)', c).group(1)); cc = int(re.search(r'count=(\d+)', c).group(1))
        line += '  C(literal, n<Q_t=%d):min=%d count=%d %s' % (Q, fc, cc, 'SAME' if (fc, cc) == (fa, ca) else 'DIFF')
    print(line, flush=True)
