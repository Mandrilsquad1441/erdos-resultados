# number of distinct smooth centres R (multiples of P_k) lying in at least one bad window,
# computed from the BAD interval list of a dense run; also total bad starts and last start
import sys
P = 1
ps = [2,3,5,7,11,13,17,19,23,29]
k = int(sys.argv[1])
for p in ps[:k]: P *= p
cs = set(); tot = 0; last = 0
for line in open(sys.argv[2]):
    if line.startswith('BAD'):
        _, a, b = line.split(); a = int(a); b = int(b)
        tot += b - a + 1; last = b
        first = -(-a // P) * P
        for R in range(first, b + P, P): cs.add(R)
print('k=%d bad_starts=%d last=%d distinct_bad_centres=%d max_centre=%d' % (k, tot, last, len(cs), max(cs)))
