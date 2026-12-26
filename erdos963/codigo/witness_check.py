# Check that each witness is a subset of the given set and has 2^9 distinct subset sums.
import sys, itertools
def distinct(B):
    sums=[sum(c) for r in range(len(B)+1) for c in itertools.combinations(B,r)]
    return len(set(sums))==len(sums)
for line in sys.stdin:
    if not line.strip(): continue
    fn, wit = line.split(':')
    S=set(int(x) for x in open(fn).read().split())
    W=[int(x) for x in wit.split()]
    print(fn, W, 'subset of set:', set(W)<=S, '| size', len(W), '| 2^9 subset sums distinct:', distinct(W))
