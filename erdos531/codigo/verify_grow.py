#!/usr/bin/env python3
"""verify_grow.py -- independent checker #2 (different algorithm from verify_direct.c).

For each colour class C (as a Python big-int bitset, bit v set iff colour(v) = that colour)
it grows monochromatic sets level by level instead of enumerating all k-sets:
a monochromatic j-set A (all subset sums in C) extends by an element x > max(A)
exactly when x is in C and x+s is in C for every nonempty subset sum s of A, i.e.
x lies in C & (C >> s) for all s in FS(A) (with s = 0 giving C itself).  Any such x
automatically has sum(A)+x <= N because sum(A)+x is a subset sum that must lie in C,
which only contains values 1..N.
The sets are stored as (max element, sorted tuple of distinct subset sums including 0).
Prints the number of monochromatic j-sets for j = 1..k (both colours together).
Usage: python3 -I verify_grow.py k file
"""
import sys


def main():
    k = int(sys.argv[1])
    raw = open(sys.argv[2]).read()
    bits = [ch for ch in raw if ch in '01']
    bad = [ch for ch in raw if ch not in '01\n\r ']
    if bad:
        sys.exit('bad characters in file')
    N = len(bits)
    counts = [0] * (k + 1)
    examples = []
    for colour in '01':
        C = 0
        for i, ch in enumerate(bits, start=1):
            if ch == colour:
                C |= 1 << i
        # level 1: singletons {x}, x in C ; FS0 = {0, x}
        level = []
        x = C
        while x:
            low = x & -x
            v = low.bit_length() - 1
            level.append(((v,), (0, v)))
            x ^= low
        counts[1] += len(level)
        for j in range(2, k + 1):
            nxt = []
            for elems, fs0 in level:
                cand = C
                for s in fs0:
                    cand &= C >> s
                    if not cand:
                        break
                # restrict to x > max(elems)
                cand >>= elems[-1] + 1
                base = elems[-1] + 1
                while cand:
                    low = cand & -cand
                    xx = base + low.bit_length() - 1
                    cand ^= low
                    newfs = tuple(sorted(set(fs0) | {xx + s for s in fs0}))
                    nxt.append((elems + (xx,), newfs))
            level = nxt
            counts[j] += len(level)
            if j == k:
                examples.extend(e for e, _ in level[:5])
    # sanity: every reported k-set really is monochromatic with sum <= N
    for e in examples:
        sums = set()
        for m in range(1, 1 << k):
            sums.add(sum(e[i] for i in range(k) if m >> i & 1))
        assert max(sums) <= N and len({bits[s - 1] for s in sums}) == 1
    print('k=%d N=%d mono_counts[1..%d]=%s' % (k, N, k, counts[1:]))
    if examples:
        print('examples:', examples[:5])
    sys.exit(2 if counts[k] else 0)


if __name__ == '__main__':
    main()
