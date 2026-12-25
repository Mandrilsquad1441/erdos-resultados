#!/usr/bin/env python3
"""verify663.py -- standard-library checks for the table of M_k(Q) = min{n >= 1 : q(n,k) >= Q}
(Erdos #663; q(n,k) = least prime not dividing (n+1)...(n+k)).

For every row "k Q n" (or "k Q |S| n") of the table file:
  (1) witness: every prime p < Q divides some n+i, 1 <= i <= k (literal big-integer division),
      and q(n,k) is computed from the definition;
  (2) for rows whose CRT search space k^m is at most ENUM (m = #{primes k < p < Q}), the
      minimum is recomputed by enumerating ALL k^m admissible residue classes (no MITM, no
      wheel, no pruning): every n with q(n,k) >= Q lies in one of these classes, and the least
      positive representative of the classes is the minimum;
  (3) for rows whose answer is at most DIRECT, the minimum is recomputed by testing every
      n = 1, 2, ... from the definition (pure Python, slow; small rows only).
Usage: python3 -I verify663.py table.txt [ENUM] [DIRECT]
Exit status 0 iff every check passes.
"""
import sys
from itertools import product


def primes_below(x):
    s = bytearray([1]) * max(x, 2)
    s[0] = s[1] = 0
    for i in range(2, int(x ** 0.5) + 1):
        if s[i]:
            s[i * i::i] = bytearray(len(s[i * i::i]))
    return [i for i in range(x) if s[i]]


PR = primes_below(2000)


def q_of(n, k):
    for p in PR:
        if not any((n + i) % p == 0 for i in range(1, k + 1)):
            return p
    raise ValueError("q > 2000")


def crt_min(k, Q):
    """least positive n with n = -i_p (mod p), 1<=i_p<=k, for all primes k<p<Q,
    by full enumeration of the k^m classes (built incrementally)."""
    ps = [p for p in PR if k < p < Q]
    classes = [(0, 1)]  # (residue, modulus) -- all share the modulus
    res = [0]
    M = 1
    for p in ps:
        inv = pow(M % p, p - 2, p)
        new = []
        for r in res:
            rm = r % p
            for i in range(1, k + 1):
                s = ((p - i - rm) * inv) % p
                new.append(r + M * s)
        res = new
        M *= p
    best = min(r if r > 0 else M for r in res)
    return best


def direct_min(k, Q, limit):
    n = 1
    while n <= limit:
        if q_of(n, k) >= Q:
            return n
        n += 1
    return None


def main():
    fn = sys.argv[1]
    ENUM = int(float(sys.argv[2])) if len(sys.argv) > 2 else 2_000_000
    DIRECT = int(float(sys.argv[3])) if len(sys.argv) > 3 else 200_000
    ok_all = True
    n_rows = n_enum = n_direct = 0
    for line in open(fn):
        f = line.split()
        if len(f) < 3 or f[0].startswith('#'):
            continue
        k, Q, n = int(f[0]), int(f[1]), int(f[-1])   # rows "k Q n" or "k Q |S| n"
        n_rows += 1
        m = sum(1 for p in PR if k < p < Q)
        ok = True
        # (1) witness
        for p in PR:
            if p >= Q:
                break
            if not any((n + i) % p == 0 for i in range(1, k + 1)):
                ok = False
        qv = q_of(n, k)
        if qv < Q:
            ok = False
        tag = "witness ok q=%d" % qv
        # (2) full enumeration of classes
        if k ** m <= ENUM:
            e = crt_min(k, Q)
            n_enum += 1
            tag += "; enum(%d classes)=%s" % (k ** m, "ok" if e == n else "MISMATCH %d" % e)
            ok = ok and (e == n)
        # (3) direct search
        if n <= DIRECT:
            d = direct_min(k, Q, n)
            n_direct += 1
            tag += "; direct=%s" % ("ok" if d == n else "MISMATCH %s" % d)
            ok = ok and (d == n)
        print(k, Q, n, ("PASS " if ok else "FAIL ") + tag)
        ok_all = ok_all and ok
    print("rows=%d enumerated=%d direct=%d -> %s" % (n_rows, n_enum, n_direct, "ALL PASS" if ok_all else "SOME FAIL"))
    sys.exit(0 if ok_all else 1)


if __name__ == "__main__":
    main()
