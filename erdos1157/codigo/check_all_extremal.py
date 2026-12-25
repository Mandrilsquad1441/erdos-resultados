"""Check every system in extremal/*.txt directly over all k-subsets (file name gives r,k,s,n,m)."""
import glob, re, sys
from itertools import combinations
bad = 0
for f in sorted(glob.glob(sys.argv[1] + '/ext_*.txt') + glob.glob(sys.argv[1] + '/wit_*.txt')):
    r, k, s, n, m = map(int, re.findall(r'_r(\d+)_k(\d+)_s(\d+)_n(\d+)_m(\d+)', f)[0])
    Ks = [frozenset(Q) for Q in combinations(range(n), k)]
    lines = [l.split() for l in open(f) if l.strip()]
    for E in lines:
        Es = [frozenset(int(c, 16) for c in t) for t in E]
        ok = len(Es) == m and len(set(Es)) == m and all(len(e) == r and max(e) < n for e in Es)
        ok = ok and all(sum(1 for e in Es if e <= Q) <= s - 1 for Q in Ks)
        bad += not ok
    print('%-40s systems=%d all_ok=%s' % (f.split('/')[-1], len(lines), bad == 0))
print('TOTAL BAD', bad)
