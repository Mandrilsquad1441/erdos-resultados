/* nt64.h -- 64-bit number theory kernel for B913 (independent implementation).
 *
 *   Montgomery arithmetic modulo an odd n < 2^64 (we only use n <= ~1e18+2),
 *   deterministic Miller-Rabin (bases {2,7,61} for n < 4759123141, otherwise
 *   the 7-base set {2,325,9375,28178,450775,9780504,1795265022}, both proven
 *   deterministic in their ranges), Pollard-Brent rho, exact isqrt/icbrt.
 *
 *   Everything here is exact: rho only ever *proposes* a divisor; whether a
 *   number is prime is always decided by the deterministic MR test (or by the
 *   elementary fact "no prime factor <= sqrt(r) => r is 1 or prime").
 */
#ifndef NT64_H
#define NT64_H
#include <stdint.h>
#include <math.h>

typedef uint64_t u64;
typedef uint32_t u32;
typedef unsigned __int128 u128;

typedef struct { u64 n, ni, r1, r2; } mont_t; /* ni = n^-1 mod 2^64, r1 = 2^64 mod n, r2 = 2^128 mod n */

static inline u64 inv64(u64 n) { u64 x = n; for (int i = 0; i < 6; i++) x *= 2 - n * x; return x; }

static inline void mont_init(mont_t *M, u64 n) {
    M->n = n; M->ni = inv64(n);
    M->r1 = (u64)(0 - n) % n;
    M->r2 = (u64)(((u128)M->r1 * M->r1) % n);
}
/* a*b*2^-64 mod n, a,b < n */
static inline u64 mmul(u64 a, u64 b, u64 n, u64 ni) {
    u128 t = (u128)a * b;
    u64 tl = (u64)t, th = (u64)(t >> 64);
    u64 m = tl * ni;
    u64 mh = (u64)(((u128)m * n) >> 64);
    u64 r = th - mh;
    return th < mh ? r + n : r;
}
static inline u64 to_mont(const mont_t *M, u64 a) { return mmul(a % M->n, M->r2, M->n, M->ni); }
static inline u64 mpow(const mont_t *M, u64 b, u64 e) { /* b in Montgomery form */
    u64 r = M->r1;
    while (e) { if (e & 1) r = mmul(r, b, M->n, M->ni); b = mmul(b, b, M->n, M->ni); e >>= 1; }
    return r;
}
static inline u64 gcd64(u64 a, u64 b) {
    if (!a) return b; if (!b) return a;
    int s = __builtin_ctzll(a | b);
    a >>= __builtin_ctzll(a);
    do { b >>= __builtin_ctzll(b); if (a > b) { u64 t = a; a = b; b = t; } b -= a; } while (b);
    return a << s;
}
static inline u64 isqrt64(u64 n) {
    u64 r = (u64)sqrt((double)n);
    while (r > 0 && r * r > n) r--;
    while ((r + 1) * (r + 1) <= n) r++;
    return r;
}
static inline u64 icbrt64(u64 n) {
    u64 r = (u64)cbrt((double)n);
    while (r > 0 && r * r * r > n) r--;
    while ((r + 1) * (r + 1) * (r + 1) <= n) r++;
    return r;
}

/* strong probable-prime test to base a (a reduced mod n, a != 0), n odd */
static inline int sprp(const mont_t *M, u64 a, u64 d, int s) {
    u64 one = M->r1, mone = M->n - M->r1;
    u64 x = mpow(M, to_mont(M, a), d);
    if (x == one || x == mone) return 1;
    for (int i = 1; i < s; i++) {
        x = mmul(x, x, M->n, M->ni);
        if (x == mone) return 1;
        if (x == one) return 0;
    }
    return 0;
}
static int is_prime64(u64 n) {
    static const u64 sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
    if (n < 41 * 41) return 1;
    mont_t M; mont_init(&M, n);
    u64 d = n - 1; int s = __builtin_ctzll(d); d >>= s;
    if (n < 4759123141ULL) {
        static const u64 b3[] = {2, 7, 61};
        for (int i = 0; i < 3; i++) if (!sprp(&M, b3[i] % n, d, s)) return 0;
        return 1;
    }
    static const u64 b7[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (int i = 0; i < 7; i++) {
        u64 a = b7[i] % n;
        if (a == 0) continue;
        if (!sprp(&M, a, d, s)) return 0;
    }
    return 1;
}

/* Same deterministic test, faster for primes: base 2 first (rejects almost all
 * composites), then the remaining bases of the same deterministic set as independent
 * interleaved exponentiation chains (instruction-level parallelism).  Valid for odd
 * n > 41^2 having no prime factor <= 37 (caller guarantees this). */
static inline int sprp_par(const mont_t *M, const u64 *bs, int cnt, u64 d, int s) {
    u64 x[6], a[6], one = M->r1, mone = M->n - M->r1;
    const u64 N = M->n, NI = M->ni;
    for (int i = 0; i < cnt; i++) { u64 b = bs[i] % N; if (b == 0) b = 1; /* a = 0 mod n: skip = pass */ a[i] = to_mont(M, b); x[i] = a[i]; }
    int top = 63 - __builtin_clzll(d);
    for (int bit = top - 1; bit >= 0; bit--) {
        for (int i = 0; i < cnt; i++) x[i] = mmul(x[i], x[i], N, NI);
        if ((d >> bit) & 1) for (int i = 0; i < cnt; i++) x[i] = mmul(x[i], a[i], N, NI);
    }
    /* x[i] = a_i^d */
    int pend[6], np = 0;
    for (int i = 0; i < cnt; i++) {
        if (x[i] == one || x[i] == mone) continue;
        pend[np++] = i;
    }
    for (int r = 1; r < s && np > 0; r++) {
        int k = 0;
        for (int j = 0; j < np; j++) {
            int i = pend[j];
            x[i] = mmul(x[i], x[i], N, NI);
            if (x[i] == mone) continue;          /* this base passes */
            if (x[i] == one) return 0;           /* nontrivial sqrt of 1: composite */
            pend[k++] = i;
        }
        np = k;
    }
    return np == 0;
}
static int is_prime_big(u64 n) {
    mont_t M; mont_init(&M, n);
    u64 d = n - 1; int s = __builtin_ctzll(d); d >>= s;
    if (!sprp(&M, 2, d, s)) return 0;
    if (n < 4759123141ULL) {
        static const u64 b3[] = {7, 61};
        return sprp_par(&M, b3, 2, d, s);
    }
    static const u64 b6[] = {325, 9375, 28178, 450775, 9780504, 1795265022};
    return sprp_par(&M, b6, 6, d, s);
}

/* Pollard-Brent rho: n odd composite (and not a perfect square / cube, though it
 * still works for those, only slower).  Returns a nontrivial divisor of n. */
static u64 rho_brent(u64 n, u64 *iters) {
    mont_t M; mont_init(&M, n);
    const u64 N = n, NI = M.ni;
    u64 it = 0;
    for (u64 c = 1; c < 1000; c++) {
        u64 y = (c * 7 + 3) % N, x = y, ys = y, q = M.r1, g = 1, r = 1;
        const u64 bm = 128;
        do {
            x = y;
            for (u64 i = 0; i < r; i++) { y = mmul(y, y, N, NI) + c; if (y >= N) y -= N; }
            it += r;
            for (u64 k = 0; k < r && g == 1; k += bm) {
                ys = y;
                u64 lim = (r - k < bm) ? r - k : bm;
                for (u64 i = 0; i < lim; i++) {
                    y = mmul(y, y, N, NI) + c; if (y >= N) y -= N;
                    q = mmul(q, x > y ? x - y : y - x, N, NI);
                }
                it += lim;
                g = gcd64(q, N);
            }
            r <<= 1;
        } while (g == 1);
        if (g == N) {
            do {
                ys = mmul(ys, ys, N, NI) + c; if (ys >= N) ys -= N;
                g = gcd64(x > ys ? x - ys : ys - x, N);
            } while (g == 1);
        }
        if (g != N && g != 1) { if (iters) *iters += it; return g; }
    }
    /* never expected; exact fallback by trial division */
    for (u64 p = 3; p * p <= n; p += 2) if (n % p == 0) return p;
    return n;
}
#endif
