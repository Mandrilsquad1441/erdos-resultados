// a913.c -- Erdos #913 census: n <= X such that the exponents of n(n+1) are pairwise distinct.
//
// Lemma 1: at most one prime of n(n+1) has exponent 1, so one of n, n+1 (call it m) is powerful,
//          and m has pairwise distinct exponents. Such m are uniquely m = A^2 * s, where s has all
//          exponents >= 3 and pairwise distinct (s = 1 allowed) and A = 1 or A is a prime not dividing s.
// For each m <= X+1 test the neighbour N = m+1 (n = m, if m <= X) and N = m-1 (n = m-1, if m >= 2).
// Test of N with exponent mask M = E(m) (bit e set if some prime of m has exponent e):
//   trial division by primes p in increasing order while p^4 <= R (case 2 in E(m)) or p^3 <= R
//   (case 2 not in E(m)), where R is the current cofactor; each exact prime power p^e of N is checked
//   against the mask (reject if bit e already set) and added. When the loop stops, every prime factor
//   of R is >= p with p^4 > R (resp. p^3 > R), so Omega(R) <= 3 (resp. <= 2). Then:
//   R = 1 ok; R prime -> exponent 1; R = q^2 (q prime) -> exponent 2; R = q^3 (q prime) -> exponent 3;
//   otherwise R is composite and not a prime power with Omega <= 3, i.e. q1q2, q1q2q3 or q1*q2^2:
//   each has two exponents 1 or exponents {1,2}; with 2 in E(m) all are invalid; with Omega <= 2 only
//   q1q2 is possible, invalid. So reject.
// Primality: Miller-Rabin with the first k prime bases (deterministic below the known thresholds),
// Montgomery arithmetic.
// usage: ./a913 X threads outfile
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>

typedef uint64_t u64; typedef unsigned __int128 u128; typedef uint32_t u32;
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }

static u64 X;
// ---- small primes (trial division) ----
static u32 *sp; static size_t nsp; static u64 *spinv, *splim;
static u64 inv64(u64 a) { u64 x = a; for (int i = 0; i < 6; i++) x *= 2 - a * x; return x; }

// ---- Montgomery Miller-Rabin ----
typedef struct { u64 n, ni, r2; } mont;
static inline u64 redc(u128 t, const mont *M) { u64 m = (u64)t * M->ni; u128 mn = (u128)m * M->n; u64 th = t >> 64, mh = mn >> 64; u64 tl = (u64)t, ml = (u64)mn; u64 carry = (tl + ml) < tl; u64 r = th + mh + carry; /* t + mn is divisible by 2^64 */ if (r < th || r >= M->n) r -= M->n; return r; }
static inline u64 mmul(u64 a, u64 b, const mont *M) { return redc((u128)a * b, M); }
static void minit(mont *M, u64 n) { M->n = n; M->ni = -inv64(n); u128 r = ((u128)1 << 64) % n; M->r2 = (u64)((r * r) % n); }
static inline u64 tom(u64 a, const mont *M) { return mmul(a % M->n, M->r2, M); }
static int mr_base(u64 n, u64 a, u64 d, int s, const mont *M) {
    u64 one = tom(1, M), mone = M->n - one;
    u64 x = tom(a, M), y = one;
    u64 e = d;
    while (e) { if (e & 1) y = mmul(y, x, M); x = mmul(x, x, M); e >>= 1; }
    if (y == one || y == mone) return 1;
    for (int i = 1; i < s; i++) { y = mmul(y, y, M); if (y == mone) return 1; if (y == one) return 0; }
    return 0;
}
static int isprime(u64 n) {
    static const u64 B[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == B[i]) return 1; if (n % B[i] == 0) return 0; }
    if (n < 1369) return 1; // 37^2
    int k;
    if (n < 2047ULL) k = 1;
    else if (n < 1373653ULL) k = 2;
    else if (n < 25326001ULL) k = 3;
    else if (n < 3215031751ULL) k = 4;
    else if (n < 2152302898747ULL) k = 5;
    else if (n < 3474749660383ULL) k = 6;
    else if (n < 341550071728321ULL) k = 7;
    else if (n < 3825123056546413051ULL) k = 9;
    else k = 12; // deterministic for n < 3.3e24
    mont M; minit(&M, n);
    u64 d = n - 1; int s = __builtin_ctzll(d); d >>= s;
    for (int i = 0; i < k; i++) if (!mr_base(n, B[i], d, s, &M)) return 0;
    return 1;
}
static u64 isqrt64(u64 n) { u64 r = (u64)sqrtl((long double)n); while ((u128)r * r > n) r--; while ((u128)(r + 1) * (r + 1) <= n) r++; return r; }
static u64 icbrt64(u64 n) { u64 r = (u64)cbrtl((long double)n); while ((u128)r * r * r > n) r--; while ((u128)(r + 1) * (r + 1) * (r + 1) <= n) r++; return r; }

// test N against mask; returns omega(N) >= 0 if valid, -1 if invalid
static int testN(u64 N, u64 mask) {
    int two = (mask >> 2) & 1;
    int om = 0;
    u64 R = N;
    if (R == 0) return -1;
    // p = 2
    if (!(R & 1)) { int e = __builtin_ctzll(R); R >>= e; if ((mask >> e) & 1) return -1; mask |= 1ULL << e; om++; }
    for (size_t i = 1; i < nsp; i++) {
        u64 p = sp[i];
        u128 pp = (u128)p * p;
        if (two) { if (pp * pp > R) break; } else { if (pp * p > R) break; }
        u64 q = R * spinv[i];
        if (q <= splim[i]) {
            int e = 0;
            do { R = q; e++; q = R * spinv[i]; } while (q <= splim[i]);
            if (e >= 64 || ((mask >> e) & 1)) return -1;
            mask |= 1ULL << e; om++;
        }
        if (i == nsp - 1) { fprintf(stderr, "prime table too small for N=%llu\n", (unsigned long long)N); exit(2); }
    }
    if (R == 1) return om;
    if (isprime(R)) { if (mask & 2) return -1; return om + 1; }
    u64 r2 = isqrt64(R);
    if (r2 * r2 == R) { if (isprime(r2)) { if (mask & 4) return -1; return om + 1; } return -1; }
    u64 r3 = icbrt64(R);
    if (r3 * r3 * r3 == R) { if (isprime(r3)) { if (mask & 8) return -1; return om + 1; } return -1; }
    return -1;
}

// ---- s list: exponents >= 3 pairwise distinct ----
typedef struct { u64 s, mask; int om; } sval;
static sval *SV; static size_t nSV, capSV;
static u32 *cp; static size_t ncp; // primes up to (X+1)^(1/3)
static void dfs_s(size_t idx, u64 cur, u64 mask, int om, u64 lim) {
    if (nSV == capSV) { capSV = capSV ? 2 * capSV : 1 << 16; SV = realloc(SV, capSV * sizeof(sval)); }
    SV[nSV].s = cur; SV[nSV].mask = mask; SV[nSV].om = om; nSV++;
    for (size_t i = idx; i < ncp; i++) {
        u64 p = cp[i];
        if ((u128)cur * p * p * p > lim) break;
        u128 pe = (u128)p * p * p; int e = 3;
        while ((u128)cur * pe <= lim) { if (!((mask >> e) & 1)) dfs_s(i + 1, (u64)(cur * pe), mask | (1ULL << e), om + 1, lim); pe *= p; e++; }
    }
}

// ---- big primes A up to sqrt(X+1) ----
static u32 *bp; static size_t nbp;
static void sieve_big(u64 lim) { // all primes <= lim, lim < 2^32
    u64 seg = 1 << 21; size_t cap = (size_t)(lim / log((double)lim) * 1.2) + 1000; bp = malloc(cap * sizeof(u32)); nbp = 0;
    u64 rl = (u64)sqrt((double)lim) + 2; char *small = calloc(rl + 1, 1); u32 *sm = malloc((rl + 1) * sizeof(u32)); size_t nsm = 0;
    for (u64 i = 2; i <= rl; i++) if (!small[i]) { sm[nsm++] = i; for (u64 j = i * i; j <= rl; j += i) small[j] = 1; }
    char *b = malloc(seg);
    for (u64 lo = 0; lo <= lim; lo += seg) {
        u64 hi = lo + seg - 1; if (hi > lim) hi = lim; memset(b, 0, seg);
        for (size_t k = 0; k < nsm; k++) { u64 p = sm[k]; if (p * p > hi) break; u64 st = (lo + p - 1) / p * p; if (st < p * p) st = p * p; for (u64 j = st; j <= hi; j += p) b[j - lo] = 1; }
        for (u64 j = lo; j <= hi; j++) if (j >= 2 && !b[j - lo]) { if (nbp == cap) { cap *= 2; bp = realloc(bp, cap * sizeof(u32)); } bp[nbp++] = (u32)j; }
    }
    free(b); free(small); free(sm);
}

// ---- work units ----
typedef struct { u32 si; u32 lo, hi; } unit; // A = 1 encoded by lo == hi == 0xffffffff
static unit *U; static size_t nU; static atomic_size_t nextU;
typedef struct { u64 n; int om; } hit;
typedef struct { hit *h; size_t nh, cap; u64 tests; } tres;
static void addhit(tres *T, u64 n, int om) { if (T->nh == T->cap) { T->cap = T->cap ? 2 * T->cap : 1 << 16; T->h = realloc(T->h, T->cap * sizeof(hit)); } T->h[T->nh].n = n; T->h[T->nh].om = om; T->nh++; }
static inline void dom(u64 m, u64 mask, int omm, tres *T) {
    if (m <= X) { T->tests++; int o = testN(m + 1, mask); if (o >= 0) addhit(T, m, omm + o); }
    if (m >= 2) { T->tests++; int o = testN(m - 1, mask); if (o >= 0) addhit(T, m - 1, omm + o); }
}
static void *worker(void *arg) {
    tres *T = arg;
    for (;;) {
        size_t u = atomic_fetch_add(&nextU, 1); if (u >= nU) break;
        sval *S = &SV[U[u].si];
        if (U[u].lo == 0xffffffffu) { dom(S->s, S->mask, S->om, T); continue; }
        u64 mask = S->mask | 4;
        for (u32 j = U[u].lo; j < U[u].hi; j++) {
            u64 A = bp[j];
            u128 m = (u128)A * A * S->s;
            if (m > X + 1) break;
            if (S->s % A == 0) continue;
            dom((u64)m, mask, S->om + 1, T);
        }
    }
    return NULL;
}
static int cmphit(const void *a, const void *b) { u64 x = ((const hit *)a)->n, y = ((const hit *)b)->n; return x < y ? -1 : x > y; }

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s X threads outfile\n", argv[0]); return 1; }
    X = (u64)strtold(argv[1], 0); int NT = atoi(argv[2]);
    double t0 = now();
    u64 Y = X + 1;
    // small primes up to max(cbrt(X+2), 2^16) + margin
    u64 tl = icbrt64(X + 2) + 10; if (tl < 70000) tl = 70000;
    { char *c = calloc(tl + 1, 1); sp = malloc((tl + 1) * sizeof(u32)); nsp = 0; for (u64 i = 2; i <= tl; i++) if (!c[i]) { sp[nsp++] = i; for (u64 j = i * i; j <= tl; j += i) c[j] = 1; } free(c); }
    spinv = malloc(nsp * sizeof(u64)); splim = malloc(nsp * sizeof(u64));
    for (size_t i = 0; i < nsp; i++) { spinv[i] = sp[i] & 1 ? inv64(sp[i]) : 0; splim[i] = UINT64_MAX / sp[i]; }
    cp = sp; ncp = 0; while (ncp < nsp && (u128)sp[ncp] * sp[ncp] * sp[ncp] <= Y) ncp++;
    dfs_s(0, 1, 0, 0, Y);
    u64 sqY = isqrt64(Y);
    sieve_big(sqY);
    printf("X=%llu: s-values %zu, primes for A up to %llu: %zu, trial primes up to %llu: %zu (%.1fs)\n", (unsigned long long)X, nSV, (unsigned long long)sqY, nbp, (unsigned long long)tl, nsp, now() - t0);
    // units
    size_t capU = 1 << 16; U = malloc(capU * sizeof(unit)); nU = 0;
    for (size_t i = 0; i < nSV; i++) {
        if (nU + 2 >= capU) { capU *= 2; U = realloc(U, capU * sizeof(unit)); }
        U[nU].si = i; U[nU].lo = U[nU].hi = 0xffffffffu; nU++;
        u64 amax = isqrt64(Y / SV[i].s);
        // number of primes <= amax
        size_t lo = 0, hi = nbp; while (lo < hi) { size_t md = (lo + hi) / 2; if (bp[md] <= amax) lo = md + 1; else hi = md; }
        size_t cnt = lo;
        for (size_t a = 0; a < cnt; a += 1 << 18) {
            if (nU + 2 >= capU) { capU *= 2; U = realloc(U, capU * sizeof(unit)); }
            U[nU].si = i; U[nU].lo = a; U[nU].hi = (a + (1 << 18) < cnt) ? a + (1 << 18) : cnt; nU++;
        }
    }
    atomic_store(&nextU, 0);
    pthread_t th[64]; tres T[64]; memset(T, 0, sizeof T);
    for (int t = 0; t < NT; t++) pthread_create(&th[t], NULL, worker, &T[t]);
    size_t tot = 0; u64 tests = 0;
    for (int t = 0; t < NT; t++) { pthread_join(th[t], NULL); tot += T[t].nh; tests += T[t].tests; }
    hit *H = malloc((tot + 1) * sizeof(hit)); size_t k = 0;
    for (int t = 0; t < NT; t++) { memcpy(H + k, T[t].h, T[t].nh * sizeof(hit)); k += T[t].nh; free(T[t].h); }
    qsort(H, tot, sizeof(hit), cmphit);
    size_t nu = 0, dups = 0;
    for (size_t i = 0; i < tot; i++) { if (nu && H[nu - 1].n == H[i].n) { dups++; if (H[nu - 1].om != H[i].om) { fprintf(stderr, "omega mismatch at %llu\n", (unsigned long long)H[i].n); } continue; } H[nu++] = H[i]; }
    printf("tests %llu, raw hits %zu, duplicates %zu, distinct %zu (%.1fs)\n", (unsigned long long)tests, tot, dups, nu, now() - t0);
    FILE *f = fopen(argv[3], "w");
    for (size_t i = 0; i < nu; i++) fprintf(f, "%llu\n", (unsigned long long)H[i].n);
    fclose(f);
    // decade table
    size_t idx = 0; long omc[16] = {0};
    for (u64 p10 = 10, kk = 1; p10 <= X; kk++) {
        while (idx < nu && H[idx].n <= p10) { omc[H[idx].om < 15 ? H[idx].om : 15]++; idx++; }
        printf("C(10^%llu) = %zu  last=%llu  omega1..8:", (unsigned long long)kk, idx, idx ? (unsigned long long)H[idx - 1].n : 0ULL);
        for (int o = 1; o <= 8; o++) printf(" %ld", omc[o]);
        printf("\n");
        if (p10 > UINT64_MAX / 10) break;
        p10 *= 10;
    }
    if (idx < nu) printf("C(%llu) = %zu\n", (unsigned long long)X, nu);
    printf("done (%.1fs)\n", now() - t0);
    return 0;
}
