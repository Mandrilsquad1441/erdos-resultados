# Statistics of the list of holes (integers omitted by Hofstadter's sequence, Erdos 423).
# usage: python3 analysis423.py HOLESFILE KMAX      (the file must list every hole < 2^KMAX)
import sys, math, hashlib
fn, KMAX = sys.argv[1], int(sys.argv[2])
data = open(fn, 'rb').read()
print("file sha256:", hashlib.sha256(data).hexdigest())
H = [int(x) for x in data.split()]
assert all(H[i] < H[i+1] for i in range(len(H)-1))
top = 1 << KMAX
assert H[-1] < top
print("holes below 2^%d: %d" % (KMAX, len(H)))
import bisect
def cnt_le(x): return bisect.bisect_right(H, x)
def is_prime(n):
    if n < 2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n % p == 0: return n == p
    d = n - 1; s = 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2,3,5,7,11,13,17):      # deterministic below 3.4e14
        x = pow(a, d, n)
        if x == 1 or x == n - 1: continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
print("\nk  H(2^k) [holes <= 2^k]  ratio  H*ln(2^k)/2^(k/2)  holes in [2^(k-1),2^k)")
prev = None
for k in range(4, KMAX + 1):
    x = 1 << k
    c = cnt_le(x) if k < KMAX else len(H)      # 2^KMAX itself is not decided
    tag = "" if k < KMAX else "  (holes < 2^%d; 2^%d itself not decided)" % (k, k)
    inb = bisect.bisect_left(H, x) - bisect.bisect_left(H, x >> 1)
    print("%2d %9d %s %8.4f %8d%s" % (k, c, ("%.4f" % (c / prev)) if prev else "   -  ", c * math.log(x) / math.sqrt(x), inb, tag))
    prev = c
# exact terms: a(n) = n + #holes below a(n)
print()
for n in (10**9, 10**10, 10**11, 10**12, 4*10**12, 5*10**12, 10**13, 15*10**12, 17*10**12):
    a = n
    while True:
        b = n + cnt_le(a)
        if b == a: break
        a = b
    if a < top:
        print("a(%d) = %d   (a(n)-n = %d)" % (n, a, a - n))
# shapes
shape = {"pow2": 0, "p_big": 0, "p_small": 0, "comp": 0}
shape_top = dict(shape); byv = {}; byv_top = {}; odd = []
half = top >> 1
for N in H:
    v = (N & -N).bit_length() - 1; q = N >> v
    byv[v] = byv.get(v, 0) + 1
    if q == 1: s = "pow2"
    elif is_prime(q): s = "p_big" if q > (1 << (v + 1)) else "p_small"
    else: s = "comp"
    shape[s] += 1
    if N >= half: shape_top[s] += 1; byv_top[v] = byv_top.get(v, 0) + 1
    if v == 0: odd.append(N)
n = len(H); nt = sum(shape_top.values())
print("\nshape of the holes N = 2^v q (q odd): all holes below 2^%d / holes in [2^%d, 2^%d)" % (KMAX, KMAX-1, KMAX))
for s, name in (("p_big", "q prime, q > 2^(v+1)"), ("comp", "q composite"), ("p_small", "q prime, q < 2^(v+1)"), ("pow2", "q = 1")):
    print("  %-22s %8d %6.2f %%   %8d %6.2f %%" % (name, shape[s], 100*shape[s]/n, shape_top[s], 100*shape_top[s]/nt))
print("powers of two that are holes:", [N.bit_length()-1 for N in H if N & (N-1) == 0])
print("odd holes: %d, largest %d; odd holes in [2^%d,2^%d): %d" % (len(odd), odd[-1], KMAX-1, KMAX, sum(1 for x in odd if x >= half)))
print("\nholes by 2-adic valuation v: all / top dyadic range")
for v in sorted(byv): print("  v=%2d %8d %8d" % (v, byv[v], byv_top.get(v, 0)))
# gaps
adj = [(H[i], H[i+1]) for i in range(n-1) if H[i+1] - H[i] == 1]
print("\npairs of adjacent holes (h, h+1):", adj)
i0 = bisect.bisect_left(H, 396)
mg = min((H[i+1]-H[i], H[i]) for i in range(i0, n-1))
print("least difference between consecutive holes >= 396: %d (first at %d)" % mg)
for k in range(26, KMAX + 1):
    a, b = bisect.bisect_left(H, 1 << (k-1)), bisect.bisect_left(H, 1 << k)
    g = max((H[i+1]-H[i], H[i]) for i in range(max(a-1,0), b-1))
    m = min((H[i+1]-H[i], H[i]) for i in range(max(a-1,0), b-1))
    print("  holes up to 2^%d: largest gap ending in [2^%d,2^%d) = %d after %d ; smallest = %d after %d" % (k, k-1, k, g[0], g[1], m[0], m[1]))
