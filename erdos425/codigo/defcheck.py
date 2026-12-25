"""Definitional check: a set A is r-good iff the products of its r-element subsets are pairwise distinct.
Usage: python3 -I defcheck.py r a1 a2 ...   (prints OK/FAIL, size, max)"""
import sys
from itertools import combinations
from math import prod
def good(A, r):
    P = [prod(c) for c in combinations(A, r)]
    return len(P) == len(set(P))
if __name__ == '__main__':
    r = int(sys.argv[1]); A = sorted(set(int(x) for x in sys.argv[2:]))
    assert len(A) == len(sys.argv) - 2, 'repeated elements'
    print('OK' if good(A, r) else 'FAIL', 'r=%d size=%d max=%d' % (r, len(A), max(A)))
