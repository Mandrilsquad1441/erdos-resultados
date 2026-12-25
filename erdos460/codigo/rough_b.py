# Programa B (independiente del A): R(n) = roughSum(n) de Erdos #460 para 2 <= n <= N.
# R(n) = F1(n) - U(n) + C(n) - K(n) + V(n), donde
#   F1(n) = sum_{a<=isqrt(n), a<n} [n-a=1 o lpf(n-a)>a]/a            (definicion directa, a pequeno)
#   U(n)  = sum_{a<=isqrt(n), n-a primo, n-a>a} 1/a                   (ya contados en F1)
#   C(n)  = sum_{p primo < n} 1/(n-p)                                 (convolucion por FFT)
#   K(n)  = sum_{p primo <= n/2} 1/(n-p)                              (serie de Taylor en p/n <= 1/2)
#   V(n)  = 1/(n-1) si n-1 > isqrt(n)                                  (termino n-a=1)
# Uso: python3 rough_b.py N salida.npy
import sys, numpy as np
N = int(sys.argv[1]); out = sys.argv[2]
isp = np.ones(N + 1, dtype=bool); isp[:2] = False
r = int(np.sqrt(N)) + 1
for p in range(2, r + 1):
    if isp[p]:
        isp[p*p::p] = False
lpf = np.zeros(N + 1, dtype=np.int32)
for p in np.nonzero(isp[:r + 1])[0]:
    idx = np.arange(p, N + 1, p, dtype=np.int32)
    sel = lpf[idx] == 0
    lpf[idx[sel]] = p
    del idx, sel
rest = np.nonzero(lpf == 0)[0]
lpf[rest] = rest.astype(np.int32); del rest
assert np.array_equal(isp[2:], lpf[2:] == np.arange(2, N + 1, dtype=np.int32))
def isqrt_arr(lo, hi):
    n = np.arange(lo, hi + 1, dtype=np.int64)
    s = np.floor(np.sqrt(n.astype(np.float64))).astype(np.int64)
    s[(s + 1) ** 2 <= n] += 1
    s[s ** 2 > n] -= 1
    return s
R = np.zeros(N + 1)
amax = int(isqrt_arr(N, N)[0])
for a in range(1, amax + 1):
    n0 = max(a * a, a + 1)
    if n0 > N: break
    m = np.arange(n0 - a, N - a + 1, dtype=np.int32)
    rough = (m == 1) | (lpf[m] > a)
    prim_big = isp[m] & (m > a)
    R[n0:] += (rough.astype(np.float64) - prim_big.astype(np.float64)) / a
    del m, rough, prim_big
del lpf
# V
for lo in range(2, N + 1, 1 << 20):
    hi = min(N, lo + (1 << 20) - 1)
    n = np.arange(lo, hi + 1, dtype=np.int64); s = isqrt_arr(lo, hi)
    R[lo:hi + 1] += np.where(n - 1 > s, 1.0 / (n - 1), 0.0)
# C por FFT (longitud L >= 2N; solo n=0 sufre aliasing)
L = 1
while L < 2 * N: L *= 2
chi = isp.astype(np.float64)
Fc = np.fft.rfft(chi, L); del chi
w = np.zeros(N + 1); w[1:] = 1.0 / np.arange(1, N + 1, dtype=np.float64)
Fw = np.fft.rfft(w, L); del w
Fc *= Fw; del Fw
C = np.fft.irfft(Fc, L); del Fc
R += C[:N + 1]; del C
# K por Taylor, bloque diadico a bloque diadico
primes = np.nonzero(isp)[0]
KT = 48
j = 1
while (1 << j) <= N:
    b = 1 << j; e = min((1 << (j + 1)) - 1, N)
    ns = np.arange(b, e + 1, dtype=np.float64)
    cnt = np.searchsorted(primes, np.arange(b, e + 1) // 2, side='right')
    ps = primes[primes <= e // 2].astype(np.float64)
    s = float(b)
    acc = np.zeros(e - b + 1)
    ratio = s / ns
    powp = np.ones(len(ps)); powr = np.ones(e - b + 1)
    for k in range(KT):
        cs = np.concatenate(([0.0], np.cumsum(powp)))   # cs[c] = sum_{i<c} (p_i/s)^k
        acc += cs[cnt] * powr
        powp *= ps / s; powr *= ratio
    R[b:e + 1] -= acc / ns
    j += 1
R[:2] = 0.0
np.save(out, R)
print("hecho N=%d" % N)
