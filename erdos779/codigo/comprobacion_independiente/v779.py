# Coordinator's independent primality check for the #779 witnesses (written without reading ver779a.py / ver779b.py).
# Lemma used (BLS-type, proof re-checked): x odd, x-1 = F R, gcd(F,R)=1, 6|F, x <= 2F^3, R = 2F s + r (0<=r<2F),
# (s = 0 or r^2-8s not a square), and for each prime q|F some base a with a^(x-1)=1 (mod x), gcd(a^((x-1)/q)-1, x)=1  =>  x prime.
import sys, math, time
def primes_upto(m):
    s = bytearray([1]) * (m + 1); s[0:2] = b'\x00\x00'
    for i in range(2, int(m ** 0.5) + 1):
        if s[i]: s[i*i::i] = bytearray(len(s[i*i::i]))
    return [i for i in range(m + 1) if s[i]]
PR = primes_upto(200000)
def certify(x, smooth):
    """returns (True, info) if the lemma proves x prime using the smooth primes, else (False, reason)"""
    if x % 2 == 0: return False, 'even'
    F, R, fac = 1, x - 1, []
    for q in smooth:
        if R % q == 0:
            e = 0
            while R % q == 0: R //= q; e += 1
            F *= q ** e; fac.append((q, e))
    if F % 6: return False, '6 does not divide F'
    if math.gcd(F, R) != 1: return False, 'gcd'
    if x > 2 * F ** 3: return False, 'x > 2F^3'
    s, r = divmod(R, 2 * F)
    if s != 0 and math.isqrt(r * r - 8 * s) ** 2 == r * r - 8 * s if r * r - 8 * s >= 0 else False: return False, 'r^2-8s is a square'
    left = list(fac); bases_used = []
    cands = [2, 3, 5, 7, 11, 13] + [b for b in PR if b > (smooth[-1] if smooth else 1)][:400]
    for a in cands:
        if not left: break
        if math.gcd(a, x) != 1: continue
        y = pow(a, (x - 1) // math.prod(q ** e for q, e in left), x)   # leaves then get a^((x-1)/q^e)
        out = {}
        def tree(y, items):
            if len(items) == 1: out[items[0][0]] = y; return
            h = len(items) // 2; A, B = items[:h], items[h:]
            mA = math.prod(q ** e for q, e in A); mB = math.prod(q ** e for q, e in B)
            tree(pow(y, mB, x), A); tree(pow(y, mA, x), B)
        tree(y, left)
        still = []
        for q, e in left:
            w = pow(out[q], q ** (e - 1), x)          # = a^((x-1)/q)
            if pow(w, q, x) != 1: return False, 'a^(x-1) != 1 for a=%d: x is composite' % a
            if math.gcd(w - 1, x) == 1: continue
            still.append((q, e))
        if len(still) < len(left): bases_used.append(a)
        left = still
    if left: return False, 'no base found for q in %s' % [q for q, e in left][:5]
    return True, 'F bits %d, bases %s' % (F.bit_length(), bases_used[:6])
if __name__ == '__main__':
    mode = sys.argv[1]
    if mode == 'small':   # soundness: odd x < X using primes <= 13 (F | 30030-smooth part); must never certify a composite
        X = int(sys.argv[2]); sm = [2, 3, 5, 7, 11, 13]; isp = bytearray([1]) * X; isp[0:2] = b'\x00\x00'
        for i in range(2, int(X ** 0.5) + 1):
            if isp[i]: isp[i*i::i] = bytearray(len(isp[i*i::i]))
        bad = cert_p = applicable = nprimes_app = 0
        for x in range(9, X, 2):
            ok, why = certify(x, sm)
            if why in ('6 does not divide F', 'x > 2F^3'): continue
            applicable += 1; nprimes_app += isp[x]
            if ok and not isp[x]: bad += 1; print('CERTIFIED COMPOSITE', x)
            cert_p += ok
        print('small x<%d: lemma applicable to %d odd x (%d primes); certified %d; composites certified: %d' % (X, applicable, nprimes_app, cert_p, bad))
    elif mode == 'products':  # composites (1+uF)(1+vF) and (1+uF)(1+vF)(1+wF) with all factors prime, F in {6,30,210,2310,30030}
        tested = bad = 0
        for F, sm in ((6, [2, 3]), (30, [2, 3, 5]), (210, [2, 3, 5, 7]), (2310, [2, 3, 5, 7, 11]), (30030, [2, 3, 5, 7, 11, 13])):
            fs = [1 + u * F for u in range(1, 400) if all((1 + u * F) % q for q in PR[:200] if q * q <= 1 + u * F)][:40]
            for i in range(len(fs)):
                for j in range(i, len(fs)):
                    for x in [fs[i] * fs[j]] + ([fs[i] * fs[j] * fs[0]] if i < 6 else []):
                        tested += 1; ok, why = certify(x, sm)
                        if ok: bad += 1; print('CERTIFIED COMPOSITE', x, F)
        print('constructed composites tested %d, certified %d' % (tested, bad))
    else:                 # witnesses file: lines "n j k"
        ok_all = True; nrec = 0
        for line in open(mode):
            if not line.strip() or line.startswith('#'): continue
            n, j, k = map(int, line.split()[:3]); t0 = time.time()
            Q = math.prod(PR[:j]); P = math.prod(PR[:n]); p = Q * k + 1; N = P + p
            rng = PR[n - 1] < p < P
            okp, wp = certify(p, PR[:j]); okN, wN = certify(N, PR[:j])
            q3 = Q ** 3 >= P
            good = rng and okp and okN; ok_all &= good; nrec += 1
            print('n=%d j=%d k=%d p_n=%d bits(p)=%d bits(N)=%d range=%s Q^3>=P=%s p:%s (%s) N:%s (%s) %.0fs' % (n, j, k, PR[n-1], p.bit_length(), N.bit_length(), rng, q3, okp, wp, okN, wN, time.time() - t0), flush=True)
        print('records %d, all proved: %s' % (nrec, ok_all))
