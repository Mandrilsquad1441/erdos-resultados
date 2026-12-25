# Independent direct check of the 58 incomplete pairs: exact floors from Fractions,
# subset sums (Python-int bitset) of ALL terms <= X; reports how many m in (X/2, X]
# are not representable and whether every m = r (mod g) in [1, X] is missing.
import sys, re
from fractions import Fraction as F
X = 1 << 21
n_ok = 0
for line in open(sys.argv[1]):
    t = line.split()
    al = F(t[4]); be = F(t[5])
    g = int(t[t.index('g') + 1]); r = int(t[t.index('r') + 1])
    terms = []
    n = 0
    while True:
        a = (al.numerator << n) // al.denominator; b = (be.numerator << n) // be.denominator
        if a > X and b > X: break
        if a <= X: terms.append(a)
        if b <= X: terms.append(b)
        n += 1
    P = 1
    for w in terms: P |= P << w
    P &= (1 << (X + 1)) - 1
    bits = format(P, 'b')[::-1].ljust(X + 1, '0')   # bits[m] == '1' iff m is a subset sum
    miss_hi = bits.count('0', X // 2 + 1, X + 1)
    cls_missing = all(bits[m] == '0' for m in range(r, X + 1, g))
    print(t[0], t[1], al, be, 'g', g, 'r', r, 'missing in (X/2,X]:', miss_hi, 'class r mod g entirely missing up to X:', cls_missing)
    n_ok += (miss_hi > 0 and cls_missing)
print('pairs confirmed', n_ok)
