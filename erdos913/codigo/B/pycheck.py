#!/usr/bin/env python3
"""pycheck.py -- independent Python checker for Erdos #913 / A359747 (B913 lane).

Own factorization: trial division by primes < 2000, then Miller-Rabin with the first
13 prime bases (deterministic for n < 3.3e24) and Pollard rho (Floyd cycle finding,
f(x) = x^2 + c, batched gcd).  No code shared with the C program.

modes:
  verify LISTFILE XMAX        : every n <= XMAX in LISTFILE must satisfy the definition;
                                also checks the file is strictly increasing.
  verifysample LISTFILE K SEED: re-verify K random listed solutions (any size), check order
  complete Y LISTFILE         : independent completeness check up to Y: enumerate ALL
                                powerful m = a^2 b^3 (b squarefree) <= Y+1, factor m-1,
                                m, m+1, collect every solution n <= Y, compare with the
                                LISTFILE restricted to n <= Y.
  omega OMEGAFILE XMAX        : lines "n omega": n is a solution and omega = #distinct primes
                                of n(n+1); prints the omega histogram
  random Y LISTFILE COUNT SEED: random powerful m = a^2 b^3 near Y; n = m-1, m tested from the
                                definition; verdict must equal membership in LISTFILE
  randomp ...                 : same, with a forced to be prime (more candidates/solutions)
  unit X J SEGLOG LIST NS SEED: re-enumerate work unit J of the C program at X in Python,
                                verify its listed solutions and NS sampled candidates
  neg N1 N2 ...               : print factorization and verdict for given n
"""
import sys, math, random

SMALL = [p for p in range(2, 2000) if all(p % q for q in range(2, int(p ** 0.5) + 1))]
MRB = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41]


def is_prime(n):
    if n < 2:
        return False
    for p in MRB:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in MRB:
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def rho(n):
    if n % 2 == 0:
        return 2
    rnd = random.Random(n)
    while True:
        c = rnd.randrange(1, n)
        x = y = rnd.randrange(0, n)
        g = 1
        while g == 1:
            q = 1
            xs, ys = x, y
            for _ in range(64):
                x = (x * x + c) % n
                y = (y * y + c) % n
                y = (y * y + c) % n
                q = q * abs(x - y) % n
            g = math.gcd(q, n)
            if g == n:          # redo this block one step at a time
                x, y = xs, ys
                g = 1
                while g == 1:
                    x = (x * x + c) % n
                    y = (y * y + c) % n
                    y = (y * y + c) % n
                    g = math.gcd(abs(x - y), n)
        if g != n:
            return g


def factor(n):
    """dict prime -> exponent"""
    f = {}
    for p in SMALL:
        if p * p > n:
            break
        while n % p == 0:
            n //= p
            f[p] = f.get(p, 0) + 1
    stack = [n]
    while stack:
        m = stack.pop()
        if m == 1:
            continue
        if is_prime(m):
            f[m] = f.get(m, 0) + 1
            continue
        r = math.isqrt(m)
        if r * r == m:
            stack += [r, r]
            continue
        d = rho(m)
        stack += [d, m // d]
    return f


def is_solution(n):
    e = list(factor(n).values()) + list(factor(n + 1).values())
    return len(e) == len(set(e))


def verify(listfile, xmax):
    prev = 0
    cnt = 0
    with open(listfile) as fh:
        for line in fh:
            n = int(line)
            if n > xmax:
                break
            assert n > prev, ("not increasing", prev, n)
            prev = n
            if not is_solution(n):
                print("FAIL: listed n =", n, "is not a solution", factor(n), factor(n + 1))
                sys.exit(1)
            cnt += 1
    print("verify OK: %d listed solutions <= %d all satisfy the definition (strictly increasing)" % (cnt, xmax))


def verify_sample(listfile, count, seed):
    """re-verify COUNT randomly chosen listed solutions (any size) from the definition,
    and check that the whole file is strictly increasing"""
    rnd = random.Random(seed)
    pick = []                      # reservoir sample, constant memory
    prev = 0
    tot = 0
    with open(listfile) as fh:
        for line in fh:
            n = int(line)
            assert n > prev, ("not increasing", prev, n)
            prev = n
            tot += 1
            if len(pick) < count:
                pick.append(n)
            else:
                r = rnd.randrange(tot)
                if r < count:
                    pick[r] = n
    for n in pick:
        if not is_solution(n):
            print("FAIL: listed n =", n, "is not a solution")
            sys.exit(1)
    print("verify_sample OK: file strictly increasing (%d lines, last %d); %d random entries re-verified"
          % (tot, prev, len(pick)))


def verify_omega(omegafile, xmax):
    """lines 'n omega': n must be a solution and omega = number of distinct primes of n(n+1);
    also recompute the per-decade omega histogram"""
    hist = {}
    cnt = 0
    with open(omegafile) as fh:
        for line in fh:
            a, b = line.split()
            n, om = int(a), int(b)
            if n > xmax:
                break
            f1, f2 = factor(n), factor(n + 1)
            e = list(f1.values()) + list(f2.values())
            if len(e) != len(set(e)) or len(f1) + len(f2) != om:
                print("FAIL at", n, om, f1, f2)
                sys.exit(1)
            hist[om] = hist.get(om, 0) + 1
            cnt += 1
    print("verify_omega OK: %d solutions <= %d, omega histogram %s" % (cnt, xmax, sorted(hist.items())))


def random_check(Y, listfile, count, seed, prime_a=False):
    """randomized completeness/soundness check at large scale: random powerful
    m = a^2 b^3 <= Y+1 (b squarefree <= 60, a random), both n = m-1 and n = m are
    tested from the definition; the verdict must agree with membership in the list."""
    listed = set()
    with open(listfile) as fh:
        for line in fh:
            n = int(line)
            if n > Y:
                break
            listed.add(n)
    rnd = random.Random(seed)
    bs = [b for b in range(1, 61) if squarefree(b)]
    tested = sols = 0
    for _ in range(count):
        b = rnd.choice(bs)
        amax = math.isqrt((Y + 1) // b ** 3)
        a = rnd.randrange(max(1, amax // 2), amax + 1)
        if prime_a:                      # bias towards candidates with distinct exponents
            while not is_prime(a):
                a -= 1
        m = a * a * b ** 3
        for n in (m - 1, m):
            if n < 1 or n > Y:
                continue
            v = is_solution(n)
            tested += 1
            sols += v
            if v != (n in listed):
                print("MISMATCH at n =", n, "definition says", v, "list says", n in listed)
                sys.exit(1)
    print("random_check OK: %d values n = m-1, m (m = a^2 b^3 random, upper half of [1, %d]) tested, "
          "%d solutions, all agree with the list" % (tested, Y, sols))


def is_powerful(n):
    return all(e >= 2 for e in factor(n).values())


def unit_check(X, j, seglog, unitlist, nsample, seed):
    """large-scale check of one work unit j >= 1 of the C program (A in [(j-1)2^seglog, j 2^seglog)).
    Python re-enumerates the unit's candidates m = A^2 s itself (own DFS for s, own primality
    test for A), prints their number (to compare with the C log), checks every listed solution
    from the definition, and tests a random sample of candidates: n = m (m <= X) and n = m-1
    (if m-1 is not powerful) must be listed iff they satisfy the definition."""
    Y = X + 1
    SEG = 1 << seglog
    if j == 0:                       # unit 0: A = 1, the candidates are m = s, s in S
        lo, hi, smax = 1, 1, Y
    else:
        lo, hi = max(2, (j - 1) * SEG), min(j * SEG, math.isqrt(Y) + 1)
        smax = Y // (lo * lo)
    # S: exponents >= 3, pairwise distinct, s <= smax
    qmax = 1
    while (qmax + 1) ** 3 <= smax:
        qmax += 1
    qs = [q for q in range(2, qmax + 1) if is_prime(q)]
    S = []

    def dfs(i, cur, used):
        S.append(cur)
        for k in range(i, len(qs)):
            q = qs[k]
            e0 = 3
            while e0 in used:
                e0 += 1
            if cur * q ** e0 > smax:
                break
            e, pw = 3, q ** 3
            while cur * pw <= smax:
                if e not in used:
                    dfs(k + 1, cur * pw, used | {e})
                e += 1
                pw *= q
    dfs(0, 1, frozenset())
    primes = [a for a in range(lo, hi) if is_prime(a)]
    cands = list(S) if j == 0 else []
    for s_ in S:
        amax = math.isqrt(Y // s_)
        for A in primes:
            if A > amax:
                break
            if s_ % A:
                cands.append(A * A * s_)
    listed = set()
    with open(unitlist) as fh:
        for line in fh:
            listed.add(int(line))
    rnd = random.Random(seed)
    tocheck = sorted(listed)
    if len(tocheck) > 150000:          # keep a single test under ~3 minutes
        tocheck = rnd.sample(tocheck, 150000)
    for n in tocheck:
        if not is_solution(n):
            print("FAIL: listed", n, "is not a solution")
            sys.exit(1)
    sample = rnd.sample(cands, min(nsample, len(cands)))
    tested = sols = 0
    for m in sample:
        for n in (m - 1, m):
            if n < 1 or n > X:
                continue
            v = is_solution(n)
            if n == m - 1 and v and is_powerful(n):
                continue          # attributed to the candidate m' = m-1, not to this unit
            tested += 1
            sols += v
            if v != (n in listed):
                print("MISMATCH n =", n, "definition:", v, "unit list:", n in listed)
                sys.exit(1)
    print("unit_check OK: X=%d unit %d (A in [%d,%d)): |S|=%d, %d primes A, %d candidates (python count), "
          "%d listed solutions (%d of them re-verified from the definition, all OK), %d sampled decisions (%d solutions) agree"
          % (X, j, lo, hi, len(S), len(primes), len(cands), len(listed), len(tocheck), tested, sols))


def squarefree(b):
    for p in SMALL:
        if p * p > b:
            break
        if b % (p * p) == 0:
            return False
    return True


def complete(Y, listfile):
    M = Y + 1
    powerful = set()
    b = 1
    while b ** 3 <= M:
        if squarefree(b):
            a = 1
            while a * a * b ** 3 <= M:
                powerful.add(a * a * b ** 3)
                a += 1
        b += 1
    sols = set()
    for m in powerful:
        fm = factor(m)
        em = list(fm.values())
        assert all(e >= 2 for e in em)
        for n, other in ((m - 1, m - 1), (m, m + 1)):
            if n < 1 or n > Y:
                continue
            e = em + list(factor(other).values())
            if len(e) == len(set(e)):
                sols.add(n)
    listed = []
    with open(listfile) as fh:
        for line in fh:
            n = int(line)
            if n > Y:
                break
            listed.append(n)
    ok = sorted(sols) == listed
    print("complete: %d powerful m <= %d, %d solutions found independently, list has %d -> %s"
          % (len(powerful), M, len(sols), len(listed), "MATCH" if ok else "MISMATCH"))
    if not ok:
        a, b2 = set(listed), sols
        print("only in list:", sorted(a - b2)[:20], " only in python:", sorted(b2 - a)[:20])
        sys.exit(1)


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "verify":
        verify(sys.argv[2], int(float(sys.argv[3])) if 'e' in sys.argv[3] else int(sys.argv[3]))
    elif mode == "complete":
        complete(int(float(sys.argv[2])) if 'e' in sys.argv[2] else int(sys.argv[2]), sys.argv[3])
    elif mode == "verifysample":
        verify_sample(sys.argv[2], int(sys.argv[3]), int(sys.argv[4]))
    elif mode == "omega":
        verify_omega(sys.argv[2], int(float(sys.argv[3])) if 'e' in sys.argv[3] else int(sys.argv[3]))
    elif mode in ("random", "randomp"):
        random_check(int(float(sys.argv[2])) if 'e' in sys.argv[2] else int(sys.argv[2]), sys.argv[3], int(sys.argv[4]), int(sys.argv[5]),
                     prime_a=(mode == "randomp"))
    elif mode == "unit":
        unit_check(int(float(sys.argv[2])) if 'e' in sys.argv[2] else int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]),
                   sys.argv[5], int(sys.argv[6]), int(sys.argv[7]))
    elif mode == "neg":
        for a in sys.argv[2:]:
            n = int(a)
            print(n, factor(n), n + 1, factor(n + 1), "solution" if is_solution(n) else "NOT a solution")
