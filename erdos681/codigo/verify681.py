# verify681.py -- independent certificate checker for Erdos #681 exceptions.
# For a prime p, n = p-1 is an exception iff no k>=1 has n+k composite with lpf(n+k) > k^2.
# This script, for each candidate p:
#   * proves p prime (Lucas test with full trial-division factorisation of p-1),
#   * checks n even (so every even k is killed by the factor 2 of n+k),
#   * for every odd k>=3 with k^4 < n+k: either finds the least prime factor d<=k^2 of n+k
#     by trial division over 2,3,5,7,9,... (first divisor found is prime), or proves n+k prime
#     (Miller-Rabin with the first 13 prime bases, deterministic below 3.3e24; and, with --lucas,
#     also a Lucas proof),
#   * shifts k with k^4 >= n+k need no check: a composite m has lpf(m) <= sqrt(m) <= k^2.
# Prints a certificate line per odd shift: "k m killer" where killer = d or P (prime).
import sys

def mr(n):
    if n < 2: return False
    small = [2,3,5,7,11,13,17,19,23,29,31,37,41]
    for q in small:
        if n % q == 0: return n == q
    d = n-1; s = 0
    while d % 2 == 0: d //= 2; s += 1
    for a in small:
        x = pow(a, d, n)
        if x == 1 or x == n-1: continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else:
            return False
    return True

def factor_td(m):
    """complete factorisation by trial division (returns dict prime->exp)."""
    f = {}
    d = 2
    while d*d <= m:
        while m % d == 0:
            f[d] = f.get(d,0)+1; m //= d
        d += 1 if d == 2 else 2
    if m > 1: f[m] = f.get(m,0)+1
    return f

def lucas_prime(p):
    """Lucas: p prime iff exists a with a^(p-1)=1 and a^((p-1)/q) != 1 for all primes q|p-1.
    The factorisation of p-1 is by complete trial division, so its factors are proven prime."""
    if p < 4: return p in (2,3)
    f = factor_td(p-1)
    for a in range(2, 200):
        if pow(a, p-1, p) != 1: return False
        if all(pow(a, (p-1)//q, p) != 1 for q in f): return True
    return None  # undecided (never happened in our runs)

def certify(p, use_lucas=False, out=None):
    n = p-1
    assert n % 2 == 0 and n >= 2
    lp = lucas_prime(p)
    if lp is not True: return False, 'p not proven prime'
    lines = []
    k = 3; nprime = 0; nkill = 0
    while k**4 < n+k:
        m = n+k
        if mr(m):
            if use_lucas and lucas_prime(m) is not True:
                return False, 'Lucas failed for m=%d' % m
            lines.append('%d %d P' % (k, m)); nprime += 1
        else:
            lim = k*k; d = 3; found = 0
            while d <= lim:
                if m % d == 0: found = d; break
                d += 2
            if not found:
                return False, 'witness k=%d (n+k composite, no factor <= k^2)' % k
            lines.append('%d %d %d' % (k, m, found)); nkill += 1
        k += 2
    if out:
        with open(out,'w') as fh:
            fh.write('# Erdos 681 certificate: p=%d n=%d  (p proven prime by Lucas test)\n' % (p, n))
            fh.write('# n even: every even k>=2 has 2 | n+k, lpf=2<=k^2; k=1: n+1=p is prime.\n')
            fh.write('# odd k from 3 to %d (all k with k^4 < n+k); columns: k, n+k, least prime factor (<=k^2) or P = prime\n' % (k-2))
            fh.write('\n'.join(lines)+'\n')
    return True, 'BAD (exception) verified: %d odd shifts, %d prime, %d killed by d<=k^2' % (len(lines), nprime, nkill)

if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    use_lucas = '--lucas' in sys.argv
    outdir = None
    for a in sys.argv[1:]:
        if a.startswith('--out='): outdir = a[6:]
    for a in args:
        p = int(a)
        ok, msg = certify(p, use_lucas, (outdir + '/cert_p%d.txt' % p) if outdir else None)
        print(p, ok, msg)
