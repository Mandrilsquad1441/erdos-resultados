# check: (i) every centre of a bad window (from dense BAD list) is a FAIL of the sparse run,
# (ii) every FAIL centre R satisfies R + P_k - 1 <= Y_dense, so the dense run decides all
#      windows containing it; prints the largest FAIL.
import sys
ps = [2,3,5,7,11,13,17,19,23,29]
k = int(sys.argv[1]); P = 1
for p in ps[:k]: P *= p
dense = sys.argv[2]; sparse = sys.argv[3]
Y = None; cs = set()
for line in open(dense):
    if line.startswith('BAD'):
        _, a, b = line.split(); a = int(a); b = int(b)
        first = -(-a // P) * P
        for R in range(first, b + P, P): cs.add(R)
    if line.startswith('SUMMARY'):
        Y = int(line.split('Y=')[1].split()[0])
fails = [int(l.split()[1]) for l in open(sparse) if l.startswith('FAIL')]
print('k=%d dense Y=%d bad centres=%d fails=%d subset=%s maxfail=%d maxfail+P-1<=Y: %s' % (
    k, Y, len(cs), len(fails), cs <= set(fails), max(fails), max(fails) + P - 1 <= Y))
