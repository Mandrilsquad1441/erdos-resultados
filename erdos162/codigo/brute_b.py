# Program B (independent): literal enumeration of ALL subsets X of ALL strings, exact rationals.
# String c in {R,B}^t; edge (i<j) gets colour c[i].  X is alpha-poor iff some colour has
# <= alpha*C(|X|,2) edges inside X.  Checks: (1) min over strings of the largest poor set
# is >= floor(t/D) (exact floor with D = 1 - sqrt(a) + sqrt(1-a), decided in rationals);
# (2) the block string B^a R^(t-a), a = floor((1-sqrt(alpha)) t / D), has no poor set of size
# >= t/D + 1/(1-sqrt(alpha)) + 1 (sharpness bound from the write-up).
from fractions import Fraction as Fr
import itertools, sys, math

def ds_le_t(s, t, al):
    # exact test of D*s <= t, i.e. s*(sqrt(1-al)-sqrt(al)) <= t-s
    u = t - s
    if u < 0: return False
    lhs = s*s - u*u          # need s^2(1-2sqrt(al(1-al))) <= u^2  <=>  s^2-u^2 <= 2 s^2 sqrt(al(1-al))
    if lhs <= 0: return True
    return lhs*lhs <= 4*s**4*al*(1-al)

def floor_t_over_D(t, al):
    s = 0
    while ds_le_t(s+1, t, al): s += 1
    return s

def largest_poor(c, al):
    t = len(c); best = 0
    for mask in range(1, 1 << t):
        X = [i for i in range(t) if mask >> i & 1]
        n = len(X)
        if n <= best: continue
        red = blue = 0
        for a_ in range(n):
            later = n - 1 - a_
            if c[X[a_]] == 'R': red += later
            else: blue += later
        thr = al * Fr(n*(n-1), 2)
        if red <= thr or blue <= thr: best = n
    return best

alphas = [Fr(0), Fr(1,100), Fr(1,16), Fr(1,9), Fr(1,4), Fr(9,25), Fr(2,5), Fr(9,20), Fr(49,100)]
tmax = int(sys.argv[1]) if len(sys.argv) > 1 else 10
allok = True
for al in alphas:
    sa, sb = math.sqrt(al), math.sqrt(1-al)
    D = 1 - sa + sb
    for t in range(2, tmax+1):
        vals = [largest_poor(''.join(c), al) for c in itertools.product('RB', repeat=t)]
        m = min(vals); f = floor_t_over_D(t, al)
        a = math.floor((1-sa)*t/D + 1e-12)
        blk = 'B'*a + 'R'*(t-a)
        gb = largest_poor(blk, al)
        bound = t/D + 1/(1-sa) + 1
        ok = (m >= f) and (gb < bound)
        allok &= ok
        print(f"alpha={al} t={t} min_largest_poor={m} floor(t/D)={f} block={blk} block_value={gb} sharp_bound={bound:.3f} {'OK' if ok else 'FAIL'}")
print("ALL OK" if allok else "SOME FAIL")
