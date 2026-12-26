#!/usr/bin/env python3
# Driver for program A: computes b_t = floor((n!)^(1/t)) exactly (integer Newton), handles every t
# with b_t >= 2^62 by a divisor count, and passes the remaining (t, b_t) to the C program ./fa.
# usage: python3 drive_a.py n_min n_max outfile
import sys, math, subprocess, time

def iroot_newton(N, k):
    # floor of N^(1/k), integer Newton from an upper start
    if N < 2: return N
    x = 1 << ((N.bit_length() + k - 1) // k)  # >= true root
    while True:
        y = ((k - 1) * x + N // x ** (k - 1)) // k
        if y >= x: break
        x = y
    while x ** k > N: x -= 1
    while (x + 1) ** k <= N: x += 1
    return x

def main():
    a, b, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    LIM = 1 << 62
    with open(out, 'a') as fo:
        for n in range(a, b + 1):
            t0 = time.time()
            F = math.factorial(n)
            M = n - 3
            small, bigflag = [], []
            for t in range(2, n):
                bt = iroot_newton(F, t)
                assert bt ** t < F < (bt + 1) ** t
                if bt < LIM:
                    small.append((t, bt))
                else:
                    # all t factors would be distinct divisors of n! in [bt-M+1, bt+M]
                    cnt = sum(1 for d in range(bt - M + 1, bt + M + 1) if F % d == 0)
                    if cnt >= t: bigflag.append((t, cnt))
            if bigflag:
                fo.write(f"n={n} BIGFLAG {bigflag}\n"); fo.flush(); continue
            inp = f"{n}\n{len(small)}\n" + "".join(f"{t} {bt}\n" for t, bt in small)
            r = subprocess.run([sys.argv[4] if len(sys.argv)>4 else "./fa"], input=inp, capture_output=True, text=True)
            fo.write(r.stdout.strip() + f" time={time.time()-t0:.2f}s\n"); fo.flush()
            if r.returncode != 0:
                fo.write(f"n={n} ERROR rc={r.returncode} {r.stderr}\n"); fo.flush()

main()
