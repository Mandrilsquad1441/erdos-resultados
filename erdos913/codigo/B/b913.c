/* b913.c -- independent exact computation of
 *     C(X) = #{ 1 <= n <= X : all exponents in the factorization of n(n+1) are pairwise distinct }
 * (Erdos problem #913, OEIS A359747).
 *
 * Method (see README.txt for the proof of exhaustiveness):
 *   - every solution n has n or n+1 powerful; that powerful number m <= X+1 has
 *     pairwise distinct exponents (its prime powers are exact parts of n(n+1)).
 *   - such m are exactly m = A^2 * s with s in S = { s : every exponent >= 3, pairwise
 *     distinct }, A = 1 or a prime not dividing s (A = the unique prime with exponent 2).
 *     The representation is unique.  S is enumerated by DFS, A by a segmented sieve.
 *   - for every candidate m we test n = m-1 (if m >= 2) and n = m (if m <= X) by
 *     factoring the neighbour N = m-1 resp. m+1 COMPLETELY: tiny trial division by
 *     odd primes <= B (default B = 211), then deterministic Miller-Rabin + Pollard-Brent
 *     rho on the cofactor, one prime at a time (each prime is divided out fully, so
 *     each p^k found is an exact part of N).  A bitmask of the exponents used so far in
 *     n(n+1) (starting with m's exponents) gives an exact early rejection as soon as an
 *     exponent repeats.
 *   - when m = u^2 is a perfect square, m-1 = (u-1)(u+1) is factored as the two
 *     coprime odd parts of u-1 and u+1 plus the combined power of 2 (exact algebra;
 *     can be disabled with -nosq for cross-checking).
 *   - double counting: n = m-1 is recorded from m only if N = m-1 is NOT powerful
 *     (otherwise n is recorded from m' = N in the branch n = m').
 *
 * usage: b913 X [threads] [listfile] [-omegafile f] [-B bound] [-nosq] [-scalar] [-allpow]
 *              [-countonly] [-sample k] [-units lo hi] [-seg log2] [-q]
 *        X may be given as digits or as 1eK.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include "nt64.h"

static u64 X, Y;           /* Y = X + 1 = bound for m */
static int NTHR = 1;
static int USE_SQ = 1;
static int QUIET = 0;
static int SEGLOG = 18;

/* ---------- trial division table (odd primes <= B) ---------- */
#define MAXTD 4096
static int NTD;
static u64 tdp[MAXTD], tdinv[MAXTD], tdlim[MAXTD];
static u64 TDB = 211;      /* bound */
static u64 BB;             /* (largest td prime + 1)^2 : any r>1 below this with no td prime factor is prime */

/* ---------- S = {s : exponents >= 3, pairwise distinct} ---------- */
typedef struct { u64 s, mask, amax, t, maxp; int om, sq; } sent_t;
static sent_t *S; static size_t NS = 0, CS = 0;
static u32 *pr; static int npr;     /* primes up to cbrt(Y)+ */

static void s_add(u64 s, u64 mask, int om, u64 maxp) {
    if (NS == CS) { CS = CS ? 2 * CS : 1024; S = realloc(S, CS * sizeof(sent_t)); }
    sent_t *e = &S[NS++];
    e->s = s; e->mask = mask; e->om = om; e->maxp = maxp;
    e->amax = isqrt64(Y / s);
    /* s is a square iff all its exponents are even */
    e->sq = (mask & 0xAAAAAAAAAAAAAAAAULL) == 0;   /* bits at odd positions = odd exponents */
    e->t = e->sq ? isqrt64(s) : 0;
    if (e->sq && e->t * e->t != s) { fprintf(stderr, "square bug\n"); exit(1); }
}
static void dfs(int idx, u64 cur, u64 mask, int om, u64 maxp) {
    s_add(cur, mask, om, maxp);
    for (int i = idx; i < npr; i++) {
        u64 q = pr[i];
        int e0 = 3; while ((mask >> e0) & 1) e0++;
        /* does cur * q^e0 <= Y ? */
        u64 lim = Y / cur, pw = 1; int ok = 1;
        for (int e = 0; e < e0; e++) { if (pw > lim / q) { ok = 0; break; } pw *= q; }
        if (!ok) break;
        pw = 1;
        for (int e = 1; ; e++) {
            if (pw > lim / q) break;
            pw *= q;
            if (e >= 3 && !((mask >> e) & 1)) dfs(i + 1, cur * pw, mask | (1ULL << e), om + 1, q);
        }
    }
}
static int cmp_s(const void *a, const void *b) {
    u64 x = ((const sent_t *)a)->s, y = ((const sent_t *)b)->s; return x < y ? -1 : x > y;
}

/* ---------- per-thread context ---------- */
typedef struct {
    u64 *sol; size_t ns, cs;
    u64 ncand, nchk, nrho, rhoit;
} ctx_t;
static void rec(ctx_t *T, u64 n, int om) {
    if (T->ns == T->cs) {
        T->cs = T->cs ? 2 * T->cs : 4096;
        T->sol = realloc(T->sol, T->cs * sizeof(u64));
        if (!T->sol) { fprintf(stderr, "out of memory (solutions)\n"); exit(1); }
    }
    T->sol[T->ns++] = (n << 4) | (u64)om;
}

#define USE(k) do { u64 _b = 1ULL << (k); if (*mask & _b) return 0; *mask |= _b; (*om)++; } while (0)

/* find a prime factor of the composite r (r has no prime factor <= largest td prime) */
static u64 fpf(u64 r, ctx_t *T) {
    for (;;) {
        u64 q = isqrt64(r);
        if (q * q == r) { if (q < BB || is_prime64(q)) return q; r = q; continue; }
        q = icbrt64(r);
        if (q * q * q == r) { if (q < BB || is_prime64(q)) return q; r = q; continue; }
        T->nrho++;
        u64 d = rho_brent(r, &T->rhoit), e = r / d;
        if (e < d) d = e;
        if (d < BB || is_prime64(d)) return d;
        r = d;
    }
}
/* r odd, all prime factors > largest td prime; factor completely, updating mask/om.
 * returns 0 as soon as an exponent repeats. */
static int proc_big(u64 r, u64 *mask, int *om, ctx_t *T) {
    while (r > 1) {
        if (r < BB || is_prime64(r)) { USE(1); return 1; }
        u64 p = fpf(r, T);
        int k = 0; while (r % p == 0) { r /= p; k++; }
        USE(k);
    }
    return 1;
}
/* r odd >= 1 */
static int proc_odd(u64 r, u64 *mask, int *om, ctx_t *T) {
    int i;
    for (i = 0; i < NTD; i++) {
        u64 p = tdp[i];
        if (p * p > r) break;
        u64 iv = tdinv[i], lm = tdlim[i];
        if (r * iv <= lm) {
            int k = 0;
            do { r *= iv; k++; } while (r * iv <= lm);
            USE(k);
        }
    }
    if (r == 1) return 1;
    if (i < NTD) { USE(1); return 1; }          /* r < p^2 with no smaller prime factor: r prime */
    return proc_big(r, mask, om, T);
}
/* N >= 1 arbitrary */
static int check_N(u64 N, u64 *mask, int *om, ctx_t *T) {
    int k = __builtin_ctzll(N);
    if (k) { USE(k); N >>= k; }
    return proc_odd(N, mask, om, T);
}
/* N = u^2 - 1 = (u-1)(u+1), u >= 2 */
static int check_sqm1(u64 u, u64 *mask, int *om, ctx_t *T) {
    u64 a = u - 1, b = u + 1;
    int ka = __builtin_ctzll(a), kb = __builtin_ctzll(b);
    int k = ka + kb;
    if (k) USE(k);
    a >>= ka; b >>= kb;
    if (!proc_odd(a, mask, om, T)) return 0;
    return proc_odd(b, mask, om, T);
}

/* candidate m (powerful, distinct exponents, exponent bitmask mm, omega om_m);
 * if sq, m = u^2 */
static inline void do_cand(u64 m, u64 mm, int om_m, int sq, u64 u, ctx_t *T) {
    T->ncand++;
    if (m >= 2) {          /* n = m-1 (m <= Y = X+1 always) */
        u64 mask = mm; int om = om_m;
        T->nchk++;
        int ok = (sq && USE_SQ) ? check_sqm1(u, &mask, &om, T) : check_N(m - 1, &mask, &om, T);
        if (ok && (mask & 2)) rec(T, m - 1, om);   /* m-1 not powerful, else counted from m'=m-1 */
    }
    if (m <= X) {          /* n = m */
        u64 mask = mm; int om = om_m;
        T->nchk++;
        if (check_N(m + 1, &mask, &om, T)) rec(T, m, om);
    }
}

/* ======================================================================
 * Batched path (default): identical decisions, but the Pollard-rho work of
 * many neighbours is interleaved in KL independent lanes (instruction-level
 * parallelism on the 64x64->128 multiplier).  Each neighbour is an "item" with a
 * resumable state: exponent mask, omega, current big cofactor r (no prime factor
 * <= largest td prime), a second big cofactor nxt (the u+1 part in the u^2-1 split,
 * else 1), and, while waiting for rho, the composite target t | r to be split.
 * ====================================================================== */
typedef struct { u64 nsol, mask, r, nxt, t; int om, br; } item_t;
enum { IT_REJ = 0, IT_ACC = 1, IT_RHO = 2 };
#define IUSE(k) do { u64 _b = 1ULL << (k); if (it->mask & _b) return IT_REJ; it->mask |= _b; it->om++; } while (0)

/* trial division of odd r; remaining cofactor (1, or > 1 with no td prime factor) in *out */
static int td_part(u64 r, item_t *it, u64 *out) {
    int i;
    for (i = 0; i < NTD; i++) {
        u64 p = tdp[i];
        if (p * p > r) break;
        u64 iv = tdinv[i], lm = tdlim[i];
        if (r * iv <= lm) {
            int k = 0;
            do { r *= iv; k++; } while (r * iv <= lm);
            IUSE(k);
        }
    }
    if (r > 1 && i < NTD) { IUSE(1); r = 1; }       /* r < p^2, no smaller prime factor: prime */
    *out = r;
    return IT_ACC;
}
/* t composite, no prime factor <= largest td prime: strip perfect squares/cubes;
 * returns a prime factor, or 0 (and it->t = composite non-square non-cube target for rho) */
static u64 pp_comp(u64 t, item_t *it) {
    for (;;) {
        u64 q = isqrt64(t);
        if (q * q == t) { if (q < BB || is_prime_big(q)) return q; t = q; continue; }
        q = icbrt64(t);
        if (q * q * q == t) { if (q < BB || is_prime_big(q)) return q; t = q; continue; }
        it->t = t; return 0;
    }
}
static int strip_prime(item_t *it, u64 p) {
    u64 r = it->r; int k = 0;
    while (r % p == 0) { r /= p; k++; }
    if (k == 0) { fprintf(stderr, "internal error: p=%llu does not divide r=%llu\n", (unsigned long long)p, (unsigned long long)it->r); exit(3); }
    it->r = r;
    IUSE(k);
    return IT_ACC;
}
static int item_advance(item_t *it) {
    for (;;) {
        while (it->r > 1) {
            u64 r = it->r;
            if (r < BB || is_prime_big(r)) { IUSE(1); it->r = 1; break; }
            u64 p = pp_comp(r, it);
            if (!p) return IT_RHO;
            if (strip_prime(it, p) == IT_REJ) return IT_REJ;
        }
        if (it->nxt > 1) { it->r = it->nxt; it->nxt = 1; continue; }
        if (it->br && !(it->mask & 2)) return IT_REJ;   /* n=m-1 with m-1 powerful: counted from m'=m-1 */
        return IT_ACC;
    }
}
/* rho delivered a nontrivial divisor d of it->t */
static int item_divisor(item_t *it, u64 d) {
    u64 t = it->t, e = t / d;
    if (d * e != t || d <= 1 || e <= 1) { fprintf(stderr, "internal error: bad divisor\n"); exit(3); }
    if (e < d) d = e;
    u64 p;
    if (d < BB || is_prime_big(d)) p = d;
    else { p = pp_comp(d, it); if (!p) return IT_RHO; }
    if (strip_prime(it, p) == IT_REJ) return IT_REJ;
    return item_advance(it);
}

#define QCAP 8192
typedef struct {
    ctx_t c;
    item_t Q[QCAP]; int nq;
} bctx_t;

static void drain(bctx_t *B);
static inline void submit(bctx_t *B, item_t *it) {
    int s = item_advance(it);
    if (s == IT_ACC) rec(&B->c, it->nsol, it->om);
    else if (s == IT_RHO) { B->Q[B->nq++] = *it; if (B->nq == QCAP) drain(B); }
}
static int COUNTONLY = 0;
static u64 SAMPLE = 1;     /* -sample k: timing estimate, process only every k-th candidate (results meaningless) */
static inline void do_cand_b(u64 m, u64 mm, int om_m, int sq, u64 u, bctx_t *B) {
    ctx_t *T = &B->c;
    T->ncand++;
    if (COUNTONLY) return;
    if (SAMPLE > 1 && (T->ncand % SAMPLE) != 0) return;
    if (m >= 2) {
        item_t I, *it = &I; T->nchk++;
        it->nsol = m - 1; it->mask = mm; it->om = om_m; it->br = 1; it->nxt = 1; it->r = 1;
        if (sq && USE_SQ) {
            u64 a = u - 1, b = u + 1, ra, rb;
            int ka = __builtin_ctzll(a), kb = __builtin_ctzll(b);
            int k = ka + kb, ok = 1;
            if (k) { u64 bt = 1ULL << k; if (it->mask & bt) ok = 0; else { it->mask |= bt; it->om++; } }
            if (ok && td_part(a >> ka, it, &ra) && td_part(b >> kb, it, &rb)) { it->r = ra; it->nxt = rb; submit(B, it); }
        } else {
            u64 N = m - 1, r; int k = __builtin_ctzll(N), ok = 1;
            if (k) { u64 bt = 1ULL << k; if (it->mask & bt) ok = 0; else { it->mask |= bt; it->om++; } }
            if (ok && td_part(N >> k, it, &r)) { it->r = r; submit(B, it); }
        }
    }
    if (m <= X) {
        item_t I, *it = &I; T->nchk++;
        it->nsol = m; it->mask = mm; it->om = om_m; it->br = 0; it->nxt = 1; it->r = 1;
        u64 N = m + 1, r; int k = __builtin_ctzll(N), ok = 1;
        if (k) { u64 bt = 1ULL << k; if (it->mask & bt) ok = 0; else { it->mask |= bt; it->om++; } }
        if (ok && td_part(N >> k, it, &r)) { it->r = r; submit(B, it); }
    }
}

/* ---- KL-lane Pollard rho (Brent-style: x fixed during a round of doubling length,
 *      product of |x-y| accumulated, gcd every max(256, min(1024, round/4)) steps and at every round end;
 *      backtracking from the last checkpoint when the gcd is n) ---- */
#define KL 4
#define BS 16
#define GSTEP 256
static void drain(bctx_t *B) {
    ctx_t *T = &B->c;
    item_t *Q = B->Q; int nq = B->nq, head = 0, nact = 0;
    u64 n[KL], ni[KL], c[KL], x[KL], y[KL], q[KL], bx[KL], by[KL];
    u32 pos[KL], rl[KL], sg[KL]; int itm[KL], act[KL];
#define LSTART(l, tt, cc) do { n[l] = (tt); ni[l] = inv64(n[l]); c[l] = (cc) % n[l]; y[l] = ((cc) * 7 + 3) % n[l]; \
        x[l] = y[l]; q[l] = 1; bx[l] = x[l]; by[l] = y[l]; pos[l] = 0; rl[l] = 32; sg[l] = 0; T->nrho++; } while (0)
#define LIDLE(l) do { act[l] = 0; n[l] = 1; ni[l] = 1; c[l] = 0; x[l] = y[l] = q[l] = 0; } while (0)
    for (int l = 0; l < KL; l++) {
        if (head < nq) { itm[l] = head++; act[l] = 1; nact++; LSTART(l, Q[itm[l]].t, 1); }
        else LIDLE(l);
    }
    while (nact > 0) {
        for (int s = 0; s < BS; s++) {
            for (int l = 0; l < KL; l++) {
                u64 yy = mmul(y[l], y[l], n[l], ni[l]) + c[l];
                if (yy >= n[l]) yy -= n[l];
                y[l] = yy;
                u64 d = x[l] > yy ? x[l] - yy : yy - x[l];
                q[l] = mmul(q[l], d, n[l], ni[l]);
            }
        }
        for (int l = 0; l < KL; l++) {
            if (!act[l]) continue;
            T->rhoit += BS;
            pos[l] += BS; sg[l] += BS;
            { u32 gi = rl[l] >> 2; if (gi < GSTEP) gi = GSTEP; if (gi > 1024) gi = 1024; if (sg[l] < gi && pos[l] < rl[l]) continue; }
            u64 g = gcd64(q[l], n[l]);
            if (g == 1) {
                sg[l] = 0;
                if (pos[l] >= rl[l]) { x[l] = y[l]; pos[l] = 0; rl[l] <<= 1; }
                bx[l] = x[l]; by[l] = y[l];
                continue;
            }
            if (g == n[l]) {                       /* replay the last segment step by step */
                u64 yy = by[l], xx = bx[l]; g = 1;
                for (u32 i = 0; i < sg[l] && g == 1; i++) {
                    yy = mmul(yy, yy, n[l], ni[l]) + c[l]; if (yy >= n[l]) yy -= n[l];
                    g = gcd64(xx > yy ? xx - yy : yy - xx, n[l]);
                }
                if (g == 1 || g == n[l]) {         /* walk failed: new constant */
                    u64 cc = c[l] + 1, tt = n[l];
                    if (cc > 200) { g = rho_brent(tt, &T->rhoit); }   /* robust scalar fallback */
                    else { LSTART(l, tt, cc); continue; }
                }
            }
            item_t *it = &Q[itm[l]];
            int st = item_divisor(it, g);
            if (st == IT_RHO) { LSTART(l, it->t, 1); continue; }
            if (st == IT_ACC) rec(T, it->nsol, it->om);
            if (head < nq) { itm[l] = head++; LSTART(l, Q[itm[l]].t, 1); }
            else { LIDLE(l); nact--; }
        }
    }
    B->nq = 0;
#undef LSTART
#undef LIDLE
}

/* ---------- work distribution over segments of A ---------- */
static int USE_BATCH = 1;
static int ALLPOW = 0;
static u32 *bp; static int nbp;     /* base primes up to sqrt(amax) */
static u64 AMAX;                    /* isqrt(Y) (A=prime with A^2 <= Y) */
static atomic_long next_unit;
static long NUNITS;
static long UNIT_LO = 0, UNIT_HI = -1;   /* -units lo hi : process only work units lo <= j < hi */

static void do_unit(long j, bctx_t *B, unsigned char *sv) {
    ctx_t *T = &B->c;
    if (j == 0) {  /* A = 1 : m = s */
        for (size_t i = 0; i < NS; i++) {
            if (USE_BATCH) do_cand_b(S[i].s, S[i].mask, S[i].om, S[i].sq, S[i].t, B);
            else do_cand(S[i].s, S[i].mask, S[i].om, S[i].sq, S[i].t, T);
        }
        return;
    }
    u64 SEG = 1ULL << SEGLOG;
    u64 lo = (u64)(j - 1) * SEG, hi = lo + SEG;     /* A in [lo, hi) */
    if (lo < 2) lo = 2;
    if (hi > AMAX + 1) hi = AMAX + 1;
    if (lo >= hi) return;
    u64 len = hi - lo;
    memset(sv, 1, len);
    for (int i = 0; i < nbp; i++) {
        u64 p = bp[i];
        if (p * p >= hi) break;
        u64 st = (lo + p - 1) / p * p; if (st < p * p) st = p * p;
        for (u64 x = st; x < hi; x += p) sv[x - lo] = 0;
    }
    for (size_t i = 0; i < NS; i++) {
        const sent_t *e = &S[i];
        if (e->amax < lo) break;           /* S sorted by s => amax non-increasing */
        u64 top = e->amax < hi - 1 ? e->amax : hi - 1;
        u64 sm = e->s, mm = e->mask | 4ULL;  /* add exponent 2 */
        int om = e->om + 1;
        for (u64 A = lo; A <= top; A++) {
            if (!sv[A - lo]) continue;
            if (A <= e->maxp && sm % A == 0) continue;   /* A must not divide s */
            if (USE_BATCH) do_cand_b(A * A * sm, mm, om, e->sq, A * e->t, B);
            else do_cand(A * A * sm, mm, om, e->sq, A * e->t, T);
        }
    }
}
static void *worker(void *arg) {
    bctx_t *B = (bctx_t *)arg;
    unsigned char *sv = malloc((size_t)1 << SEGLOG);
    for (;;) {
        long j = atomic_fetch_add(&next_unit, 1);
        if (j >= NUNITS || (UNIT_HI >= 0 && j >= UNIT_HI)) break;
        u64 c0 = B->c.ncand;
        do_unit(j, B, sv);
        if (!QUIET && !COUNTONLY && j > 0 && (j % 256) == 0)
            fprintf(stderr, "  progress: unit %ld / %ld done (thread-local: %llu candidates, %zu solutions)\n",
                    j, NUNITS, (unsigned long long)B->c.ncand, B->c.ns);
        if (COUNTONLY && B->c.ncand - c0 > 0 && (j < 8 || (j & (j - 1)) == 0))
            fprintf(stderr, "unit %ld: %llu candidates\n", j, (unsigned long long)(B->c.ncand - c0));
    }
    if (B->nq) drain(B);
    free(sv);
    return NULL;
}

/* ---------- -allpow test mode: independent enumeration of ALL powerful m = a^2 b^3
 * (b squarefree), exponents computed from a smallest-prime-factor table, filtered for
 * pairwise distinct exponents; then the same neighbour test.  Single-threaded. ---------- */
static void run_allpow(bctx_t *B) {
    u32 *spf = calloc(AMAX + 2, sizeof(u32));
    if (!spf) { fprintf(stderr, "allpow: no memory\n"); exit(1); }
    for (u64 i = 2; i <= AMAX; i++) if (!spf[i]) for (u64 j = i; j <= AMAX; j += i) if (!spf[j]) spf[j] = (u32)i;
    u64 bmax = icbrt64(Y);
    for (u64 b = 1; b <= bmax; b++) {
        u64 pb[16]; int nb = 0, sqf = 1; u64 t = b;
        while (t > 1) { u64 p = spf[t]; int e = 0; while (t % p == 0) { t /= p; e++; } if (e > 1) { sqf = 0; break; } pb[nb++] = p; }
        if (!sqf) continue;
        u64 b3 = b * b * b, amax = isqrt64(Y / b3);
        for (u64 a = 1; a <= amax; a++) {
            u64 mask = 0; int om = 0, ok = 1, vb[16] = {0};
            t = a;
            while (t > 1 && ok) {
                u64 p = spf[t]; int e = 0; while (t % p == 0) { t /= p; e++; }
                int j; for (j = 0; j < nb; j++) if (pb[j] == p) break;
                if (j < nb) vb[j] = e;
                else { int ex = 2 * e; if ((mask >> ex) & 1) ok = 0; else { mask |= 1ULL << ex; om++; } }
            }
            for (int j = 0; j < nb && ok; j++) { int ex = 3 + 2 * vb[j]; if ((mask >> ex) & 1) ok = 0; else { mask |= 1ULL << ex; om++; } }
            if (!ok) continue;
            do_cand_b(a * a * b3, mask, om, b == 1, a, B);
        }
    }
    if (B->nq) drain(B);
    free(spf);
}

static double now(void) { struct timeval tv; gettimeofday(&tv, NULL); return tv.tv_sec + 1e-6 * tv.tv_usec; }
static int cmp_u64(const void *a, const void *b) { u64 x = *(const u64 *)a, y = *(const u64 *)b; return x < y ? -1 : x > y; }
static u64 parse_u64(const char *s) {
    const char *e = strchr(s, 'e');
    if (e) { u64 v = strtoull(s, NULL, 10); int k = atoi(e + 1); while (k--) v *= 10; return v; }
    return strtoull(s, NULL, 10);
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s X [threads] [listfile] [-omegafile f] [-B b] [-nosq] [-scalar] [-allpow] [-countonly] [-sample k] [-units lo hi] [-seg k] [-q]\n", argv[0]); return 1; }
    X = parse_u64(argv[1]);
    const char *listfile = NULL, *omegafile = NULL;
    int pos = 0;
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "-B")) TDB = strtoull(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "-nosq")) USE_SQ = 0;
        else if (!strcmp(argv[i], "-seg")) SEGLOG = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-q")) QUIET = 1;
        else if (!strcmp(argv[i], "-scalar")) USE_BATCH = 0;
        else if (!strcmp(argv[i], "-allpow")) ALLPOW = 1;
        else if (!strcmp(argv[i], "-countonly")) COUNTONLY = 1;
        else if (!strcmp(argv[i], "-sample")) SAMPLE = strtoull(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "-units")) { UNIT_LO = atol(argv[++i]); UNIT_HI = atol(argv[++i]); }
        else if (!strcmp(argv[i], "-omegafile")) omegafile = argv[++i];
        else if (pos == 0) { NTHR = atoi(argv[i]); pos++; }
        else if (pos == 1) { listfile = argv[i]; pos++; }
    }
    if (X < 1 || X >= (1ULL << 60) - 2) { fprintf(stderr, "X out of range (need 1 <= X < 2^60-2)\n"); return 1; }
    if (TDB < 37) { fprintf(stderr, "-B must be >= 37 (is_prime_big precondition)\n"); return 1; }
    Y = X + 1;
    double t0 = now();

    /* primes up to max(cbrt(Y), sqrt(sqrt(Y)), TDB) + margin */
    u64 PL = icbrt64(Y) + 10; { u64 q = isqrt64(isqrt64(Y)) + 10; if (q > PL) PL = q; } if (TDB + 10 > PL) PL = TDB + 10;
    if (PL < 100) PL = 100;
    unsigned char *cs = calloc(PL + 1, 1);
    pr = malloc(sizeof(u32) * (PL / 2 + 10)); npr = 0;
    for (u64 i = 2; i <= PL; i++) if (!cs[i]) { pr[npr++] = (u32)i; for (u64 j = i * i; j <= PL; j += i) cs[j] = 1; }
    free(cs);
    /* trial-division table */
    NTD = 0;
    for (int i = 1; i < npr && pr[i] <= TDB && NTD < MAXTD; i++) {
        u64 p = pr[i]; tdp[NTD] = p; tdinv[NTD] = inv64(p); tdlim[NTD] = UINT64_MAX / p; NTD++;
    }
    { u64 b = tdp[NTD - 1] + 1; BB = b * b; }
    /* base primes for segment sieve of A <= AMAX */
    AMAX = isqrt64(Y);
    u64 sq = isqrt64(AMAX) + 2;
    bp = malloc(sizeof(u32) * (sq + 10)); nbp = 0;
    for (int i = 0; i < npr && pr[i] <= sq; i++) bp[nbp++] = pr[i];
    if (PL < sq) { fprintf(stderr, "internal error: base primes\n"); return 1; }

    /* enumerate S */
    dfs(0, 1, 0, 0, 1);
    qsort(S, NS, sizeof(sent_t), cmp_s);
    double t1 = now();
    if (!QUIET) fprintf(stderr, "X=%llu  |S|=%zu  td primes=%d (<= %llu)  AMAX=%llu  setup %.2fs\n",
                        (unsigned long long)X, NS, NTD, (unsigned long long)tdp[NTD - 1], (unsigned long long)AMAX, t1 - t0);

    NUNITS = 1 + (long)((AMAX >> SEGLOG) + 1);
    atomic_store(&next_unit, UNIT_LO);
    bctx_t *BC = calloc(NTHR, sizeof(bctx_t));
    pthread_t *th = malloc(sizeof(pthread_t) * NTHR);
    if (ALLPOW) { NTHR = 1; USE_BATCH = 1; run_allpow(&BC[0]); }
    else {
        for (int i = 0; i < NTHR; i++) pthread_create(&th[i], NULL, worker, &BC[i]);
        for (int i = 0; i < NTHR; i++) pthread_join(th[i], NULL);
    }
    double t2 = now();

    /* merge */
    size_t tot = 0; u64 ncand = 0, nchk = 0, nrho = 0, rhoit = 0;
    ctx_t *T = malloc(NTHR * sizeof(ctx_t)); for (int i = 0; i < NTHR; i++) T[i] = BC[i].c;
    for (int i = 0; i < NTHR; i++) { tot += T[i].ns; ncand += T[i].ncand; nchk += T[i].nchk; nrho += T[i].nrho; rhoit += T[i].rhoit; }
    u64 *all = malloc(sizeof(u64) * (tot + 1)); size_t k = 0;
    for (int i = 0; i < NTHR; i++) { memcpy(all + k, T[i].sol, T[i].ns * sizeof(u64)); k += T[i].ns; free(T[i].sol); }
    qsort(all, tot, sizeof(u64), cmp_u64);
    size_t dups = 0;
    for (size_t i = 1; i < tot; i++) if ((all[i] >> 4) == (all[i - 1] >> 4)) dups++;

    printf("# b913: X=%llu threads=%d B=%llu sqsplit=%d batch=%d allpow=%d\n", (unsigned long long)X, NTHR, (unsigned long long)tdp[NTD - 1], USE_SQ, USE_BATCH, ALLPOW);
    if (UNIT_LO != 0 || UNIT_HI >= 0)
        printf("# PARTIAL RUN: only work units %ld <= j < %ld of %ld (unit 0: A=1; unit j>=1: A in [(j-1)*2^%d, j*2^%d))\n",
               UNIT_LO, UNIT_HI < 0 ? NUNITS : UNIT_HI, NUNITS, SEGLOG, SEGLOG);
    if (SAMPLE > 1) printf("# SAMPLE MODE 1/%llu: counts below are NOT valid; estimated full search time = %.0f s wall with %d thread(s)\n",
                           (unsigned long long)SAMPLE, (t2 - t1) * SAMPLE, NTHR);
    printf("# candidates m=%llu  neighbour checks=%llu  rho calls=%llu  rho iters=%llu  duplicates=%zu\n",
           (unsigned long long)ncand, (unsigned long long)nchk, (unsigned long long)nrho, (unsigned long long)rhoit, dups);
    struct rusage ru; getrusage(RUSAGE_SELF, &ru);
    double cpu = ru.ru_utime.tv_sec + 1e-6 * ru.ru_utime.tv_usec + ru.ru_stime.tv_sec + 1e-6 * ru.ru_stime.tv_usec;
    printf("# time: setup %.2fs  search %.2fs wall  (%.3f us per candidate per thread)  total cpu %.2fs  maxrss %.1f MB\n",
           t1 - t0, t2 - t1, ncand ? (t2 - t1) * NTHR * 1e6 / ncand : 0.0, cpu, ru.ru_maxrss / 1048576.0);
    /* per decade */
    printf("# C(10^k) = #solutions n <= 10^k; last = largest solution <= 10^k (10^k itself is never a solution);\n");
    printf("# omega: counts of solutions <= 10^k with omega(n(n+1)) = 1,2,...,10 distinct primes\n");
    for (size_t i = 0; i < tot; i++) if ((all[i] & 15) == 0 || (all[i] & 15) > 10) { printf("# WARNING: omega out of range\n"); break; }
    u64 P = 1; int kk = 0;
    size_t idx = 0; u64 byom[16] = {0}; u64 last = 0;
    while (1) {
        while (idx < tot && (all[idx] >> 4) <= P) { byom[all[idx] & 15]++; last = all[idx] >> 4; idx++; }
        printf("C(10^%d) = %zu  last=%llu  omega:", kk, idx, (unsigned long long)last);
        for (int o = 1; o <= 10; o++) printf(" %llu", (unsigned long long)byom[o]);
        printf("\n");
        if (P > X / 10) break;
        P *= 10; kk++;
    }
    if (P != X) {
        while (idx < tot) { byom[all[idx] & 15]++; last = all[idx] >> 4; idx++; }
        printf("C(%llu) = %zu  last=%llu  omega:", (unsigned long long)X, tot, (unsigned long long)last);
        for (int o = 1; o <= 10; o++) printf(" %llu", (unsigned long long)byom[o]);
        printf("\n");
    }
    if (listfile) {
        FILE *f = fopen(listfile, "w");
        if (!f) { perror("listfile"); return 1; }
        for (size_t i = 0; i < tot; i++) fprintf(f, "%llu\n", (unsigned long long)(all[i] >> 4));
        fclose(f);
    }
    if (omegafile) {
        FILE *f = fopen(omegafile, "w");
        if (!f) { perror("omegafile"); return 1; }
        for (size_t i = 0; i < tot; i++) fprintf(f, "%llu %llu\n", (unsigned long long)(all[i] >> 4), (unsigned long long)(all[i] & 15));
        fclose(f);
    }
    fflush(stdout);
    return dups ? 2 : 0;
}
