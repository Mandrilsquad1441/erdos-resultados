# Compare the distribution of f(p)/p on primes in (LO, HI] with the random-factorial model
# (heuristic, BHT-style): n! for n <= m=(p-1)/2 behave like independent uniform residues;
# for n > m, n! = -1 iff k=p-1-n is even with k! = +1 (Wilson reflection), rate 1/(2p) per step;
# for p = 3 (mod 4), m! = +-1 (Mordell) with probability 1/2 each.  Survival S(x) = P(f(p) > x p):
#   p=1(4): S = e^{-x} (x<1/2),  e^{-(x+1/2)/2} (1/2<=x<1);   p=3(4): same but times 1/2 for x>=1/2.
# Usage: model1072.py LO HI file1 file2 ...   (files "p f", sorted)
import sys, math
LO, HI = int(sys.argv[1]), int(sys.argv[2])
C = 1 + 9 * math.log(2)
tests = [("f<=p/8", lambda p, f: 8*f <= p, 1/8), ("f<=p/4", lambda p, f: 4*f <= p, 1/4),
         ("f<p/(1+9log2)", lambda p, f: f*C < p, 1/C),
         ("f<=p/2", lambda p, f: 2*f <= p, 0.5), ("f<=3p/4", lambda p, f: 4*f <= 3*p, 0.75),
         ("f<=p-2", lambda p, f: f <= p-2, 1.0 - 1e-12)]
def F(x, r):  # model P(f <= x p) for residue class r = p mod 4, x in (0,1)
    if x < 0.5: return 1 - math.exp(-x)
    s = math.exp(-(x + 0.5) / 2)
    return 1 - (s if r == 1 else s / 2)
obs = [0]*len(tests); exp_ = [0.0]*len(tests); var = [0.0]*len(tests); n = 0
for fn in sys.argv[3:]:
    for line in open(fn):
        p, f = map(int, line.split())
        if p <= LO or p > HI or p < 5: continue
        n += 1; r = p % 4
        for i, (nm, t, x) in enumerate(tests):
            obs[i] += t(p, f); q = F(x, r); exp_[i] += q; var[i] += q*(1-q)
print(f"primes in ({LO},{HI}]: {n}")
for i, (nm, t, x) in enumerate(tests):
    print(f"{nm:16s} observed {obs[i]:9d} ({obs[i]/n:.5f})  model {exp_[i]:11.1f} ({exp_[i]/n:.5f})  z = {(obs[i]-exp_[i])/math.sqrt(var[i]):+.2f}")
