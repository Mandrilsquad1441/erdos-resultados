/*
 * verifyB.c -- independent exact verifier for the finite computation on
 * Erdos problem #1107 (Erdos-Ivic): is every large n a sum of at most r+1
 * r-full numbers?
 *
 * Supported: r = 3 and r = 4.  See README.txt for the full description.
 *
 * Outline
 *   1. F = all r-full numbers <= X, generated from the unique canonical form
 *        m = a^r * b_1^(r+1) * ... * b_{r-1}^(2r-1),
 *      b_j squarefree and pairwise coprime.  Every element is re-verified to be
 *      r-full by trial division, the list is cross-checked against an
 *      independent DFS over prime powers, and against a smallest-prime-factor
 *      sieve on [1, Y].
 *   2. S2 = sorted list of all sums of at most 2 elements of F that are < M.
 *   3. T = bitset over [0, M) of the sums of at most r r-full numbers, built as
 *      an exact sparse sumset A (+) B, A = S2, B = {0} u F (r = 3) or B = S2
 *      (r = 4), processed in L2-resident byte segments (each pair a+b in the
 *      segment writes one byte), then packed into bits.
 *   4. Exact list of n in [1, M) that are NOT sums of at most r+1 r-full
 *      numbers: n is covered iff T[n - c] = 1 for some c in {0} u F, c <= n.
 *   5. Main check of every n in [LO, HI] (LO >= M): n = c + s with c in F,
 *      n - M < c <= n, s = n - c in T.  Blocks of BLK consecutive n; the
 *      admissible c are tried smallest first, 64 n at a time with bit masks;
 *      a block is finished when every n in it has a witness.
 *   6. Any n left over gets an exhaustive two-stage search (all admissible single
 *      c, then all pairs c1 >= c2 in F with n - c1 - c2 in [0, M) and
 *      n - c1 - c2 a sum of at most r-1).  Anything still open is REPORTED.
 *   7. Self tests: random T entries vs. exhaustive list search, random explicit
 *      representations (written to a file for an independent checker), dump of
 *      the minimal number of summands for n < N for comparison with a brute force.
 *
 * Build:  cc -O3 -march=native -o verifyB verifyB.c -lpthread -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <sys/time.h>
#include <sys/resource.h>

typedef uint64_t u64;
typedef int64_t i64;
typedef uint32_t u32;
typedef uint8_t u8;

/* ------------------------------------------------------------------ util */
static double T0;
static double now(void) { struct timeval tv; gettimeofday(&tv, 0); return tv.tv_sec + tv.tv_usec * 1e-6; }
#define LOG(...) do { printf("[%9.1fs] ", now() - T0); printf(__VA_ARGS__); fflush(stdout); } while (0)
static void die(const char *m) { printf("FATAL: %s\n", m); fflush(stdout); fprintf(stderr, "FATAL: %s\n", m); exit(2); }
static void *xmalloc(size_t n) { void *p = malloc(n ? n : 1); if (!p) die("out of memory"); return p; }
static void *xcalloc(size_t n, size_t s) { void *p = calloc(n ? n : 1, s ? s : 1); if (!p) die("out of memory"); return p; }
static void *xrealloc(void *q, size_t n) { void *p = realloc(q, n ? n : 1); if (!p) die("out of memory"); return p; }
static double maxrss_mb(void) { struct rusage ru; getrusage(RUSAGE_SELF, &ru); return ru.ru_maxrss / (1024.0 * 1024.0); /* macOS: bytes */ }

/* ------------------------------------------------------------ parameters */
static int SERIAL = 0;              /* debug: run the per-thread work units one after another */
static double TOPFRAC = 0;          /* timing only: build just the top fraction of T's segments, then exit */
static int R = 3;
static u64 X = 1000000000ULL;
static u64 M = 1ULL << 28;          /* T covers [0, M) */
static int NT = 1;
static u64 LO = 0, HI = 0;          /* main-check range (default [M, X]) */
static int LO_SET = 0, HI_SET = 0;
static u64 SEGW = 1ULL << 16;       /* bytes per segment in the table build (L1-resident) */
static u64 BLK = 1ULL << 18;        /* n per block in the main check */
static u64 SIEVE_Y = 10000000ULL;   /* SPF-sieve cross-check bound */
static long SPOT = 0;               /* random explicit representations */
static long TCHECK = 0;             /* random T entries checked exhaustively */
static u64 SEED = 20261224ULL;
static const char *DUMPFILE = NULL; static u64 DUMPN = 0;
static const char *EXCFILE = NULL, *REPFILE = NULL, *FAILFILE = NULL;
static int NOMAIN = 0, NODFS = 0;

static void spawn(pthread_t *th, void *(*fn)(void *), void *arg) {
    if (SERIAL) { fn(arg); return; }
    if (pthread_create(th, 0, fn, arg)) die("pthread_create failed");
}
static void join(pthread_t th) { if (!SERIAL) pthread_join(th, 0); }

static u64 parse_num(const char *s) {
    const char *p;
    if ((p = strchr(s, '^'))) { u64 b = strtoull(s, 0, 10), e = strtoull(p + 1, 0, 10), v = 1; while (e--) v *= b; return v; }
    if ((p = strpbrk(s, "eE"))) { u64 a = strtoull(s, 0, 10), e = strtoull(p + 1, 0, 10); while (e--) a *= 10; return a; }
    return strtoull(s, 0, 10);
}

/* --------------------------------------------------------- integer math */
/* b^e if <= lim, else lim+1 (lim < 2^64 - 1) */
static u64 pow_sat(u64 b, int e, u64 lim) {
    unsigned __int128 v = 1;
    for (int i = 0; i < e; i++) { v *= b; if (v > lim) return lim + 1; }
    return (u64)v;
}
/* floor(x^(1/k)), exact */
static u64 iroot(u64 x, int k) {
    if (x < 2) return x;
    u64 y = (u64)floorl(powl((long double)x, 1.0L / (long double)k));
    if (y < 1) y = 1;
    while (y > 1 && pow_sat(y, k, x) > x) y--;
    while (pow_sat(y + 1, k, x) <= x) y++;
    return y;
}
static u64 gcdu(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }
static int cmp_u64(const void *a, const void *b) { u64 x = *(const u64 *)a, y = *(const u64 *)b; return x < y ? -1 : x > y; }

static size_t lb_u64(const u64 *a, size_t n, u64 v) { size_t lo = 0, hi = n; while (lo < hi) { size_t m = lo + (hi - lo) / 2; if (a[m] < v) lo = m + 1; else hi = m; } return lo; }
static size_t ub_u64(const u64 *a, size_t n, u64 v) { size_t lo = 0, hi = n; while (lo < hi) { size_t m = lo + (hi - lo) / 2; if (a[m] <= v) lo = m + 1; else hi = m; } return lo; }
static size_t lb_u32(const u32 *a, size_t n, u64 v) { size_t lo = 0, hi = n; while (lo < hi) { size_t m = lo + (hi - lo) / 2; if ((u64)a[m] < v) lo = m + 1; else hi = m; } return lo; }
static size_t ub_u32(const u32 *a, size_t n, u64 v) { size_t lo = 0, hi = n; while (lo < hi) { size_t m = lo + (hi - lo) / 2; if ((u64)a[m] <= v) lo = m + 1; else hi = m; } return lo; }
static int has_u64(const u64 *a, size_t n, u64 v) { size_t i = lb_u64(a, n, v); return i < n && a[i] == v; }
static int has_u32(const u32 *a, size_t n, u64 v) { if (v > 0xFFFFFFFFULL) return 0; size_t i = lb_u32(a, n, v); return i < n && (u64)a[i] == v; }

/* splitmix64 PRNG */
static u64 rng_state;
static u64 rnd(void) { u64 z = (rng_state += 0x9E3779B97F4A7C15ULL); z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL; z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL; return z ^ (z >> 31); }
static u64 rnd_range(u64 lo, u64 hi) { /* uniform-ish in [lo, hi] */ return lo + (hi - lo == ~0ULL ? rnd() : rnd() % (hi - lo + 1)); }

/* ----------------------------------------------------- primes (simple) */
static u32 *PR; static u64 *PRR; static size_t nPR;   /* primes <= PMAX and p^R */
static void make_primes(u64 pmax) {
    u8 *c = xcalloc(pmax + 1, 1);
    size_t n = 0;
    for (u64 i = 2; i <= pmax; i++) if (!c[i]) { n++; for (u64 j = i * i; j <= pmax; j += i) c[j] = 1; }
    PR = xmalloc(n * sizeof(u32)); PRR = xmalloc(n * sizeof(u64)); nPR = 0;
    for (u64 i = 2; i <= pmax; i++) if (!c[i]) { PR[nPR] = (u32)i; PRR[nPR] = pow_sat(i, R, ~0ULL - 1); nPR++; }
    free(c);
}
/* exact r-full test by trial division: every prime p with p^R <= rem is tried;
   when p^R > rem the remaining cofactor must be 1 (a prime q of the cofactor has
   q >= p, hence q^R > rem, hence q^R does not divide m). Needs PR to cover
   all primes <= m^(1/R). */
static int rfull_td(u64 m) {
    u64 rem = m;
    for (size_t i = 0; i < nPR; i++) {
        if (PRR[i] > rem) break;
        u64 p = PR[i];
        if (rem % p == 0) { int e = 0; while (rem % p == 0) { rem /= p; e++; } if (e < R) return 0; }
    }
    return rem == 1;
}

/* ---------------------------------------------- r-full numbers up to X */
static u64 *F = NULL; static size_t nF = 0, capF = 0;
static void pushF(u64 v) { if (nF == capF) { capF = capF ? 2 * capF : 1 << 16; F = xrealloc(F, capF * sizeof(u64)); } F[nF++] = v; }
static u8 *SQF; static u64 SQFMAX;
static u64 canon_tuples = 0;

/* level j chooses b_j (exponent R+j), coprime to the product of the b's chosen
   at higher levels; level 0 enumerates a (exponent R). */
static void canon(int j, u64 prod, u64 bprod) {
    u64 q = X / prod;
    if (j == 0) {
        canon_tuples++;
        u64 amax = iroot(q, R);
        for (u64 a = 1; a <= amax; a++) pushF(prod * pow_sat(a, R, q));
        return;
    }
    int e = R + j;
    u64 bmax = iroot(q, e);
    if (bmax > SQFMAX) die("SQF table too small");
    for (u64 b = 1; b <= bmax; b++) {
        if (!SQF[b]) continue;
        if (b > 1 && gcdu(b, bprod) != 1) continue;
        canon(j - 1, prod * pow_sat(b, e, q), bprod * b);
    }
}

static u64 *G = NULL; static size_t nG = 0, capG = 0;
static void pushG(u64 v) { if (nG == capG) { capG = capG ? 2 * capG : 1 << 16; G = xrealloc(G, capG * sizeof(u64)); } G[nG++] = v; }
static void dfs(size_t i0, u64 v) {
    for (size_t i = i0; i < nPR; i++) {
        if (PRR[i] > X / v) break;
        u64 p = PR[i], w = v * PRR[i];
        for (;;) { pushG(w); dfs(i + 1, w); if (w > X / p) break; w *= p; }
    }
}

static void generate_F(void) {
    double t = now();
    SQFMAX = iroot(X, R + 1) + 2;
    SQF = xmalloc(SQFMAX + 1);
    memset(SQF, 1, SQFMAX + 1);
    SQF[0] = 0;
    for (u64 d = 2; d * d <= SQFMAX; d++) for (u64 k = d * d; k <= SQFMAX; k += d * d) SQF[k] = 0;
    nF = 0;
    canon(R - 1, 1, 1);
    qsort(F, nF, sizeof(u64), cmp_u64);
    for (size_t i = 1; i < nF; i++) if (F[i] == F[i - 1]) die("duplicate in canonical enumeration (canonical form not unique?)");
    if (nF == 0 || F[0] != 1) die("1 missing from F");
    LOG("F: %zu r-full numbers <= %llu from %llu canonical (b_1..b_%d) tuples (%.2fs); largest %llu\n",
        nF, (unsigned long long)X, (unsigned long long)canon_tuples, R - 1, now() - t, (unsigned long long)F[nF - 1]);

    /* trial-division verification of every element */
    t = now();
    u64 pm = iroot(X, R) + 2;
    make_primes(pm);
    size_t bad = 0;
    for (size_t i = 0; i < nF; i++) if (!rfull_td(F[i])) { if (bad < 10) printf("  NOT r-full: %llu\n", (unsigned long long)F[i]); bad++; }
    if (bad) die("canonical enumeration produced non-r-full numbers");
    LOG("F: all %zu elements verified r-full by trial division with the %zu primes <= %llu (%.2fs)\n", nF, nPR, (unsigned long long)pm, now() - t);

    /* independent DFS over prime powers */
    if (!NODFS) {
        t = now();
        nG = 0; pushG(1); dfs(0, 1);
        qsort(G, nG, sizeof(u64), cmp_u64);
        int ok = (nG == nF);
        for (size_t i = 0; ok && i < nF; i++) if (G[i] != F[i]) ok = 0;
        LOG("F: DFS over prime powers gives %zu numbers: %s (%.2fs)\n", nG, ok ? "IDENTICAL list" : "MISMATCH", now() - t);
        if (!ok) die("canonical enumeration and DFS disagree");
        free(G); G = NULL;
    }

    /* smallest-prime-factor sieve on [1, Y] */
    u64 Y = SIEVE_Y < X ? SIEVE_Y : X;
    if (Y >= 2) {
        t = now();
        u32 *spf = xcalloc(Y + 1, sizeof(u32));
        for (u64 i = 2; i <= Y; i++) if (!spf[i]) { spf[i] = (u32)i; if (i <= Y / i) for (u64 j = i * i; j <= Y; j += i) if (!spf[j]) spf[j] = (u32)i; }
        size_t cnt = 0, mism = 0, fi = 0;
        for (u64 n = 1; n <= Y; n++) {
            u64 m = n; int ok = 1;
            while (m > 1) { u64 p = spf[m]; int e = 0; while (m % p == 0) { m /= p; e++; } if (e < R) { ok = 0; break; } }
            int inF = (fi < nF && F[fi] == n);
            if (inF) fi++;
            if (ok) cnt++;
            if (ok != inF) { if (mism < 10) printf("  sieve mismatch at %llu (sieve %d, F %d)\n", (unsigned long long)n, ok, inF); mism++; }
        }
        free(spf);
        LOG("F: SPF sieve on [1, %llu]: %zu r-full numbers, %zu mismatches with F (%.2fs)\n", (unsigned long long)Y, cnt, mism, now() - t);
        if (mism) die("sieve disagrees with F");
    }
}

/* -------------------------------------------- S2 = sums of <= 2, below M */
static u32 *S2; static size_t nS2;
static size_t nFM;                      /* number of F elements < M */

static void radix_u32(u32 *a, size_t n) {
    u32 *tmp = xmalloc(n * sizeof(u32));
    size_t *cnt = xmalloc(65536 * sizeof(size_t));
    for (int pass = 0; pass < 2; pass++) {
        int sh = 16 * pass;
        memset(cnt, 0, 65536 * sizeof(size_t));
        for (size_t i = 0; i < n; i++) cnt[(a[i] >> sh) & 0xFFFF]++;
        size_t s = 0;
        for (size_t k = 0; k < 65536; k++) { size_t c = cnt[k]; cnt[k] = s; s += c; }
        for (size_t i = 0; i < n; i++) tmp[cnt[(a[i] >> sh) & 0xFFFF]++] = a[i];
        memcpy(a, tmp, n * sizeof(u32));
    }
    free(tmp); free(cnt);
}

static void build_S2(void) {
    double t = now();
    nFM = lb_u64(F, nF, M);
    size_t np = 1 + nFM;  /* 0 and each c */
    size_t j = nFM;
    for (size_t i = 0; i < nFM; i++) {           /* pairs i <= jj with F[i]+F[jj] < M */
        while (j > i && F[i] + F[j - 1] >= M) j--;
        if (j <= i) break;
        np += j - i;
    }
    u32 *raw = xmalloc(np * sizeof(u32));
    size_t k = 0;
    raw[k++] = 0;
    for (size_t i = 0; i < nFM; i++) raw[k++] = (u32)F[i];
    for (size_t i = 0; i < nFM; i++)
        for (size_t jj = i; jj < nFM && F[i] + F[jj] < M; jj++) raw[k++] = (u32)(F[i] + F[jj]);
    if (k != np) die("pair count mismatch");
    radix_u32(raw, np);
    size_t m = 0;
    for (size_t i = 0; i < np; i++) if (m == 0 || raw[i] != raw[m - 1]) raw[m++] = raw[i];
    S2 = xrealloc(raw, m * sizeof(u32)); nS2 = m;
    LOG("S2: %zu r-full numbers < M; %zu raw sums -> %zu distinct sums of <= 2 below M (%.2fs, %.1f MB)\n",
        nFM, np, nS2, now() - t, nS2 * 4.0 / 1048576);
}

/* ------------------------------------------------- the table T on [0,M) */
static u64 *T; static size_t TWORDS;
static const u32 *A; static size_t nA;  /* A (+) B */
static const u32 *Bl; static size_t nB;
static int SYM = 0;
static u32 *B0F = NULL;                  /* {0} u F_{<M}, as u32 */
static inline int Tbit(u64 s) { return (int)((T[s >> 6] >> (s & 63)) & 1); }
static inline u64 get64(i64 p) {         /* bits p..p+63 of T, bits at negative positions = 0 */
    if (p >= 0) { u64 q = (u64)p >> 6; unsigned s = (unsigned)(p & 63); return s ? (T[q] >> s) | (T[q + 1] << (64 - s)) : T[q]; }
    if (p <= -64) return 0;
    return T[0] << (unsigned)(-p);
}

typedef struct { u64 s0, s1; u64 pairs; } tb_arg;
static void *tb_thread(void *vp) {
    tb_arg *ta = vp;
    u8 *buf = xmalloc(SEGW);
    size_t *ptr = xmalloc((nB ? nB : 1) * sizeof(size_t));
    u64 L0 = ta->s0 * SEGW;
    for (size_t jb = 0; jb < nB; jb++) {
        u64 b = Bl[jb], need = L0 > b ? L0 - b : 0;
        if (SYM && need < b) need = b;
        ptr[jb] = lb_u32(A, nA, need);
    }
    u64 pairs = 0;
    const u64 MAGIC = 0x0102040810204080ULL;
    for (u64 sg = ta->s0; sg < ta->s1; sg++) {
        u64 L = sg * SEGW, H = L + SEGW;
        memset(buf, 0, SEGW);
        for (size_t jb = 0; jb < nB; jb++) {
            u64 b = Bl[jb];
            if (SYM ? (2 * b >= H) : (b >= H)) break;
            size_t i = ptr[jb];
            u64 lim = H - b;           /* a < lim  <=>  a + b < H */
            i64 off = (i64)b - (i64)L; /* byte index of a + b is a + off >= 0 by the pointer invariant */
            u8 *bb = buf + off;        /* (only dereferenced at offsets A[q] with A[q] + off >= 0) */
            size_t q = i;
            while (q + 8 <= nA && (u64)A[q + 7] < lim) {   /* runs of 8 (A is sorted) */
                bb[A[q]] = 1; bb[A[q + 1]] = 1; bb[A[q + 2]] = 1; bb[A[q + 3]] = 1;
                bb[A[q + 4]] = 1; bb[A[q + 5]] = 1; bb[A[q + 6]] = 1; bb[A[q + 7]] = 1;
                q += 8;
            }
            while (q < nA && (u64)A[q] < lim) { bb[A[q]] = 1; q++; }
            pairs += q - i;
            ptr[jb] = q;
        }
        u64 *out = T + (L >> 6);
        for (u64 w = 0; w < SEGW / 64; w++) {
            u64 word = 0;
            for (int g = 0; g < 8; g++) { u64 x; memcpy(&x, buf + 64 * w + 8 * g, 8); word |= ((x * MAGIC) >> 56) << (8 * g); }
            out[w] = word;
        }
    }
    ta->pairs = pairs;
    free(buf); free(ptr);
    return NULL;
}

/* same sumset, but the segment buffer holds one BIT per n (SEGW bytes = 8*SEGW n per
   segment, still L1-resident), so there are 8x fewer (segment, b) runs. */
static int BITSEG = 1;
static void *tb_thread_bits(void *vp) {
    tb_arg *ta = vp;
    u64 SB = 8 * SEGW;                    /* n per segment */
    u64 *buf = xmalloc(SEGW);
    size_t *ptr = xmalloc((nB ? nB : 1) * sizeof(size_t));
    u64 L0 = ta->s0 * SB;
    for (size_t jb = 0; jb < nB; jb++) {
        u64 b = Bl[jb], need = L0 > b ? L0 - b : 0;
        if (SYM && need < b) need = b;
        ptr[jb] = lb_u32(A, nA, need);
    }
    u64 pairs = 0;
    for (u64 sg = ta->s0; sg < ta->s1; sg++) {
        u64 L = sg * SB, H = L + SB;
        memset(buf, 0, SEGW);
        for (size_t jb = 0; jb < nB; jb++) {
            u64 b = Bl[jb];
            if (SYM ? (2 * b >= H) : (b >= H)) break;
            size_t i = ptr[jb];
            u64 lim = H - b;
            i64 off = (i64)b - (i64)L;     /* bit index of a + b in the segment is a + off >= 0 */
            size_t q = i;
#define SETB(v) do { u64 _v = (u64)((i64)(v) + off); buf[_v >> 6] |= 1ULL << (_v & 63); } while (0)
            while (q + 8 <= nA && (u64)A[q + 7] < lim) {
                SETB(A[q]); SETB(A[q + 1]); SETB(A[q + 2]); SETB(A[q + 3]);
                SETB(A[q + 4]); SETB(A[q + 5]); SETB(A[q + 6]); SETB(A[q + 7]);
                q += 8;
            }
            while (q < nA && (u64)A[q] < lim) { SETB(A[q]); q++; }
#undef SETB
            pairs += q - i;
            ptr[jb] = q;
        }
        memcpy(T + (L >> 6), buf, SEGW);
    }
    ta->pairs = pairs;
    free(buf); free(ptr);
    return NULL;
}

static void build_T(void) {
    double t = now();
    TWORDS = M / 64 + 8;
    T = xcalloc(TWORDS, sizeof(u64));
    B0F = xmalloc((nFM + 1) * sizeof(u32));
    B0F[0] = 0; for (size_t i = 0; i < nFM; i++) B0F[i + 1] = (u32)F[i];
    A = S2; nA = nS2;
    if (R == 3) { Bl = B0F; nB = nFM + 1; SYM = 0; }
    else        { Bl = S2;  nB = nS2;     SYM = 1; }
    u64 segn = BITSEG ? 8 * SEGW : SEGW;      /* n per segment */
    if (M % segn) die("M must be a multiple of the segment length (8*segw with bit segments)");
    u64 nseg = M / segn, sbeg = 0;
    if (TOPFRAC > 0) { sbeg = (u64)((double)nseg * (1.0 - TOPFRAC)); LOG("T: TIMING ONLY: building segments [%llu, %llu) of %llu\n", (unsigned long long)sbeg, (unsigned long long)nseg, (unsigned long long)nseg); }
    pthread_t th[64]; tb_arg ar[64];
    for (int k = 0; k < NT; k++) { ar[k].s0 = sbeg + (nseg - sbeg) * k / NT; ar[k].s1 = sbeg + (nseg - sbeg) * (k + 1) / NT; spawn(&th[k], BITSEG ? tb_thread_bits : tb_thread, &ar[k]); }
    u64 pairs = 0;
    for (int k = 0; k < NT; k++) { join(th[k]); pairs += ar[k].pairs; }
    u64 pc = 0, h = 1469598103934665603ULL;
    for (size_t w = 0; w < M / 64; w++) { pc += (u64)__builtin_popcountll(T[w]); h = (h ^ T[w]) * 1099511628211ULL; h ^= h >> 29; }
    for (size_t w = M / 64; w < TWORDS; w++) if (T[w]) die("T padding not zero");
    LOG("T: [%s segments of %llu n] sums of <= %d below M=%llu as sparse sumset S2 (+) %s: %llu pairs written, %llu members (density %.6f) (%.2fs, %.1f MB)\n",
        BITSEG ? "bit" : "byte", (unsigned long long)segn, R, (unsigned long long)M, R == 3 ? "({0} u F)" : "S2 [a>=b]", (unsigned long long)pairs, (unsigned long long)pc,
        (double)pc / (double)M, now() - t, TWORDS * 8.0 / 1048576);
    LOG("T: checksum %016llx\n", (unsigned long long)h);
    if (TOPFRAC > 0) { LOG("T: timing-only run, %llu pairs in the top %.3f of the segments; exiting\n", (unsigned long long)pairs, TOPFRAC); exit(0); }
}

/* -------------------------------------------- small S_{<=3} for r = 4 */
static u64 *S3s = NULL; static u64 NS3 = 0;   /* bitset of sums of <= 3 on [0, NS3) (r = 4 only) */
static void build_S3small(u64 bound) {
    NS3 = bound < M ? bound : M;
    S3s = xcalloc(NS3 / 64 + 2, sizeof(u64));
    for (size_t j = 0; j <= nFM; j++) {
        u64 b = B0F[j]; if (b >= NS3) break;
        for (size_t i = 0; i < nS2 && (u64)S2[i] + b < NS3; i++) { u64 v = (u64)S2[i] + b; S3s[v >> 6] |= 1ULL << (v & 63); }
    }
}

/* -------------------------------------------- exact membership, s < M */
static int in_S(int k, u64 s) {
    if (s == 0) return 1;
    if (k <= 0) return 0;
    if (k == 1) return has_u64(F, nF, s);
    if (k == 2) return has_u32(S2, nS2, s);
    if (k == R) return Tbit(s);
    if (k == R + 1) {
        if (Tbit(s)) return 1;
        for (size_t i = 0; i < nF && F[i] <= s; i++) if (Tbit(s - F[i])) return 1;
        return 0;
    }
    if (k > R + 1) die("in_S: k too large");
    /* 3 <= k < R  (k = 3, r = 4) */
    if (k == 3 && S3s && s < NS3) return (int)((S3s[s >> 6] >> (s & 63)) & 1);
    if (in_S(k - 1, s)) return 1;
    for (size_t i = 0; i < nF && F[i] <= s; i++) if (in_S(k - 1, s - F[i])) return 1;
    return 0;
}
/* exhaustive test of s in A (+) B, straight from the lists (for checking T) */
static int in_sumset(u64 s) {
    for (size_t j = 0; j < nB && (u64)Bl[j] <= s; j++) {
        u64 b = Bl[j];
        if (SYM && 2 * b > s) break;
        if (has_u32(A, nA, s - b)) return 1;
    }
    return 0;
}
/* explicit decomposition of s < M into at most k r-full numbers (nonzero summands);
   returns the number of summands, or -1 if s is not a sum of <= k. Largest c first. */
static int decompose(u64 s, int k, u64 *out) {
    if (s == 0) return 0;
    if (k <= 0) return -1;
    if (has_u64(F, nF, s)) { out[0] = s; return 1; }
    if (k == 1) return -1;
    size_t j = ub_u64(F, nF, s);
    while (j > 0) {
        j--;
        u64 c = F[j];
        if (in_S(k - 1, s - c)) {
            out[0] = c;
            int t = decompose(s - c, k - 1, out + 1);
            if (t < 0) die("decompose: inconsistent membership data");
            return t + 1;
        }
    }
    return -1;
}

/* --------------------------------- exceptions below M (not sums of <= r+1) */
static u64 *EXC = NULL; static size_t nEXC = 0;
typedef struct { u64 w0, w1; u64 *e; size_t ne, cap; } ex_arg;
static void *ex_thread(void *vp) {
    ex_arg *ea = vp;
    for (u64 w = ea->w0; w < ea->w1; w++) {
        u64 n0 = 64 * w;
        u64 m = ~T[w];
        if (w == 0) m &= ~1ULL;      /* n = 0 is not a positive integer */
        for (size_t i = 0; m && i < nF && F[i] <= n0 + 63; i++) m &= ~get64((i64)n0 - (i64)F[i]);
        while (m) {
            int b = __builtin_ctzll(m); m &= m - 1;
            if (ea->ne == ea->cap) { ea->cap = ea->cap ? 2 * ea->cap : 1024; ea->e = xrealloc(ea->e, ea->cap * sizeof(u64)); }
            ea->e[ea->ne++] = n0 + (u64)b;
        }
    }
    return NULL;
}
static void exceptions_below_M(void) {
    double t = now();
    u64 nw = M / 64;
    pthread_t th[64]; ex_arg ar[64];
    for (int k = 0; k < NT; k++) { memset(&ar[k], 0, sizeof ar[k]); ar[k].w0 = nw * k / NT; ar[k].w1 = nw * (k + 1) / NT; spawn(&th[k], ex_thread, &ar[k]); }
    nEXC = 0;
    for (int k = 0; k < NT; k++) { join(th[k]); }
    for (int k = 0; k < NT; k++) nEXC += ar[k].ne;
    EXC = xmalloc((nEXC + 1) * sizeof(u64));
    size_t p = 0;
    for (int k = 0; k < NT; k++) { memcpy(EXC + p, ar[k].e, ar[k].ne * sizeof(u64)); p += ar[k].ne; free(ar[k].e); }
    qsort(EXC, nEXC, sizeof(u64), cmp_u64);
    LOG("EXCEPTIONS: %zu positive integers < M=%llu are NOT sums of at most %d %d-full numbers; largest = %llu (%.2fs)\n",
        nEXC, (unsigned long long)M, R + 1, R, nEXC ? (unsigned long long)EXC[nEXC - 1] : 0ULL, now() - t);
    printf("EXCEPTION LIST (%zu):", nEXC);
    for (size_t i = 0; i < nEXC; i++) { if (i < 60 || nEXC <= 100) printf(" %llu", (unsigned long long)EXC[i]); else if (i == 60) printf(" ..."); }
    printf("\n");
    if (EXCFILE) {
        FILE *f = fopen(EXCFILE, "w"); if (!f) die("cannot open exception file");
        for (size_t i = 0; i < nEXC; i++) fprintf(f, "%llu\n", (unsigned long long)EXC[i]);
        fclose(f);
        LOG("exception list written to %s\n", EXCFILE);
    }
}

/* -------------------------------------------- counts at 10^k checkpoints */
static u64 popcount_T_upto(u64 N) {   /* #{n in [1, N] : T[n]} */
    u64 c = 0, full = (N + 1) / 64;
    for (u64 w = 0; w < full; w++) c += (u64)__builtin_popcountll(T[w]);
    u64 rest = (N + 1) % 64;
    if (rest) c += (u64)__builtin_popcountll(T[full] & ((1ULL << rest) - 1));
    return c - (T[0] & 1);
}
static void print_counts(void) {
    printf("COUNTS of n in [1, N] that are sums of at most k %d-full numbers:\n", R);
    printf("  %14s", "N"); for (int k = 1; k <= R + 1; k++) printf(" %12s%d", "k=", k); printf("\n");
    for (u64 N = 10; N < M; N *= 10) {
        u64 c1 = ub_u64(F, nF, N);
        u64 c2 = ub_u32(S2, nS2, N) - 1;
        u64 c3 = 0;
        if (R == 4) {
            if (N >= NS3) break;
            u64 full = (N + 1) / 64, rest = (N + 1) % 64;
            for (u64 w = 0; w < full; w++) c3 += (u64)__builtin_popcountll(S3s[w]);
            if (rest) c3 += (u64)__builtin_popcountll(S3s[full] & ((1ULL << rest) - 1));
            c3 -= 1; /* n = 0 */
        }
        u64 cR = popcount_T_upto(N);
        u64 cR1 = N - ub_u64(EXC, nEXC, N);
        printf("  %14llu %13llu %13llu", (unsigned long long)N, (unsigned long long)c1, (unsigned long long)c2);
        if (R == 4) printf(" %13llu", (unsigned long long)c3);
        printf(" %13llu %13llu\n", (unsigned long long)cR, (unsigned long long)cR1);
    }
}

/* ------------------------------------------------------- the main check */
static atomic_ullong next_blk;
static u64 nblk;
#define CHUNK 4
static volatile u64 cur_blk[64];
typedef struct {
    int tid;
    u64 *fails; size_t nfails, capf;
    u64 blocks, dense_passes, sparse_passes, words_sparse;
    u64 hist[40];          /* candidates used per block */
} mc_arg;

static void add_fail(mc_arg *a, u64 n) {
    if (a->nfails == a->capf) { a->capf = a->capf ? 2 * a->capf : 1024; a->fails = xrealloc(a->fails, a->capf * sizeof(u64)); }
    a->fails[a->nfails++] = n;
}

static void *mc_thread(void *vp) {
    mc_arg *a = vp;
    size_t nwmax = BLK / 64;
    u64 *miss = xmalloc((nwmax + 1) * sizeof(u64));
    u32 *lst = xmalloc((nwmax + 1) * sizeof(u32));
    double tlast = now(), tstart = tlast;
    u64 cnt = 0;
    for (;;) {
        u64 k0 = atomic_fetch_add(&next_blk, CHUNK);
        if (k0 >= nblk) break;
        cur_blk[a->tid] = k0;
        u64 k1 = k0 + CHUNK < nblk ? k0 + CHUNK : nblk;
        for (u64 k = k0; k < k1; k++) {
            u64 N = LO + k * BLK;
            u64 Nend = N + BLK - 1; if (Nend > HI) Nend = HI;
            u64 nbits = Nend - N + 1;
            size_t nw = (size_t)((nbits + 63) / 64);
            u64 lastmask = (nbits % 64) ? ((1ULL << (nbits % 64)) - 1) : ~0ULL;
            /* admissible for every n in the block: Nend - M + 1 <= c <= N */
            size_t ci = lb_u64(F, nF, Nend - M + 1), ce = ub_u64(F, nF, N);
            size_t nz = nw, nl = 0;
            int dense = 1, first = 1, used = 0;
            while (nz > 0 && ci < ce) {
                u64 base = N - F[ci]; ci++; used++;
                if (dense) {
                    const u64 *src = T + (base >> 6);
                    unsigned s = (unsigned)(base & 63), t = 64 - s;
                    if (first) {
                        if (s == 0) for (size_t w = 0; w < nw; w++) miss[w] = ~src[w];
                        else        for (size_t w = 0; w < nw; w++) miss[w] = ~((src[w] >> s) | (src[w + 1] << t));
                        miss[nw - 1] &= lastmask;
                        first = 0;
                    } else {
                        if (s == 0) for (size_t w = 0; w < nw; w++) miss[w] &= ~src[w];
                        else        for (size_t w = 0; w < nw; w++) miss[w] &= ~((src[w] >> s) | (src[w + 1] << t));
                    }
                    a->dense_passes++;
                    nz = 0;
                    for (size_t w = 0; w < nw; w++) nz += (miss[w] != 0);
                    if (nz * 8 < nw) { dense = 0; nl = 0; for (size_t w = 0; w < nw; w++) if (miss[w]) lst[nl++] = (u32)w; }
                } else {
                    size_t m = 0;
                    for (size_t q = 0; q < nl; q++) {
                        u32 w = lst[q];
                        u64 v = miss[w] & ~get64((i64)(base + 64 * (u64)w));
                        miss[w] = v;
                        if (v) lst[m++] = w;
                    }
                    a->sparse_passes++; a->words_sparse += nl;
                    nl = m; nz = m;
                }
            }
            if (first) { /* no admissible candidate at all */
                for (size_t w = 0; w < nw; w++) miss[w] = ~0ULL;
                miss[nw - 1] &= lastmask;
                dense = 1; nz = nw;
            }
            a->hist[used < 39 ? used : 39]++;
            a->blocks++;
            if (nz > 0) {
                if (dense) { for (size_t w = 0; w < nw; w++) { u64 v = miss[w]; while (v) { int b = __builtin_ctzll(v); v &= v - 1; add_fail(a, N + 64 * w + (u64)b); } } }
                else { for (size_t q = 0; q < nl; q++) { u32 w = lst[q]; u64 v = miss[w]; while (v) { int b = __builtin_ctzll(v); v &= v - 1; add_fail(a, N + 64 * (u64)w + (u64)b); } } }
            }
        }
        if (a->tid == 0 && ((++cnt) & 63) == 0) {
            double tn = now();
            if (tn - tlast > 30.0) {
                tlast = tn;
                u64 done = ~0ULL; for (int q = 0; q < NT; q++) if (cur_blk[q] < done) done = cur_blk[q];
                u64 handed = atomic_load(&next_blk); if (handed > nblk) handed = nblk;
                double frac = (double)handed / (double)nblk, el = tn - tstart;
                u64 safe = LO + done * BLK; if (safe > HI + 1) safe = HI + 1;
                LOG("progress: %.3f%% of blocks handed out (ETA %.0fs); all n < %llu finished (restart point for --lo); quick-fails so far (thread 0) %zu\n",
                    100.0 * frac, frac > 0 ? el * (1.0 - frac) / frac : 0.0, (unsigned long long)safe, a->nfails);
            }
        }
    }
    cur_blk[a->tid] = ~0ULL;
    free(miss); free(lst);
    return NULL;
}

/* exhaustive search for one n >= M; returns #summands written to out, or -1 */
static int thorough(u64 n, u64 *out, int *stage, u64 *pairs_tested) {
    /* stage A: every admissible single large summand */
    size_t i0 = lb_u64(F, nF, n - M + 1), i1 = ub_u64(F, nF, n);
    for (size_t i = i0; i < i1; i++)
        if (Tbit(n - F[i])) { out[0] = F[i]; int t = decompose(n - F[i], R, out + 1); if (t < 0) die("thorough: decompose failed"); *stage = 1; return t + 1; }
    /* stage B: two large summands c1 >= c2 >= 1, s = n - c1 - c2 in [0, M) a sum of <= R-1 */
    for (size_t i = i1; i-- > 0;) {
        u64 c1 = F[i];
        if (2 * c1 + M <= n) break;                  /* c1 + c2 <= 2 c1 < n - M + 1 */
        u64 rem = n - c1;
        u64 lo2 = rem >= M ? rem - M + 1 : 1, hi2 = c1 < rem ? c1 : rem;
        if (lo2 > hi2) continue;
        size_t j0 = lb_u64(F, nF, lo2), j1 = ub_u64(F, nF, hi2);
        for (size_t j = j0; j < j1; j++) {
            u64 s = rem - F[j];
            (*pairs_tested)++;
            if (in_S(R - 1, s)) {
                out[0] = c1; out[1] = F[j];
                int t = decompose(s, R - 1, out + 2); if (t < 0) die("thorough: decompose failed (B)");
                *stage = 2; return t + 2;
            }
        }
    }
    *stage = 0;
    return -1;
}

static int check_rep(u64 n, const u64 *s, int k) {   /* sum and r-fullness by trial division */
    unsigned __int128 sum = 0;
    if (k > R + 1) return 0;
    for (int i = 0; i < k; i++) { if (s[i] == 0 || !rfull_td(s[i])) return 0; sum += s[i]; }
    return sum == n;
}

/* quick pass over [lo, hi] (sets the globals LO/HI used by mc_thread); appends
   the left-over n to *fails; returns statistics through *st */
typedef struct { u64 blocks, dp, sp, ws, hist[40]; double secs; } qstat;
static void quick_pass(u64 lo, u64 hi, u64 **fails, size_t *nf, size_t *capf, qstat *st) {
    double t = now();
    LO = lo; HI = hi;
    nblk = (HI - LO) / BLK + 1;
    atomic_store(&next_blk, 0);
    pthread_t th[64]; mc_arg ar[64];
    for (int k = 0; k < NT; k++) { memset(&ar[k], 0, sizeof ar[k]); ar[k].tid = k; cur_blk[k] = 0; }
    for (int k = 0; k < NT; k++) spawn(&th[k], mc_thread, &ar[k]);
    for (int k = 0; k < NT; k++) join(th[k]);
    memset(st, 0, sizeof *st);
    for (int k = 0; k < NT; k++) {
        st->blocks += ar[k].blocks; st->dp += ar[k].dense_passes; st->sp += ar[k].sparse_passes; st->ws += ar[k].words_sparse;
        for (int h = 0; h < 40; h++) st->hist[h] += ar[k].hist[h];
        if (*nf + ar[k].nfails > *capf) { *capf = 2 * (*nf + ar[k].nfails) + 1024; *fails = xrealloc(*fails, *capf * sizeof(u64)); }
        memcpy(*fails + *nf, ar[k].fails, ar[k].nfails * sizeof(u64)); *nf += ar[k].nfails; free(ar[k].fails);
    }
    st->secs = now() - t;
}

/* parallel thorough search over a batch of left-overs */
typedef struct { u64 out[8]; int k, stage; } trow;
typedef struct { int tid; const u64 *n; size_t cnt; trow *res; u64 pairs; } tt_arg;
static void *tt_thread(void *vp) {
    tt_arg *a = vp;
    double tlast = now();
    for (size_t i = (size_t)a->tid; i < a->cnt; i += (size_t)NT) {
        trow *r = &a->res[i];
        r->k = thorough(a->n[i], r->out, &r->stage, &a->pairs);
        if (r->k >= 0 && !check_rep(a->n[i], r->out, r->k)) die("thorough: representation failed verification");
        if (a->tid == 0 && now() - tlast > 30.0) { tlast = now(); LOG("thorough progress: %zu of %zu\n", i, a->cnt); }
    }
    return NULL;
}

static u64 SLICES = 0, SLICELEN = 0;

static size_t main_check(void) {
    u64 *fails = NULL; size_t nf = 0, capf = 0;
    qstat st, tot; memset(&tot, 0, sizeof tot);
    u64 nn = 0;
    u64 RLO = LO, RHI = HI;    /* full requested range */
    if (SLICES == 0) {
        LOG("MAIN: checking every n in [%llu, %llu] (%llu blocks of %llu) with %d thread(s)\n",
            (unsigned long long)RLO, (unsigned long long)RHI, (unsigned long long)((RHI - RLO) / BLK + 1), (unsigned long long)BLK, NT);
        quick_pass(RLO, RHI, &fails, &nf, &capf, &tot);
        nn = RHI - RLO + 1;
    } else {
        if (SLICELEN == 0 || SLICELEN > RHI - RLO + 1) die("bad --slices length");
        LOG("MAIN (sampling mode): %llu slices of %llu consecutive n spread over [%llu, %llu]; NOT a full check\n",
            (unsigned long long)SLICES, (unsigned long long)SLICELEN, (unsigned long long)RLO, (unsigned long long)RHI);
        printf("  %16s %16s %9s %10s %8s %10s\n", "slice lo", "slice hi", "secs", "n/s", "dense/b", "quickfails");
        for (u64 i = 0; i < SLICES; i++) {
            u64 span = RHI - RLO + 1 - SLICELEN;
            u64 lo = RLO + (SLICES > 1 ? (u64)((unsigned __int128)span * i / (SLICES - 1)) : 0);
            u64 hi = lo + SLICELEN - 1;
            size_t before = nf;
            quick_pass(lo, hi, &fails, &nf, &capf, &st);
            printf("  %16llu %16llu %9.2f %10.3g %8.2f %10zu\n", (unsigned long long)lo, (unsigned long long)hi, st.secs,
                   (double)SLICELEN / (st.secs > 0 ? st.secs : 1e-9), (double)st.dp / (double)st.blocks, nf - before);
            fflush(stdout);
            tot.blocks += st.blocks; tot.dp += st.dp; tot.sp += st.sp; tot.ws += st.ws; tot.secs += st.secs;
            for (int h = 0; h < 40; h++) tot.hist[h] += st.hist[h];
            nn += SLICELEN;
        }
    }
    qsort(fails, nf, sizeof(u64), cmp_u64);
    LOG("MAIN quick pass: %llu blocks, %llu n, %.1fs (%.3g n/s); dense passes %llu (%.2f/block), sparse passes %llu (%llu words); quick-fails %zu\n",
        (unsigned long long)tot.blocks, (unsigned long long)nn, tot.secs, (double)nn / (tot.secs > 0 ? tot.secs : 1e-9),
        (unsigned long long)tot.dp, (double)tot.dp / (double)tot.blocks, (unsigned long long)tot.sp, (unsigned long long)tot.ws, nf);
    printf("  candidates used per block:");
    for (int h = 0; h < 40; h++) if (tot.hist[h]) printf(" %d:%llu", h, (unsigned long long)tot.hist[h]);
    printf("\n");

    /* thorough search of the left-overs, in batches, in parallel */
    size_t unresolved = 0, stA = 0, stB = 0, capu = 1024;
    u64 *unres = xmalloc(capu * sizeof(u64));
    u64 pairs = 0;
    FILE *ff = FAILFILE ? fopen(FAILFILE, "w") : NULL;
    if (FAILFILE && !ff) die("cannot open fails file");
    double t2 = now();
    const size_t BATCH = 1 << 18;
    trow *res = xmalloc(BATCH * sizeof(trow));
    for (size_t b0 = 0; b0 < nf; b0 += BATCH) {
        size_t cnt = nf - b0 < BATCH ? nf - b0 : BATCH;
        pthread_t th[64]; tt_arg ar[64];
        for (int k = 0; k < NT; k++) { ar[k].tid = k; ar[k].n = fails + b0; ar[k].cnt = cnt; ar[k].res = res; ar[k].pairs = 0; spawn(&th[k], tt_thread, &ar[k]); }
        for (int k = 0; k < NT; k++) { join(th[k]); pairs += ar[k].pairs; }
        for (size_t i = 0; i < cnt; i++) {
            u64 n = fails[b0 + i]; trow *r = &res[i];
            if (r->k < 0) {
                if (unresolved == capu) { capu *= 2; unres = xrealloc(unres, capu * sizeof(u64)); }
                unres[unresolved++] = n;
                if (ff) fprintf(ff, "%llu UNRESOLVED\n", (unsigned long long)n);
                continue;
            }
            if (r->stage == 1) stA++; else stB++;
            if (ff) { fprintf(ff, "%llu stage%c", (unsigned long long)n, r->stage == 1 ? 'A' : 'B'); for (int q = 0; q < r->k; q++) fprintf(ff, " %llu", (unsigned long long)r->out[q]); fprintf(ff, "\n"); }
            if (b0 + i < 10) { printf("  quick-fail %llu resolved (stage %c):", (unsigned long long)n, r->stage == 1 ? 'A' : 'B'); for (int q = 0; q < r->k; q++) printf(" %llu", (unsigned long long)r->out[q]); printf("\n"); }
        }
    }
    free(res);
    if (ff) fclose(ff);
    LOG("MAIN thorough pass: %zu quick-fails -> %zu resolved with one large summand (all admissible c), %zu with two large summands, %zu UNRESOLVED (%.2fs, %llu pair tests)\n",
        nf, stA, stB, unresolved, now() - t2, (unsigned long long)pairs);
    if (unresolved) {
        printf("UNRESOLVED n (not shown to be sums of <= %d %d-full numbers):", R + 1, R);
        for (size_t i = 0; i < unresolved && i < 1000; i++) printf(" %llu", (unsigned long long)unres[i]);
        if (unresolved > 1000) printf(" ... (%zu in total; see --fails file)", unresolved);
        printf("\n");
    }
    if (SLICES == 0)
        printf("MAIN RESULT: r=%d, range [%llu, %llu]: %s\n", R, (unsigned long long)RLO, (unsigned long long)RHI,
               unresolved ? "SOME n UNRESOLVED (see list above)" : "every n is a sum of at most r+1 r-full numbers");
    else
        printf("MAIN RESULT (sampling mode, %llu slices of %llu): %s\n", (unsigned long long)SLICES, (unsigned long long)SLICELEN,
               unresolved ? "SOME n UNRESOLVED (see list above)" : "every sampled n is a sum of at most r+1 r-full numbers");
    LO = RLO; HI = RHI;
    free(fails); free(unres);
    return unresolved;
}

/* ------------------------------------------------------------ self tests */
static void tcheck(void) {
    if (TCHECK <= 0) return;
    double t = now();
    rng_state = SEED ^ 0x1111;
    long bad = 0, ones = 0;
    for (long i = 0; i < TCHECK; i++) {
        u64 s = (i & 1) ? rnd_range(0, M - 1) : rnd_range(M - (M >> 3), M - 1);   /* half uniform, half in the top eighth */
        int a = Tbit(s), b = in_sumset(s);
        ones += a;
        if (a != b) { if (bad < 10) printf("  T MISMATCH at %llu: T=%d exhaustive=%d\n", (unsigned long long)s, a, b); bad++; }
    }
    LOG("TCHECK: %ld random s < M: T[s] vs exhaustive list search: %ld mismatches (%ld members) (%.2fs)\n", TCHECK, bad, ones, now() - t);
    if (bad) die("T disagrees with exhaustive search");
}

static void spot(void) {
    if (SPOT <= 0) return;
    double t = now();
    rng_state = SEED ^ 0x2222;
    FILE *f = REPFILE ? fopen(REPFILE, "w") : NULL;
    if (REPFILE && !f) die("cannot open rep file");
    if (f) fprintf(f, "# r=%d  lines: n k s_1 ... s_k  (n = s_1 + ... + s_k, each s_i r-full, k <= r+1)\n", R);
    long ok = 0, fail = 0;
    u64 Elo = nEXC ? EXC[nEXC - 1] + 1 : 1;
    for (long i = 0; i < SPOT; i++) {
        u64 n, out[16]; int k = -1;
        if (i % 4 == 0 && Elo < M) {                 /* a quarter in (E_r, M) */
            n = rnd_range(Elo, M - 1);
            k = decompose(n, R + 1, out);
        } else {
            if (NOMAIN && i % 4 != 0) n = rnd_range(Elo, M - 1);
            else n = rnd_range(LO, HI);
            if (n < M) k = decompose(n, R + 1, out);
            else {
                size_t i0 = lb_u64(F, nF, n - M + 1), i1 = ub_u64(F, nF, n);
                for (size_t q = i0; q < i1; q++) if (Tbit(n - F[q])) { out[0] = F[q]; int tt = decompose(n - F[q], R, out + 1); if (tt < 0) die("spot: decompose"); k = tt + 1; break; }
                if (k < 0) { int st; u64 pt = 0; k = thorough(n, out, &st, &pt); }
            }
        }
        if (k < 0 || !check_rep(n, out, k)) { fail++; printf("  SPOT FAIL n=%llu\n", (unsigned long long)n); continue; }
        ok++;
        if (f) { fprintf(f, "%llu %d", (unsigned long long)n, k); for (int q = 0; q < k; q++) fprintf(f, " %llu", (unsigned long long)out[q]); fprintf(f, "\n"); }
        if (i < 6) { printf("  example: %llu =", (unsigned long long)n); for (int q = 0; q < k; q++) printf(" %s%llu", q ? "+ " : "", (unsigned long long)out[q]); printf("\n"); }
    }
    if (f) fclose(f);
    LOG("SPOT: %ld explicit representations found and verified (sum + trial-division r-fullness), %ld failures (%.2fs)%s%s\n",
        ok, fail, now() - t, REPFILE ? "; written to " : "", REPFILE ? REPFILE : "");
    if (fail) die("spot check failed");
}

static void dump(void) {
    if (!DUMPFILE) return;
    double t = now();
    if (DUMPN > M) DUMPN = M;
    FILE *f = fopen(DUMPFILE, "wb"); if (!f) die("cannot open dump file");
    u8 *b = xmalloc(DUMPN);
    for (u64 n = 0; n < DUMPN; n++) {
        int k;
        if (n == 0) k = 0;
        else if (in_S(1, n)) k = 1;
        else if (in_S(2, n)) k = 2;
        else if (R == 4 && in_S(3, n)) k = 3;
        else if (Tbit(n)) k = R;
        else if (in_S(R + 1, n)) k = R + 1;
        else k = R + 2;
        b[n] = (u8)k;
    }
    fwrite(b, 1, DUMPN, f); fclose(f); free(b);
    LOG("DUMP: minimal number of summands (capped at r+2) for n in [0, %llu) written to %s (%.2fs)\n", (unsigned long long)DUMPN, DUMPFILE, now() - t);
}

/* ------------------------------------------------------------------ main */
static void usage(void) {
    printf("usage: verifyB -r R -X X -M M [-t threads] [--lo A] [--hi B] [--segw bytes] [--blk n]\n"
           "               [--sieve Y] [--spot K] [--tcheck K] [--seed S] [--dump N file]\n"
           "               [--exc file] [--reps file] [--fails file] [--nomain] [--nodfs] [--serial]\n"
           "               [--slices K L]   (sample K slices of L consecutive n instead of the full range)\n"
           "numbers may be written as 1e13 or 2^32\n");
    exit(1);
}
int main(int argc, char **argv) {
    T0 = now();
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
#define NEXT (i + 1 < argc ? argv[++i] : (usage(), (char *)0))
        if (!strcmp(a, "-r")) R = atoi(NEXT);
        else if (!strcmp(a, "-X")) X = parse_num(NEXT);
        else if (!strcmp(a, "-M")) M = parse_num(NEXT);
        else if (!strcmp(a, "-t")) NT = atoi(NEXT);
        else if (!strcmp(a, "--lo")) { LO = parse_num(NEXT); LO_SET = 1; }
        else if (!strcmp(a, "--hi")) { HI = parse_num(NEXT); HI_SET = 1; }
        else if (!strcmp(a, "--segw")) SEGW = parse_num(NEXT);
        else if (!strcmp(a, "--blk")) BLK = parse_num(NEXT);
        else if (!strcmp(a, "--sieve")) SIEVE_Y = parse_num(NEXT);
        else if (!strcmp(a, "--spot")) SPOT = (long)parse_num(NEXT);
        else if (!strcmp(a, "--tcheck")) TCHECK = (long)parse_num(NEXT);
        else if (!strcmp(a, "--seed")) SEED = parse_num(NEXT);
        else if (!strcmp(a, "--dump")) { DUMPN = parse_num(NEXT); DUMPFILE = NEXT; }
        else if (!strcmp(a, "--exc")) EXCFILE = NEXT;
        else if (!strcmp(a, "--reps")) REPFILE = NEXT;
        else if (!strcmp(a, "--fails")) FAILFILE = NEXT;
        else if (!strcmp(a, "--nomain")) NOMAIN = 1;
        else if (!strcmp(a, "--nodfs")) NODFS = 1;
        else if (!strcmp(a, "--serial")) SERIAL = 1;
        else if (!strcmp(a, "--timetop")) TOPFRAC = atof(NEXT);
        else if (!strcmp(a, "--byteseg")) BITSEG = 0;
        else if (!strcmp(a, "--bitseg")) BITSEG = 1;
        else if (!strcmp(a, "--slices")) { SLICES = parse_num(NEXT); SLICELEN = parse_num(NEXT); }
        else usage();
    }
    if (R != 3 && R != 4) die("only r = 3 and r = 4 are supported");
    if (NT < 1 || NT > 64) die("threads must be in 1..64");
    if (M > (1ULL << 32)) die("M must be <= 2^32 (S2 is stored as uint32)");
    if (SEGW > M) SEGW = M;
    if (SEGW % 64 || M % SEGW) die("M must be a multiple of the segment buffer size (--segw), which must be a multiple of 64");
    if (BLK % 64 || BLK == 0 || BLK > M / 2) die("--blk must be a positive multiple of 64 and <= M/2");
    if (X < M) X = M;   /* F must cover [0, M) */
    if (!LO_SET) LO = M;
    if (!HI_SET) HI = X;
    if (LO < M) die("--lo must be >= M (n < M are handled exactly)");
    if (HI > X) die("--hi must be <= X");
    if (HI < LO) NOMAIN = 1;
    printf("verifyB: r=%d X=%llu M=%llu threads=%d main range [%llu, %llu]%s segw=%llu blk=%llu\n",
           R, (unsigned long long)X, (unsigned long long)M, NT, (unsigned long long)LO, (unsigned long long)HI,
           NOMAIN ? " (main check skipped)" : "", (unsigned long long)SEGW, (unsigned long long)BLK);
    fflush(stdout);

    generate_F();
    build_S2();
    build_T();
    if (R == 4) { u64 b = 100000064ULL; if (DUMPN + 64 > b) b = DUMPN + 64; build_S3small(b); }
    exceptions_below_M();
    print_counts();
    tcheck();
    dump();
    size_t unres = 0;
    if (!NOMAIN) unres = main_check();
    spot();
    u64 E = nEXC ? EXC[nEXC - 1] : 0;
    if (!NOMAIN && SLICES == 0 && LO == M && HI == X && unres == 0)
        printf("CERTIFICATE: r=%d: the positive integers < M=%llu that are not sums of at most %d %d-full numbers are exactly the %zu listed above "
               "(largest E=%llu), and every n in [M, X=%llu] is such a sum; hence every n with %llu < n <= %llu is a sum of at most %d %d-full numbers.\n",
               R, (unsigned long long)M, R + 1, R, nEXC, (unsigned long long)E, (unsigned long long)X, (unsigned long long)E, (unsigned long long)X, R + 1, R);
    else if (!NOMAIN && SLICES == 0)
        printf("PARTIAL RESULT: main range [%llu, %llu] checked with %zu unresolved n; combine with the exact list below M=%llu (largest exception %llu) and the other ranges.\n",
               (unsigned long long)LO, (unsigned long long)HI, unres, (unsigned long long)M, (unsigned long long)E);
    else
        printf("NO CERTIFICATE (main check skipped or sampled only).\n");
    LOG("done. max RSS %.1f MB\n", maxrss_mb());
    return 0;
}
