#!/usr/bin/env python3
"""Independent verifier for Erdos #688 certificates (stdlib only, exact integers).

Certificate format (one token group per line, tree in preorder):
  N n q P                      header: points 1..n, primes q <= p <= P
  [PREFIX p:a,p:a,...]         optional: residues of the first primes are fixed
  U                            leaf: plain union bound (all weights 1)
  L k x1 w1 ... xk wk          leaf: integer weights w_x > 0 on points x of the current U
  B p r                        branch on the next prime p (r=1: root mirror reduction used)
  C a                          child: prime p takes residue a; followed by its subtree
  E                            end of the children of the current branch node
A leaf with uncovered set U and remaining primes R is valid iff
  sum_{p in R} max_a sum_{x in U, x = a mod p} w_x  <  sum_{x in U} w_x .
A branch node on p is valid iff every residue a mod p is accounted for:
  (i) it has a child, or (ii) U contains no point = a (mod p) and some child exists,
  or (iii) r=1, the node is the root of a full problem (U=[1,n], no prefix) and the
  mirror residue (n+1-a) mod p has a child.
Usage: verify688.py cert.txt[.gz]   -> prints NOCOVER-VERIFIED n q P (or raises)
       verify688.py --cover n q P "p:a p:a ..."   -> checks an explicit covering
       verify688.py --covers file                 -> checks every line "n q P p:a ..." of a file
"""
import sys, gzip


def opentext(path):
    return gzip.open(path, 'rt') if path.endswith('.gz') else open(path)


def primes_between(lo, hi):
    out = []
    for m in range(max(2, lo), hi + 1):
        if all(m % d for d in range(2, int(m ** 0.5) + 1)):
            out.append(m)
    return out


class Bad(Exception):
    pass


def check_leaf(U, R, wts):
    tot = sum(wts.values())
    if tot <= 0:
        raise Bad("nonpositive total weight")
    s = 0
    for p in R:
        sums = [0] * p
        for x, w in wts.items():
            sums[x % p] += w
        s += max(sums)
        if s >= tot:
            raise Bad("leaf inequality fails")
    return True


def verify_cert(path):
    lines = [ln.split() for ln in opentext(path) if ln.strip()]
    pos = 0
    hdr = lines[pos]; pos += 1
    if hdr[0] != 'N':
        raise Bad("no header")
    n, q, P = map(int, hdr[1:4])
    primes = primes_between(q, P)
    U = set(range(1, n + 1))
    k = 0
    prefix = None
    if lines[pos][0] == 'PREFIX':
        prefix = lines[pos][1]
        pos += 1
        for tok in prefix.split(','):
            p, a = map(int, tok.split(':'))
            if p != primes[k]:
                raise Bad("prefix out of order")
            U = {x for x in U if x % p != a}
            k += 1
    stats = {'U': 0, 'L': 0, 'B': 0}

    def node(U, k, is_root):
        nonlocal pos
        t = lines[pos]; pos += 1
        R = primes[k:]
        if t[0] == 'U':
            check_leaf(U, R, {x: 1 for x in U})
            stats['U'] += 1
            return
        if t[0] == 'L':
            cnt = int(t[1])
            if len(t) != 2 + 2 * cnt:
                raise Bad("bad leaf length")
            wts = {}
            for i in range(cnt):
                x, w = int(t[2 + 2 * i]), int(t[3 + 2 * i])
                if x not in U or w <= 0 or x in wts:
                    raise Bad("weight on a point outside U / nonpositive / repeated")
                wts[x] = w
            check_leaf(U, R, wts)
            stats['L'] += 1
            return
        if t[0] == 'B':
            p, r = int(t[1]), int(t[2])
            if k >= len(primes) or p != primes[k]:
                raise Bad("branch prime is not the next prime")
            if r == 1 and not (is_root and len(U) == n and prefix is None):
                raise Bad("mirror reduction used away from the full root")
            done = set()
            while True:
                c = lines[pos]
                if c[0] == 'E':
                    pos += 1
                    break
                if c[0] != 'C':
                    raise Bad("expected child")
                pos += 1
                a = int(c[1])
                if not (0 <= a < p) or a in done:
                    raise Bad("bad/repeated residue")
                done.add(a)
                node({x for x in U if x % p != a}, k + 1, False)
            if not done:
                raise Bad("branch without children")
            for a in range(p):
                if a in done:
                    continue
                if not any(x % p == a for x in U):
                    continue  # (ii) empty class: dominated by any existing child
                if r == 1 and ((n + 1 - a) % p) in done:
                    continue  # (iii) mirror image of a checked residue
                raise Bad("residue %d mod %d not accounted for" % (a, p))
            stats['B'] += 1
            return
        raise Bad("unknown line " + " ".join(t[:3]))

    node(U, k, True)
    if pos != len(lines):
        raise Bad("trailing lines")
    return n, q, P, prefix, stats


def verify_cover(n, q, P, assign):
    primes = primes_between(q, P)
    A = {}
    for tok in assign.split():
        p, a = map(int, tok.split(':'))
        A[p] = a % p
    if sorted(A) != primes:
        raise Bad("assignment primes differ from the primes q..P")
    for x in range(1, n + 1):
        if not any(x % p == a for p, a in A.items()):
            raise Bad("point %d uncovered" % x)
    return True


if __name__ == '__main__':
    if sys.argv[1] == '--covers':
        # file with lines "n q P p:a p:a ..." ; every line is checked
        cnt = 0
        for ln in opentext(sys.argv[2]):
            t = ln.split()
            if not t or t[0].startswith('#'):
                continue
            n, q, P = map(int, t[:3])
            if P > n:
                raise Bad("P > n")
            verify_cover(n, q, P, ' '.join(t[3:]))
            cnt += 1
        print("COVERS-VERIFIED %d lines" % cnt)
    elif sys.argv[1] == '--cover':
        n, q, P = map(int, sys.argv[2:5])
        verify_cover(n, q, P, sys.argv[5])
        print("COVER-VERIFIED n=%d q=%d P=%d" % (n, q, P))
    else:
        n, q, P, prefix, st = verify_cert(sys.argv[1])
        print("NOCOVER-VERIFIED n=%d q=%d P=%d prefix=%s branch=%d lp_leaves=%d union_leaves=%d"
              % (n, q, P, prefix, st['B'], st['L'], st['U']))
