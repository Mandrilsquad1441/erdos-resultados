# Builds the 64x64 table of the square [14,15)x[17,18) from Program A's leaf file.
import sys
from fractions import Fraction as F
from collections import defaultdict
fn = sys.argv[1]; d0 = 6
cells = defaultdict(list)
for l in open(fn):
    t = l.split(); d, K, M, g = map(int, t[1:5])
    cells[(K >> (d - d0), M >> (d - d0))].append((t[0], d, K, M, g))
out = open(sys.argv[2], 'w')
out.write('K,M,alpha_lo,alpha_hi,beta_lo,beta_hi,status,G_min,G_max,certified_area_fraction,n_leaves,max_leaf_depth\n')
stat = defaultdict(int); valsconst = defaultdict(int)
for K in range(896, 960):
    for M in range(1088, 1152):
        L = cells[(K, M)]
        cert = [x for x in L if x[0] == 'L']
        area = sum(F(1, 4 ** (x[1] - d0)) for x in cert)
        gs = [x[4] for x in cert]
        if any(x[0] == 'U' for x in L): st = 'incomplete_pair_inside'
        elif len(set(gs)) == 1: st = 'constant'
        else: st = 'piecewise'
        stat[st] += 1
        if st == 'constant': valsconst[gs[0]] += 1
        out.write(f"{K},{M},{K}/64,{K+1}/64,{M}/64,{M+1}/64,{st},{min(gs)},{max(gs)},{float(area):.12f},{len(L)},{max(x[1] for x in L)}\n")
print(dict(stat))
print('constant cells: distinct G values', len(valsconst), 'min', min(valsconst), 'max', max(valsconst))
good = [x for c, L in cells.items() if not any(y[0] == 'U' for y in L) for x in L]
print('good cells: leaves', len(good), 'G min', min(x[4] for x in good), 'G max', max(x[4] for x in good),
      'distinct', len(set(x[4] for x in good)), 'max depth', max(x[1] for x in good))
mx = max(good, key=lambda x: x[4]); print('argmax leaf', mx, 'alpha in [%s,%s)' % (F(mx[2], 2**mx[1]), F(mx[2]+1, 2**mx[1])), 'beta in [%s,%s)' % (F(mx[3], 2**mx[1]), F(mx[3]+1, 2**mx[1])))
a207 = sum(F(1, 4 ** x[1]) for c, L in cells.items() for x in L if x[0] == 'L' and x[4] == 207)
print('area where G=207:', a207, [ (x[1],x[2],x[3]) for c,L in cells.items() for x in L if x[0]=='L' and x[4]==207][:10])
# finer: 1/256 cells (depth 8) on which G is constant (good cells only)
const8 = 0; tot8 = 0
for c, L in cells.items():
    if any(y[0] == 'U' for y in L): continue
    sub = defaultdict(set)
    for x in L:
        typ, d, K, M, g = x
        if d <= 8:
            for i in range(1 << (8 - d)):
                for j in range(1 << (8 - d)):
                    sub[((K << (8 - d)) + i, (M << (8 - d)) + j)].add(g)
        else:
            sub[(K >> (d - 8), M >> (d - 8))].add(g)
    tot8 += len(sub); const8 += sum(1 for s in sub.values() if len(s) == 1)
print('1/256 cells inside good 1/64 cells:', tot8, 'with constant G:', const8)
# bad cells: uncertified area
ua = sum(F(1, 4 ** x[1]) for c, L in cells.items() for x in L if x[0] == 'U')
print('uncertified area', ua, float(ua), 'number of U squares', sum(1 for c,L in cells.items() for x in L if x[0]=='U'))
