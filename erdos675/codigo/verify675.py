#!/usr/bin/env python3
# verify675.py -- independent check (Python 3 + numpy) of a table "N T(N)" for OEIS A401757:
# T(N) = least t>=1 with (j squarefree <=> j+t squarefree) for all 1<=j<=N.
# Written separately from t675w.c.  For every plateau [N1,N2] with value T (previous value Tprev):
#  (V) validity: for all j<=N2, sqf(j)==sqf(j+T)                     (exact, Python integers)
#  (M) minimality: no t with Tprev <= t < T is valid for [1,N1].
#      (any t<T valid for N1 is valid for N1-1, hence >= Tprev by the previous step; induction on plateaus)
#      All t in [Tprev,T) with t mod p^2 in A_p(N1) for every prime p<=sqrt(N1) are enumerated
#      (A_p(N) = residues r such that every j<=N with j == -r mod p^2 is non-squarefree; a valid t must
#      satisfy t mod p^2 in A_p(N) because p^2 | j+t forces j+t, hence j, to be non-squarefree).
#      Each of them is then refuted by an explicit exact mismatch (j, q): either a squarefree j with
#      q^2 | j+t, or a non-squarefree j for which j+t is proved squarefree.
# Usage: python3 verify675.py table.txt [Nfrom Nto [V]]     (with V: validity (V) only, skip (M))
import sys, math, time
import numpy as np

def primes_upto(n):
    s = np.ones(n+1, dtype=bool); s[:2] = False
    for i in range(2, int(n**0.5)+1):
        if s[i]: s[i*i::i] = False
    return np.nonzero(s)[0]

PL = 20000100
PR = primes_upto(PL).astype(np.int64)

SMALL_SQ = [int(p)*int(p) for p in PR[:168]]      # squares of the primes below 1000

def sqf_small_table(n):
    s = np.ones(n+1, dtype=bool); s[0] = False
    d = 2
    while d*d <= n:
        s[d*d::d*d] = False; d += 1
    return s

def icbrt(x):
    c = int(round(x ** (1.0/3)))
    while c**3 > x: c -= 1
    while (c+1)**3 <= x: c += 1
    return c

def is_squarefree(x):
    """exact; x < PL^3.  Residues mod all primes <= cbrt(x) by a vectorised Horner scheme (limbs of 2^24)."""
    for p2 in SMALL_SQ:                  # quick exit on a small square divisor
        if x % p2 == 0: return False
    c = icbrt(x)
    assert c < PL
    k = int(np.searchsorted(PR, c, side='right'))
    P = PR[:k]
    limbs = []
    y = x
    while y:
        limbs.append(y & 0xFFFFFF); y >>= 24
    r = np.zeros(k, dtype=np.int64)
    for L in reversed(limbs):
        r = ((r << 24) + L) % P          # r < 2^25, (r<<24)+L < 2^49
    rem = x
    for p in P[r == 0]:
        p = int(p)
        rem //= p
        if rem % p == 0: return False
        while rem % p == 0: rem //= p
    # every prime factor of rem exceeds cbrt(x) >= cbrt(rem): rem is 1, a prime, p^2 or p*q
    if rem == 1: return True
    s = math.isqrt(rem)
    return s*s != rem

def check_plateau(N1, N2, T, Tprev, sf, stats):
    # (V)
    for j in range(1, N2+1):
        if bool(sf[j]) != is_squarefree(T+j):
            return "INVALID: mismatch at j=%d" % j
    if N1 == 1:
        return None if T == 1 else "T(1) must be 1"
    if ONLY_V:
        return None
    # (M)
    N = N1
    lo, hi = Tprev, T-1
    width = hi - lo + 1
    sp = [int(p) for p in PR[:200] if p*p <= N]
    A = {}
    for p in sp:
        p2 = p*p
        ok = np.ones(p2, dtype=bool)
        for r in range(p2):
            j = (p2 - r) % p2
            if j == 0: j = p2
            while j <= N:
                if sf[j]: ok[r] = False; break
                j += p2
        A[p] = ok
    # modulus: increasing primes while M*p^2 <= width
    M = 1; modp = []
    for p in sp:
        if M*p*p > width: break
        M *= p*p; modp.append(p)
    rest = [p for p in sp if p not in modp]
    qs = [int(q) for q in PR[:430] if q*q > N]          # filter primes sqrt(N) < q <= ~3000
    # residue classes mod M (Python integers)
    classes = [0]; Mc = 1
    for p in modp:
        p2 = p*p; inv = pow(Mc % p2, -1, p2); new = []
        allowed = [int(r) for r in np.nonzero(A[p])[0]]
        for R in classes:
            Rm = R % p2
            for r in allowed:
                new.append(R + ((r - Rm) * inv % p2) * Mc)
        classes = new; Mc *= p2
    assert Mc == M
    sfN = np.zeros(max(q*q for q in qs)+1 if False else N+1, dtype=bool); sfN[:N+1] = sf[:N+1]
    survivors = []
    nenum = 0
    for R in classes:
        k0 = 0 if R >= lo else -((R - lo) // M)        # ceil((lo-R)/M)
        k1 = (hi - R) // M
        if k1 < k0: continue
        ks = np.arange(k0, k1+1, dtype=np.int64)
        nenum += len(ks)
        for p in rest:
            p2 = p*p
            res = (R % p2 + (ks % p2) * (M % p2)) % p2
            ks = ks[A[p][res]]
            if len(ks) == 0: break
        if len(ks) == 0: continue
        for q in qs:
            q2 = q*q
            res = (R % q2 + (ks % q2) * (M % q2)) % q2
            j = q2 - res                               # the only j<=N (if any) with q^2 | j+t
            bad = (j <= N)
            bad[bad] = sfN[j[bad]]
            ks = ks[~bad]
            if len(ks) == 0: break
        for k in ks: survivors.append(R + int(k)*M)
    survivors.sort()
    stats['enum'] += nenum; stats['surv'] += len(survivors)
    nsf = [j for j in range(1, N+1) if not sf[j]]
    ysf = [j for j in range(1, N+1) if sf[j]]
    for t in survivors:
        refuted = False
        for j in nsf:
            if is_squarefree(t+j): refuted = True; break
        if not refuted:
            for j in ysf:
                if not is_squarefree(t+j): refuted = True; break
        if not refuted:
            return "NOT MINIMAL: t=%d is valid for N=%d" % (t, N)
    return None

ONLY_V = (len(sys.argv) > 4 and sys.argv[4] == 'V')   # 4th argument "V": check validity only, skip (M)

def main():
    rows = [l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
    tab = [(int(a), int(b)) for a, b in rows]
    assert [a for a, _ in tab] == list(range(1, len(tab)+1))
    Nfrom = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    Nto = int(sys.argv[3]) if len(sys.argv) > 3 else len(tab)
    sf = sqf_small_table(len(tab)+10)
    plateaus = []
    for n, t in tab:
        if plateaus and plateaus[-1][2] == t: plateaus[-1][1] = n
        else: plateaus.append([n, n, t])
    ok = True; prev = 0
    for N1, N2, T in plateaus:
        assert T > prev
        if N1 >= Nfrom and N1 <= Nto:
            st = {'enum': 0, 'surv': 0}; t0 = time.time()
            err = check_plateau(N1, N2, T, prev, sf, st)
            print("plateau %d-%d T=%d : %s  (enumerated %d, survivors refuted %d, %.1fs)" % (N1, N2, T, "OK" if err is None else err, st['enum'], st['surv'], time.time()-t0), flush=True)
            ok = ok and err is None
        prev = T
    print("ALL OK" if ok else "FAILURES")

main()
