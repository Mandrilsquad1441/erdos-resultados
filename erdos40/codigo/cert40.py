#!/usr/bin/env python3
"""
Erdos #40, finite model psi(m) of Grekos-Haddad-Helou-Pihko.
Exact certificate that NO weak Sidon set {0 <= a_1 < ... < a_m} with a_k <= f(k) exists.
(weak Sidon: the sums a_i + a_j, i < j, are pairwise distinct; equivalently max ordered r <= 3.)

Default f(k) = k^2.  Usage:
    python3 cert40.py basic  m u          # Theorem A (no caps)          e.g. 130 1488
    python3 cert40.py capped m u          # Theorem B (caps+integrality)  e.g. 121 1370
    optional trailing args:  num den      # use f(k) = floor(k^2*num/den) (toy cases)

Inequality (box windows of length u, y in Y = {-u+1, ..., f(m)}, w_y = |A cap [y, y+u-1]|):
  UB  = u m + u(u-1) + 2 sum_{d=1}^{min(m-2,u-1)} (u-d)  >=  sum_y w_y^2           (Lemmas 1-3)
  c(q) = sum_k g(q - f(k)),  g(t) = min(u, max(0, t+u-1)),  c(-u+1)=0, c(f(m)+1)=u m
  dc_y = c(y+1) - c(y)
  basic : sum_y w_y^2 >= sum_y [2 lam_y dc_y - lam_y^2]                     (lam nonincreasing)
  capped: sum_y w_y^2 >= sum_y [2 lam_y dc_y + min_{w in Z, 0<=w<=U_y} (w^2 - 2 lam_y w)]
          U_y = Fub(n_y), n_y = |[y,y+u-1] cap [0,f(m)]|,
          Fub(n) = max k with (k<=1 or k(k-1)/2 - (k-2) <= n-1)               (Lemma 4)
lam = Lam/Q with integers Lam (Q = 10^6); every quantity is an exact Python integer.
lam is produced heuristically (concave majorant / pool-adjacent-violators); the proof only
needs that it is nonincreasing, which is asserted.
"""
import sys, math

def fvals(m, num=1, den=1):
    return [(k * k * num) // den for k in range(1, m + 1)]

def barrier(u, F):
    """c(q) for q = Y0 .. Y1+1 (list index q-Y0), Y0=-u+1, Y1=F[-1]; via second differences."""
    Y0, Y1 = -(u - 1), F[-1]
    n = Y1 - Y0 + 2
    inc = [0] * (n + 1)
    for Fk in F:                      # g(q+1-Fk)-g(q-Fk) = 1  iff  Fk-u+1 <= q <= Fk
        inc[Fk - u + 1 - Y0] += 1
        inc[Fk - Y0 + 1] -= 1
    c, cur, val = [0] * n, 0, 0
    for i in range(n):
        c[i] = val
        cur += inc[i]
        val += cur
    return Y0, Y1, c

def barrier_direct(u, F, Y0, Y1):
    return [sum(min(u, max(0, q - Fk + u - 1)) for Fk in F) for q in range(Y0, Y1 + 2)]

def Fub(n):
    if n <= 0:
        return 0
    k = 1
    while (k + 1) * k // 2 - (k - 1) <= n - 1:   # test k+1
        k += 1
    return k

def upper_bound(m, u):
    T = min(m - 2, u - 1)
    return u * m + u * (u - 1) + 2 * sum(u - d for d in range(1, T + 1))

def hmin(L, Q, U):
    """exact min over integers 0<=w<=U of Q^2 w^2 - 2 Q L w  (= Q^2 (w^2 - 2 lam w), lam=L/Q)."""
    cands = {0, U, min(max(L // Q, 0), U), min(max(L // Q + 1, 0), U)}
    return min(Q * Q * w * w - 2 * Q * L * w for w in cands)

def lam_concave_majorant(c, Q):
    """slopes of least concave majorant of (i, c[i]); floor(Q*slope)."""
    xs, ys, H = range(len(c)), c, []
    for i in xs:
        while len(H) >= 2:
            i1, i2 = H[-2], H[-1]
            if (ys[i2] - ys[i1]) * (i - i1) <= (ys[i] - ys[i1]) * (i2 - i1):
                H.pop()
            else:
                break
        H.append(i)
    Lam = [0] * (len(c) - 1)
    for a, b in zip(H, H[1:]):
        v = ((ys[b] - ys[a]) * Q) // (b - a)
        for j in range(a, b):
            Lam[j] = v
    return Lam

def lam_pav_capped(dc, U, Q):
    """maximise sum_y [2 lam dc_y + min_w (w^2-2 lam w)] over nonincreasing lam (PAV, floats)."""
    def block_lam(s, caps):
        if s <= 0:
            return 0.0
        mx = max(caps)
        if sum(caps) < s:
            return float(mx) + 1.0          # caps cannot absorb the mass: any large value
        lo, hi = 0, mx
        while lo < hi:
            mid = (lo + hi) // 2
            if sum(min(mid, x) for x in caps) >= s:
                hi = mid
            else:
                lo = mid + 1
        return float(lo) if sum(min(lo, x) for x in caps) == s else lo - 0.5
    blocks = []
    for i in range(len(dc)):
        b = [i, i + 1, dc[i], 0.0]
        b[3] = block_lam(b[2], U[b[0]:b[1]])
        blocks.append(b)
        while len(blocks) >= 2 and blocks[-2][3] < blocks[-1][3]:
            b2 = blocks.pop(); b1 = blocks.pop()
            nb = [b1[0], b2[1], b1[2] + b2[2], 0.0]
            nb[3] = block_lam(nb[2], U[nb[0]:nb[1]])
            blocks.append(nb)
    Lam = [0] * len(dc)
    for s, e, _, l in blocks:
        v = math.floor(l * Q)
        for j in range(s, e):
            Lam[j] = v
    return Lam

def certify(mode, m, u, num=1, den=1, Q=10**6, direct=False):
    F = fvals(m, num, den)
    assert F[0] >= 0
    Y0, Y1, c = barrier(u, F)
    if direct:
        assert c == barrier_direct(u, F, Y0, Y1), "barrier mismatch"
    total = u * m
    assert c[0] == 0 and c[-1] == total
    dc = [c[i + 1] - c[i] for i in range(len(c) - 1)]          # y = Y0 .. Y1
    if mode == "basic":
        Lam = lam_concave_majorant(c, Q)
    else:
        U = [Fub(min(Y0 + i + u - 1, Y1) - max(Y0 + i, 0) + 1) for i in range(len(dc))]
        Lam = lam_pav_capped(dc, U, Q)
    assert len(Lam) == len(dc)
    assert all(Lam[i] >= Lam[i + 1] for i in range(len(Lam) - 1)), "lambda not nonincreasing"
    if mode == "basic":
        LBQ2 = sum(2 * Q * L * d - L * L for L, d in zip(Lam, dc))
    else:
        LBQ2 = sum(2 * Q * L * d + hmin(L, Q, Uy) for L, d, Uy in zip(Lam, dc, U))
    UBQ2 = upper_bound(m, u) * Q * Q
    return LBQ2, UBQ2

if __name__ == "__main__":
    mode, m, u = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    num = int(sys.argv[4]) if len(sys.argv) > 4 else 1
    den = int(sys.argv[5]) if len(sys.argv) > 5 else 1
    Q = 10**6
    L, U = certify(mode, m, u, num, den, Q, direct=True)
    diff = L - U
    print(f"mode={mode} m={m} u={u} f(k)=floor(k^2*{num}/{den}) Q={Q}")
    print(f"  Q^2*LB = {L}")
    print(f"  Q^2*UB = {U}")
    print(f"  LB-UB  = {diff // (Q*Q)} + {diff % (Q*Q)}/{Q*Q}   ->  CERTIFIED = {diff > 0}")
