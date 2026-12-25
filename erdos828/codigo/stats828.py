# stats828.py -- statistics of the verified list (a n phi k omega factorization), for the write-up.
import sys, collections
rows = [l.split() for l in open(sys.argv[1]) if not l.startswith('#')]
sol = collections.defaultdict(set); info = {}
for t in rows:
    a, n, ph, k, w = map(int, t[:5]); sol[a].add(n); info[(a, n)] = (ph, k, w, t[5] if len(t) > 5 else '')
cnt = [len(sol[a]) for a in range(1, 101)]
print("total", sum(cnt))
print("| $a$ | " + " | ".join("+%d" % j for j in range(10)) + " |")
print("|---" * 11 + "|")
for i in range(10):
    print("| %d–%d | " % (10*i+1, 10*i+10) + " | ".join(str(cnt[10*i+j]) for j in range(10)) + " |")
om = collections.Counter(v[2] for v in info.values()); print("omega", sorted(om.items()))
# exact check of n <= a*(2^(2^w)-1)
eq = [(a, n) for (a, n), v in info.items() if n == a*(2**(2**v[2])-1)]
gt = [(a, n) for (a, n), v in info.items() if n > a*(2**(2**v[2])-1)]
print("n == a*A_w:", eq, " n > a*A_w:", gt)
big = [(a, n) for (a, n) in info if n > 10**9]
print(">1e9:", len(big), ">1e10:", sum(1 for a, n in big if n > 10**10), "max:", max((n, a) for a, n in info))
t1 = t2 = 0; neither = []
for a, n in sorted(big):
    I = any(a % c == 0 and n % c == 0 and (n // c) in sol[a // c] for c in range(2, a + 1))
    fs = [x for x in info[(a, n)][3].split('*') if '^' not in x]   # primes with exponent 1
    II = any(n // int(q) in sol[b] and int(q) * b == n // int(q) + a + b for q in fs for b in range(1, 101))
    t1 += I; t2 += II
    if not I and not II: neither.append((a, n, info[(a, n)][3]))
print("type I", t1, "type II", t2, "neither", len(neither))
for x in neither: print("  ", *x)
