#!/usr/bin/env python3
# Independent small-range check of supply879.c: pi by a plain sieve + prefix sums.
# (1) last failures of C(5,9,6;t), C(12,13,48;t) for t < T;  (2) literal Supply for n in [n1,n2].
import sys
T = int(sys.argv[1]); n1 = int(sys.argv[2]); n2 = int(sys.argv[3])
s = bytearray([1]) * (T + 2); s[0] = s[1] = 0
for i in range(2, int((T + 1) ** 0.5) + 1):
    if s[i]: s[i * i::i] = bytearray(len(s[i * i::i]))
pi = [0] * (T + 2); c = 0
for i in range(T + 2): c += s[i]; pi[i] = c
l1 = l2 = 0
for t in range(2, T):
    if pi[5 * (t + 1) // 9] + 1 + pi[3 * (t + 1) // 10] > pi[t]: l1 = t
    if pi[12 * (t + 1) // 13] + 1 + pi[13 * (t + 1) // 576] > pi[t]: l2 = t
print("last failure of C(5,9,6;t), t<%d: %d ; of C(12,13,48;t): %d" % (T, l1, l2))
b1 = []; b2 = []
for n in range(n1, n2 + 1):
    d = 1
    while 6 * d * d <= n:
        if pi[9 * d // 5] + 1 + pi[5 * n // (9 * d)] > pi[n // d]: b1.append(n); break
        d += 1
    d = 1
    while 48 * d * d <= n:
        if pi[13 * d // 12] + 1 + pi[12 * n // (13 * d)] > pi[n // d]: b2.append(n); break
        d += 1
print("literal Supply, n in [%d,%d]: Supply(5,9,6) fails for %d n (last %s); Supply(12,13,48) fails for %d n (last %s)" % (n1, n2, len(b1), b1[-1] if b1 else None, len(b2), b2[-1] if b2 else None))
