# Bateman-Horn (heuristic) expectation of #A1, #A2 in the window (N, N+H]:
#   sum over a = 2^u (A1) or a = 2^u 3^v (A2) of C(a) * int_{N/a}^{(N+H)/a} dt / (log t * log(a t + 1)),
#   C(a) = 2*C2 * prod_{p | a, p > 2} (p-1)/(p-2)  (= 2*C2 for v = 0, 4*C2 for v >= 1).
# Terms whose q-interval lies below 100 are omitted (negligible). Heuristic only.
import sys, math
C2 = 0.66016181584686957392781211
def integral(a, lo, hi, n=200):
    lo = max(lo, 2.0)
    if hi <= lo: return 0.0
    h = (hi - lo) / n; s = 0.0
    f = lambda t: 1.0 / (math.log(t) * math.log(a * t + 1))
    for i in range(n + 1):
        w = 1 if i in (0, n) else (4 if i % 2 else 2)
        s += w * f(lo + i * h)
    return s * h / 3
N, H = int(sys.argv[1]), int(sys.argv[2])
E1 = E2 = 0.0
a2 = 2
while a2 < N + H:
    a = a2; v = 0
    while a < N + H:
        lo, hi = N / a, (N + H) / a
        if hi >= 100:
            I = integral(a, lo, hi)
            c = 2 * C2 * (2 if v else 1)
            E2 += c * I
            if v == 0: E1 += c * I
        a *= 3; v += 1
    a2 *= 2
print(N, H, round(E1, 1), round(E2, 1))
