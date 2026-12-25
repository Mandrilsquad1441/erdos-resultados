# brute.py X dumpfile : literal brute force. r(n) by looping over ALL ordered
# 4-tuples of positive integers; u(n) = number of distinct sorted tuples.
import sys
X = int(sys.argv[1])
m = 1
while (m + 1) ** 4 <= X: m += 1
p4 = [i ** 4 for i in range(m + 1)]
r = {}
u = {}
for a in range(1, m + 1):
    for b in range(1, m + 1):
        sab = p4[a] + p4[b]
        if sab > X: break
        for c in range(1, m + 1):
            sabc = sab + p4[c]
            if sabc > X: break
            for d in range(1, m + 1):
                n = sabc + p4[d]
                if n > X: break
                r[n] = r.get(n, 0) + 1
                if a <= b <= c <= d:
                    u[n] = u.get(n, 0) + 1
with open(sys.argv[2], 'w') as f:
    for n in sorted(r):
        f.write("%d %d %d\n" % (n, u[n], r[n]))
