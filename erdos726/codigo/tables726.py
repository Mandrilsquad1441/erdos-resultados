# tables726.py -- Markdown tables with certified digits from Program B's exact integers.
# 2^100 S in [A, A+C],  2^100 H in [B, B+pi-1];  R=2S/H, D=S-H/2.  Digits are truncated toward
# zero only when both ends of the enclosure agree on them (so every printed digit is certain).
import sys
from fractions import Fraction as F
Q = 2**100
X = {}; M = {}
for line in open(sys.argv[1]):
    t = line.split()
    if t[0] == 'X':
        kv = dict(x.split('=') for x in t[3:] if '=' in x and not x.startswith('val') and not x.startswith('second'))
        X[(int(t[1]), t[2])] = (int(t[3][2:]), int(kv['A']), int(kv['B']), int(kv['C']), int(kv['pi']))
    if t[0] == 'M': M[int(t[1])] = t[3].split('=')[1]
def enc(kind, A, B, C, pi):
    if kind == 'R': return F(2*A, B + pi - 1), F(2*(A + C), B)
    return F(A, Q) - F(B + pi - 1, 2*Q), F(A + C, Q) - F(B, 2*Q)
def digits(lo, hi, nd=12):
    # common truncated decimal expansion of all numbers in [lo,hi]; same sign assumed
    neg = hi < 0
    if neg: lo, hi = -hi, -lo
    s = 10**nd
    a, b = (lo*s).__floor__(), (hi*s).__floor__()
    assert a == b, (lo, hi)
    st = "%d{,}%0*d" % (a // s, nd, a % s)
    return ("-" if neg else "") + st + "\\ldots"
def sep(n): return "{:,}".format(n).replace(",", "\\,")
dec = {2: "[10^2,10^3)", 3: "[10^3,10^4)", 4: "[10^4,10^5)", 5: "[10^5,10^6)", 6: "[10^6,10^7)",
       7: "[10^7,10^8)", 8: "[10^8,10^9)", 9: "[10^9,10^{10})", 16: "\\{10^{10}\\}"}
print("| década | mín $R$ | en $n=$ | máx $R$ | en $n=$ |\n|---|---|---|---|---|")
for d in (7, 8, 9, 16):
    r = []
    for nm in ('Rmin', 'Rmax'):
        n, A, B, C, pi = X[(d, nm)]; lo, hi = enc('R', A, B, C, pi); r += [digits(lo, hi), sep(n)]
    print("| $%s$ | $%s$ | %s | $%s$ | %s |" % (dec[d], r[0], r[1], r[2], r[3]))
print()
print("| década | mín $D$ | en $n=$ | máx $D$ | en $n=$ | media de $D^2$ |\n|---|---|---|---|---|---|")
for d in (2, 3, 4, 5, 6, 7, 8, 9):
    r = []
    for nm in ('Dmin', 'Dmax'):
        n, A, B, C, pi = X[(d, nm)]; lo, hi = enc('D', A, B, C, pi); r += [digits(lo, hi, 6), sep(n)]
    print("| $%s$ | $%s$ | %s | $%s$ | %s | %s |" % (dec[d], r[0], r[1], r[2], r[3], M[d][:6].replace('.', ',')))
# global consequence over [10^7, 10^10]
mins = [enc('R', *X[(d, 'Rmin')][1:])[0] for d in (7, 8, 9, 16)]
maxs = [enc('R', *X[(d, 'Rmax')][1:])[1] for d in (7, 8, 9, 16)]
lo, hi = min(mins), max(maxs)
s = 10**15
print("\nfor all 10^7<=n<=10^10: R >= %s (floor) and R <= %s (ceil)" % ((lo*s).__floor__()/F(s), (hi*s).__ceil__()/F(s)))
print(float((lo*s).__floor__()/F(s)), float((hi*s).__ceil__()/F(s)))
