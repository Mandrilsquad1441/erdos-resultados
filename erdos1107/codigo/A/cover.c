// cover.c -- Erdos #1107: certify that every n in [L, X] is a sum of at most r+1 r-full numbers,
// and list exactly the exceptions below L.
//
// r-full: every prime dividing n divides it to power >= r. 1 is r-full.
// S_k = { sums of at most k r-full numbers } (0 = empty sum), as a bitset on [0, L).
//
// Phase 1: S_1 bits; S_2 by explicit pairs; S_{k+1} = S_k U (S_k + a), a r-full < L, by shifted ORs.
// Phase 2: exceptions in [1, L) = complement of S_{r+1}.
// Phase 3: for n in [L, X]: n is covered if n - c in S_r for some r-full c (one extra summand).
//          Blocks of 64*BW integers share the candidate list of c with  E-L < c <= A  (block [A,E)).
//          Bits of the bitset at or beyond L are zero (conservative: never yield false coverage).
// Fallback for an n not covered: all c with 0 <= n-c < L; then n - c1 - c2 in S_{r-1}.
//
// usage: ./cover r log2L X [threads]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

typedef uint64_t u64;
typedef unsigned __int128 u128;

static int R;
static u64 L, X;          // L = 2^log2L
static u64 NW;            // words in bitset (L/64) plus padding
static u64 *rf;           // r-full numbers <= max(X, L), sorted
static size_t nrf;
static int NT = 2;

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }

// ---------- r-full generation by DFS over primes ----------
static u64 *pr; static size_t npr;
static u64 *buf; static size_t nbuf, capbuf;
static void push(u64 v) { if (nbuf == capbuf) { capbuf = capbuf ? 2 * capbuf : 1 << 20; buf = realloc(buf, capbuf * sizeof(u64)); } buf[nbuf++] = v; }
static void dfs(size_t idx, u64 cur, u64 N) {
    push(cur);
    for (size_t i = idx; i < npr; i++) {
        u64 p = pr[i];
        u128 pe = 1; for (int k = 0; k < R; k++) pe *= p;
        if ((u128)cur * pe > N) break;
        while ((u128)cur * pe <= N) { dfs(i + 1, (u64)(cur * pe), N); pe *= p; }
    }
}
static int cmpu(const void *a, const void *b) { u64 x = *(const u64 *)a, y = *(const u64 *)b; return x < y ? -1 : x > y; }
static void gen_rfull(u64 N) {
    u64 lim = 1; while (1) { u128 t = 1; for (int k = 0; k < R; k++) t *= (lim + 1); if (t > N) break; lim++; }
    char *comp = calloc(lim + 2, 1);
    pr = malloc((lim + 2) * sizeof(u64)); npr = 0;
    for (u64 i = 2; i <= lim; i++) { if (!comp[i]) { pr[npr++] = i; for (u64 j = i * i; j <= lim; j += i) comp[j] = 1; } }
    free(comp);
    dfs(0, 1, N);
    qsort(buf, nbuf, sizeof(u64), cmpu);
    for (size_t i = 1; i < nbuf; i++) if (buf[i] == buf[i - 1]) { fprintf(stderr, "duplicate r-full %llu\n", (unsigned long long)buf[i]); exit(1); }
    rf = buf; nrf = nbuf;
}

// ---------- bitsets ----------
static inline int getbit(const u64 *S, u64 i) { return (S[i >> 6] >> (i & 63)) & 1; }
static inline void setbit(u64 *S, u64 i) { S[i >> 6] |= 1ULL << (i & 63); }
static u64 *newbs(void) { u64 *p = calloc(NW, sizeof(u64)); if (!p) { fprintf(stderr, "alloc fail\n"); exit(1); } return p; }

static size_t nsmall; // number of r-full < L
typedef struct { const u64 *src; u64 *dst; int tid; } layerjob;
#define CH (1u << 15)
static void *layer_thread(void *arg) {
    layerjob *J = arg; const u64 *src = J->src; u64 *dst = J->dst;
    u64 Lw = L >> 6;
    for (u64 w0 = (u64)J->tid * CH; w0 < Lw; w0 += (u64)NT * CH) {
        u64 w1 = w0 + CH; if (w1 > Lw) w1 = Lw;
        for (size_t ia = 0; ia < nsmall; ia++) {
            u64 a = rf[ia];
            u64 q = a >> 6; unsigned s = a & 63;
            if (q >= w1) break;          // rf sorted ascending
            u64 ws = w0 > q ? w0 : q;
            if (s == 0) {
                for (u64 w = ws; w < w1; w++) dst[w] |= src[w - q];
            } else {
                u64 w = ws;
                if (w == q) { dst[w] |= src[0] << s; w++; }
                for (; w < w1; w++) dst[w] |= (src[w - q] << s) | (src[w - q - 1] >> (64 - s));
            }
        }
    }
    return NULL;
}
static void layer(const u64 *src, u64 *dst) {
    memcpy(dst, src, NW * sizeof(u64));
    pthread_t th[16]; layerjob J[16];
    for (int t = 0; t < NT; t++) { J[t].src = src; J[t].dst = dst; J[t].tid = t; pthread_create(&th[t], NULL, layer_thread, &J[t]); }
    for (int t = 0; t < NT; t++) pthread_join(th[t], NULL);
    for (u64 w = L >> 6; w < NW; w++) dst[w] = 0;
}
static u64 popc(const u64 *S, u64 upto) { // set bits in [0, upto)
    u64 c = 0, w;
    for (w = 0; w < (upto >> 6); w++) c += __builtin_popcountll(S[w]);
    for (u64 i = w << 6; i < upto; i++) c += getbit(S, i);
    return c;
}

// ---------- phase 3 ----------
static u64 *S_r, *S_rm1;   // S_r and S_{r-1}
#define BW 1024            // words per block
#define MAXC 8192
typedef struct { u64 lo, hi; int tid; u64 nblocks, nfallback1, nfallback2, unresolved; u64 maxcand, mincand, sumtries; u64 *unres; size_t nunres; u64 *fb2; size_t nfb2; } covjob;

static inline u64 get64(const u64 *S, u64 off) {
    u64 w = off >> 6; unsigned sh = off & 63;
    return sh ? (S[w] >> sh) | (S[w + 1] << (64 - sh)) : S[w];
}
static size_t idx_le(u64 v) { size_t lo = 0, hi = nrf; while (hi - lo > 1) { size_t m = (lo + hi) / 2; if (rf[m] <= v) lo = m; else hi = m; } return lo; }

static int fallback(u64 n, covjob *J) {
    // 1: all r-full c <= n with n - c < L
    for (size_t i = idx_le(n);; i--) { u64 c = rf[i]; if (n - c >= L) break; if (getbit(S_r, n - c)) { J->nfallback1++; return 1; } if (i == 0) break; }
    // 2: n = c1 + c2 + s with c2 <= c1, s in S_{r-1}, 0 <= s < L
    for (size_t i1 = idx_le(n);; i1--) {
        u64 c1 = rf[i1];
        if (2 * c1 + L <= n) break;            // then s = n-c1-c2 >= n-2c1 >= L for all c2 <= c1
        u64 m = n - c1;
        u64 top = m < c1 ? m : c1;
        for (size_t i2 = idx_le(top);; i2--) { u64 c2 = rf[i2]; if (m - c2 >= L) break; if (getbit(S_rm1, m - c2)) { J->nfallback2++; if (J->nfb2 < 100000) J->fb2[J->nfb2++] = n; return 1; } if (i2 == 0) break; }
        if (i1 == 0) break;
    }
    return 0;
}

static void *cover_thread(void *arg) {
    covjob *J = arg;
    u64 *cand = malloc(MAXC * sizeof(u64)); u64 pending[BW];
    J->mincand = ~0ULL;
    for (u64 A = J->lo; A < J->hi; A += 64ULL * BW) {
        u64 E = A + 64ULL * BW;
        size_t nc = 0;
        size_t i = idx_le(A);
        while (1) { u64 c = rf[i]; if (c + L <= E) break; cand[nc++] = c; if (nc == MAXC || i == 0) break; i--; }
        if (nc > J->maxcand) J->maxcand = nc;
        if (nc < J->mincand) J->mincand = nc;
        u64 nwords = BW; if (E > J->hi) nwords = (J->hi - A + 63) >> 6;
        int anyfail = 0;
        for (u64 wi = 0; wi < nwords; wi++) {
            u64 base = A + 64 * wi;
            u64 u = ~0ULL;
            size_t j;
            for (j = 0; j < nc; j++) { u &= ~get64(S_r, base - cand[j]); if (!u) break; }
            J->sumtries += (j < nc ? j + 1 : nc);
            pending[wi] = u; if (u) anyfail = 1;
        }
        if (anyfail) {
            for (u64 wi = 0; wi < nwords; wi++) {
                u64 u = pending[wi];
                while (u) {
                    int b = __builtin_ctzll(u); u &= u - 1;
                    u64 n = A + 64 * wi + b;
                    if (n >= J->hi) continue;
                    if (!fallback(n, J)) { J->unresolved++; if (J->nunres < 100000) J->unres[J->nunres++] = n; }
                }
            }
        }
        J->nblocks++;
    }
    free(cand);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s r log2L X [threads]\n", argv[0]); return 1; }
    R = atoi(argv[1]); int lg = atoi(argv[2]); X = strtoull(argv[3], 0, 10); if (argc > 4) NT = atoi(argv[4]);
    if (R < 3) { fprintf(stderr, "r>=3 required\n"); return 1; }
    L = 1ULL << lg; NW = (L >> 6) + 8;
    double t0 = now();
    u64 N = X > L ? X : L;
    gen_rfull(N);
    nsmall = 0; while (nsmall < nrf && rf[nsmall] < L) nsmall++;
    printf("r=%d L=2^%d=%llu X=%llu threads=%d\n", R, lg, (unsigned long long)L, (unsigned long long)X, NT);
    printf("r-full <= %llu: %zu ; < L: %zu ; largest <= N: %llu\n", (unsigned long long)N, nrf, nsmall, (unsigned long long)rf[nrf - 1]);
    u64 *S1 = newbs();
    for (size_t i = 0; i < nsmall; i++) setbit(S1, rf[i]);
    setbit(S1, 0);
    u64 *S2 = newbs();
    memcpy(S2, S1, NW * sizeof(u64));
    for (size_t i = 0; i < nsmall; i++) for (size_t j = i; j < nsmall; j++) { u64 s = rf[i] + rf[j]; if (s >= L) break; setbit(S2, s); }
    free(S1);
    printf("S_2 built (%.1fs)\n", now() - t0); fflush(stdout);
    // build S_3 .. S_{r+1}; keep S_{r-1}, S_r, S_{r+1}
    u64 *S[20] = {0}; S[2] = S2;
    for (int k = 3; k <= R + 1; k++) {
        S[k] = newbs();
        layer(S[k - 1], S[k]);
        printf("S_%d built (%.1fs)\n", k, now() - t0); fflush(stdout);
        if (k - 2 >= 2 && k - 2 < R - 1) { free(S[k - 2]); S[k - 2] = NULL; }
    }
    S_rm1 = S[R - 1]; S_r = S[R]; u64 *cur = S[R + 1];
    u64 checkpts[] = {10000000ULL, 100000000ULL, 1000000000ULL, L - 1};
    for (int ci = 0; ci < 4; ci++) {
        u64 cp = checkpts[ci]; if (cp >= L) continue;
        printf("count of n in [1,%llu] in S_%d,S_%d,S_%d: %llu %llu %llu\n", (unsigned long long)cp, R - 1, R, R + 1,
               (unsigned long long)(popc(S_rm1, cp + 1) - 1), (unsigned long long)(popc(S_r, cp + 1) - 1), (unsigned long long)(popc(cur, cp + 1) - 1));
    }
    char fn[256]; snprintf(fn, sizeof fn, "exc_r%d_L%d.txt", R, lg);
    FILE *f = fopen(fn, "w");
    u64 nexc = 0, lastexc = 0;
    for (u64 n = 1; n < L; n++) if (!getbit(cur, n)) { fprintf(f, "%llu\n", (unsigned long long)n); nexc++; lastexc = n; }
    fclose(f);
    printf("exceptions in [1,%llu]: %llu, largest %llu -> %s (%.1fs)\n", (unsigned long long)(L - 1), (unsigned long long)nexc, (unsigned long long)lastexc, fn, now() - t0);
    fflush(stdout);
    free(cur);
    if (X < L) return 0;
    u64 lo = L, hi = X + 1;
    u64 span = hi - lo; u64 blk = 64ULL * BW;
    u64 nb = (span + blk - 1) / blk;
    pthread_t th[16]; covjob J[16];
    for (int t = 0; t < NT; t++) {
        memset(&J[t], 0, sizeof J[t]);
        u64 b0 = nb * t / NT, b1 = nb * (t + 1) / NT;
        J[t].lo = lo + b0 * blk; J[t].hi = lo + b1 * blk; if (J[t].hi > hi) J[t].hi = hi;
        J[t].tid = t; J[t].unres = malloc(100000 * sizeof(u64)); J[t].fb2 = malloc(100000 * sizeof(u64));
        pthread_create(&th[t], NULL, cover_thread, &J[t]);
    }
    u64 tot_unres = 0, fb1 = 0, fb2 = 0, mx = 0, mn = ~0ULL, tries = 0, blocks = 0;
    for (int t = 0; t < NT; t++) {
        pthread_join(th[t], NULL);
        tot_unres += J[t].unresolved; fb1 += J[t].nfallback1; fb2 += J[t].nfallback2; tries += J[t].sumtries; blocks += J[t].nblocks;
        if (J[t].maxcand > mx) mx = J[t].maxcand;
        if (J[t].mincand < mn) mn = J[t].mincand;
    }
    printf("cover [%llu, %llu]: blocks=%llu, min/max candidates per block %llu/%llu, avg tries per word %.3f\n",
           (unsigned long long)lo, (unsigned long long)X, (unsigned long long)blocks, (unsigned long long)mn, (unsigned long long)mx, (double)tries / ((double)span / 64));
    printf("fallback1 (other c) resolved %llu, fallback2 (two big summands) resolved %llu, UNRESOLVED %llu (%.1fs)\n",
           (unsigned long long)fb1, (unsigned long long)fb2, (unsigned long long)tot_unres, now() - t0);
    for (int t = 0; t < NT; t++) for (size_t i = 0; i < J[t].nunres && i < 50; i++) printf("unresolved n=%llu\n", (unsigned long long)J[t].unres[i]);
    { char fb[256]; snprintf(fb, sizeof fb, "fallback2_r%d_L%d.txt", R, lg); FILE *g = fopen(fb, "w");
      for (int t = 0; t < NT; t++) for (size_t i = 0; i < J[t].nfb2; i++) fprintf(g, "%llu\n", (unsigned long long)J[t].fb2[i]);
      fclose(g); printf("n resolved only by fallback2 written to %s\n", fb); }
    if (tot_unres == 0) printf("RESULT: every n in [%llu, %llu] is a sum of at most %d %d-full numbers\n", (unsigned long long)lo, (unsigned long long)X, R + 1, R);
    return 0;
}
