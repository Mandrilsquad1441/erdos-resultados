# Coordinator's own witness checker for #41 (independent of the lane's verify_witnesses.py).
import sys, re
from itertools import combinations_with_replacement as cwr
def is_b3(A):
    s = set()
    for t in cwr(sorted(A), 3):
        v = sum(t)
        if v in s: return False
        s.add(v)
    return True
def dense(A, p, q, X, Y):   # |A ∩ [1,N]| >= (p/q) N^(1/3)  <=>  (q*count)^3 >= p^3 N
    A = sorted(A); bad = []
    for N in range(X, Y + 1):
        k = sum(1 for a in A if a <= N)
        if (q * k) ** 3 < p ** 3 * N: return False, N
    return True, None
ok = bad = 0
for line in open(sys.argv[1]):
    if line.startswith('#') or ':' not in line: continue
    head, chain = line.split(':', 1); f = head.split(); chain = list(map(int, chain.split("#")[0].split()))
    if len(f) != 4 or not chain: continue
    p, q, X, Y = map(int, f)
    b3 = is_b3(chain); d, _ = dense(chain, p, q, X, Y)
    # must fail at Y+1 for any B3 set: checked by search; here check the witness itself fails at Y+1 (sanity)
    d2, _ = dense(chain, p, q, X, Y + 1)
    good = b3 and d and not d2
    ok += good; bad += not good
    if not good: print('BAD', p, q, X, Y, chain, b3, d, d2)
print('witnesses ok', ok, 'bad', bad)
for name, S, D in [('D13', [0,1,8,30,141,205,386,469,705,896,964,981,984], 984), ('D15', [0,1,8,30,101,262,460,1048,1137,1262,1688,1800,1845,1862,1865], 1865)]:
    print(name, 'size', len(S), 'B3', is_b3(S), 'diameter', max(S) - min(S) == D)
S5 = [1,2,7,28,51,86,216,235,317,623,800,1269,1696,1893,2603,2955,4081,4689]
print('c=1 set: B3', is_b3(S5), 'dense on [1,5832]', dense(S5, 1, 1, 1, 5832)[0], 'size', len(S5))
