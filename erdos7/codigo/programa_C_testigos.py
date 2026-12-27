#!/usr/bin/env python3
"""Program C: checks explicit witnesses against the DEFINITION of u(M) (OEIS A399152),
using no lemma.  For each line {"M","n","u","classes"}: (1) M is odd and n = (M-1)/2;
(2) the keys of "classes" are exactly the divisors d > 1 of M and 0 <= r_d < d;
(3) the number of x in {0,...,M-1} with x != r_d (mod d) for every d equals u.
This certifies u(M) <= the stated value (the stated value is attained).  Exit code 1 on any failure.
Usage: python3 -I verify_full.py witnesses.jsonl [--tamper]   (--tamper alters one value and must fail)"""
import sys, json
def main():
    tamper = "--tamper" in sys.argv
    n_ok = n_bad = 0
    with open(sys.argv[1]) as f:
        for i, line in enumerate(f):
            w = json.loads(line)
            M, u = w["M"], w["u"]
            if tamper and i == 0: u += 1
            cls = {int(d): r for d, r in w["classes"].items()}
            divs = [d for d in range(2, M + 1) if M % d == 0]
            ok = (M % 2 == 1 and w["n"] == (M - 1) // 2 and sorted(cls) == divs
                  and all(0 <= cls[d] < d for d in divs))
            if ok:
                covered = bytearray(M)
                for d in divs:
                    r = cls[d]
                    covered[r::d] = b"\x01" * len(range(r, M, d))
                ok = (M - sum(covered) == u)
            if ok: n_ok += 1
            else:
                n_bad += 1; print("FAIL M =", M)
    print("witnesses checked:", n_ok + n_bad, " failures:", n_bad)
    sys.exit(1 if n_bad else 0)
main()
