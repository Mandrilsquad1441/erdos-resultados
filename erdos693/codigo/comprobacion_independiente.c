/* m693.c -- independent recomputation of a_k(n), s_k(n) for Erdos #693 (own code).
 *
 * C_n = { m >= 1 : m has a divisor d with n < d < 2n }.  B_{n,k} = C_n ∩ [n, n^k].
 * a_k(n) = largest difference of consecutive elements of B_{n,k}; s_k(n) = smaller element of the
 * first pair attaining it.
 *
 * usage: m693 K N MLO MHI LOGS out.bin
 *   Works only on the integers m in [MLO, MHI].  For every n in [nstart, N] (nstart = least n >= 2
 *   with n^K >= MLO) it writes 4 u64: first and last element of C_n ∩ [MLO, min(MHI, n^K)]
 *   (0 if none), the largest difference g of consecutive elements inside that piece, and the
 *   smaller element of the first pair with difference g (0 if g = 0).  Pieces are merged by merge.py.
 *
 * Method: the range is cut into blocks of at most 2^LOGS integers (growing from 4096 at the start).  In a block, for n = nlo, nlo+1, ..., N the
 * array cnt[] holds the number of divisors of each m in the window (n, 2n); going to n+1 removes
 * d = n+1 and adds d = 2n and d = 2n+1.  A bitmap of cnt>0 and a histogram of the differences between
 * consecutive members of the block give the largest difference in the block in O(1) per n.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned long long u64;
typedef long long i64;

static u64 K, N, S, NWORDS;
static uint16_t *cnt;
static u64 *bits;
static uint32_t *hist;
static u64 hmax;
static i64 bfirst, blast;          /* block positions of first/last member, -1 if none */
static u64 BL;                     /* current block length */

static void die(const char *m) { fprintf(stderr, "m693: %s\n", m); exit(3); }

static u64 kpow(u64 n) { u64 r = 1; for (u64 i = 0; i < K; i++) { if (r > (~0ULL) / n) return ~0ULL; r *= n; } return r; }

static inline i64 prev_set(u64 p) {          /* largest q < p with bit q set */
    if (p == 0) return -1;
    u64 q = p - 1, w = q >> 6;
    u64 x = bits[w] & ((q & 63) == 63 ? ~0ULL : ((2ULL << (q & 63)) - 1));
    for (;;) {
        if (x) return (i64)(w * 64 + 63 - __builtin_clzll(x));
        if (w == 0) return -1;
        x = bits[--w];
    }
}
static inline i64 next_set(u64 p, u64 lim) { /* smallest r > p with bit r set and r < lim */
    u64 r = p + 1;
    if (r >= lim) return -1;
    u64 w = r >> 6;
    u64 x = bits[w] & (~0ULL << (r & 63));
    for (;;) {
        if (x) { i64 v = (i64)(w * 64 + __builtin_ctzll(x)); return v < (i64)lim ? v : -1; }
        if (++w >= NWORDS) return -1;
        x = bits[w];
    }
}
static inline void hadd(u64 len) { if (len > BL) die("gap"); hist[len]++; if (len > hmax) hmax = len; }
static inline void hdel(u64 len) { if (!hist[len]) die("hist underflow"); hist[len]--; }

static inline void member_on(u64 p) {
    i64 q = prev_set(p), r = next_set(p, BL);
    if (q >= 0 && r >= 0) { hdel((u64)(r - q)); hadd(p - (u64)q); hadd((u64)r - p); }
    else if (q >= 0) { hadd(p - (u64)q); blast = (i64)p; }
    else if (r >= 0) { hadd((u64)r - p); bfirst = (i64)p; }
    else { bfirst = blast = (i64)p; }
    bits[p >> 6] |= 1ULL << (p & 63);
}
static inline void member_off(u64 p) {
    bits[p >> 6] &= ~(1ULL << (p & 63));
    i64 q = prev_set(p), r = next_set(p, BL);
    if (q >= 0 && r >= 0) { hdel(p - (u64)q); hdel((u64)r - p); hadd((u64)(r - q)); }
    else if (q >= 0) { hdel(p - (u64)q); blast = q; }
    else if (r >= 0) { hdel((u64)r - p); bfirst = r; }
    else { bfirst = blast = -1; }
}
static inline u64 first_mult(u64 B0, u64 d) { u64 m = (B0 + d - 1) / d * d; return m < d ? d : m; }

/* Walk the members at positions [0, lim) in increasing order, continuing a sequence whose previous member
 * is at relative position *last (if *have; it may be negative, i.e. in an earlier block).  Every difference
 * strictly larger than *best updates *best and *pos (smaller member, relative).  *first = first member in
 * [0, lim) or -1; *last = last member seen.  Words are skipped unless they may hold a larger difference. */
static void scan_gaps(u64 lim, int *have, i64 *last, u64 *best, i64 *pos, i64 *first) {
    u64 nw = (lim + 63) >> 6;
    *first = -1;
    for (u64 w = 0; w < nw; w++) {
        u64 x = bits[w];
        if (w == nw - 1 && (lim & 63)) x &= (1ULL << (lim & 63)) - 1;
        if (!x) continue;
        int blo = __builtin_ctzll(x), bhi = 63 - __builtin_clzll(x);
        i64 lo = (i64)(w * 64) + blo, hi = (i64)(w * 64) + bhi;
        if (*have) { if ((u64)(lo - *last) > *best) { *best = (u64)(lo - *last); *pos = *last; } }
        else *have = 1;
        if (*first < 0) *first = lo;
        if (bhi > blo && *best < 63) {
            u64 R = *best, z = ~x & ((1ULL << bhi) - 1) & ~((2ULL << blo) - 1);
            int hit;
            if (R == 0) hit = 1;
            else { u64 r = z, sft = 1; while (2 * sft <= R) { r &= r >> sft; sft *= 2; } if (R > sft) r &= r >> (R - sft); hit = r != 0; }
            if (hit) {
                u64 y = x & (x - 1); i64 prev = lo;
                while (y) { i64 q = (i64)(w * 64) + __builtin_ctzll(y); y &= y - 1;
                    if ((u64)(q - prev) > *best) { *best = (u64)(q - prev); *pos = prev; }
                    prev = q; }
            }
        }
        *last = hi;
    }
}

int main(int argc, char **argv) {
    if (argc < 7) { fprintf(stderr, "usage: m693 K N MLO MHI LOGS out.bin\n"); return 1; }
    K = strtoull(argv[1], 0, 10); N = strtoull(argv[2], 0, 10);
    u64 MLO = strtoull(argv[3], 0, 10), MHI = strtoull(argv[4], 0, 10);
    S = 1ULL << atoi(argv[5]); NWORDS = S >> 6;
    if (MLO < 1 || MHI < MLO || K < 2 || N < 2) die("args");
    cnt = malloc(S * sizeof(uint16_t)); bits = malloc(NWORDS * 8); hist = malloc((S + 1) * sizeof(uint32_t));
    u64 nstart = 2; while (kpow(nstart) < MLO) nstart++;
    if (nstart > N) die("empty range");
    u64 cntn = N - nstart + 1;
    u64 *wf = calloc(cntn, 8), *wl = calloc(cntn, 8), *wg = calloc(cntn, 8), *wp = calloc(cntn, 8);
    u64 nlo = nstart;
    for (u64 B0 = MLO; B0 <= MHI; B0 += BL) {
        /* blocks grow geometrically at first: positions far above n^K would be updated for nothing */
        BL = B0 < 4096 ? 4096 : B0;
        if (BL > S) BL = S;
        if (MHI - B0 + 1 < BL) BL = MHI - B0 + 1;
        u64 B1 = B0 + BL - 1;
        while (nlo <= N && kpow(nlo) < B0) nlo++;
        if (nlo > N) break;
        /* initial counts for n = nlo: d in [nlo+1, 2nlo-1] */
        memset(cnt, 0, BL * sizeof(uint16_t)); memset(bits, 0, NWORDS * 8);
        for (u64 d = nlo + 1; d <= 2 * nlo - 1; d++)
            for (u64 m = first_mult(B0, d); m <= B1; m += d) { u64 p = m - B0; if (cnt[p] == 65535) die("cnt"); cnt[p]++; }
        memset(hist, 0, (BL + 1) * sizeof(uint32_t)); hmax = 0; bfirst = blast = -1;
        { i64 last = -1;
          for (u64 p = 0; p < BL; p++) if (cnt[p]) { bits[p >> 6] |= 1ULL << (p & 63); if (last >= 0) hadd(p - (u64)last); else bfirst = (i64)p; last = (i64)p; }
          blast = last; }
        for (u64 n = nlo; ; n++) {
            u64 top = kpow(n);
            u64 i = n - nstart;
            int have = wf[i] != 0;
            i64 last = have ? (i64)wl[i] - (i64)B0 : 0, pos = (have && wg[i]) ? (i64)wp[i] - (i64)B0 : 0, first;
            u64 best = wg[i];
            int scan = 0; u64 lim = BL;
            if (top >= B1) {                    /* whole block counts: use the histogram */
                while (hmax > 0 && !hist[hmax]) hmax--;
                if (bfirst >= 0) {
                    u64 g = blast > bfirst ? hmax : 0;
                    if (have) { u64 cross = (u64)(bfirst - last); if (g > best || cross > best) scan = 1; }
                    else if (g > 0) scan = 1;
                    if (!scan) { if (!have) wf[i] = B0 + (u64)bfirst; wl[i] = B0 + (u64)blast; }
                }
            } else { scan = 1; lim = top - B0 + 1; }
            if (scan) {
                scan_gaps(lim, &have, &last, &best, &pos, &first);
                if (first >= 0) {
                    if (!wf[i]) wf[i] = B0 + (u64)first;
                    wl[i] = (u64)((i64)B0 + last); wg[i] = best;
                    if (best) wp[i] = (u64)((i64)B0 + pos);
                }
            }
            if (n == N) break;
            /* n -> n+1 */
            { u64 d = n + 1; for (u64 m = first_mult(B0, d); m <= B1; m += d) { u64 p = m - B0; if (!cnt[p]) die("cnt underflow"); if (--cnt[p] == 0) member_off(p); } }
            for (u64 d = 2 * n; d <= 2 * n + 1; d++)
                for (u64 m = first_mult(B0, d); m <= B1; m += d) { u64 p = m - B0; if (cnt[p] == 65535) die("cnt"); if (cnt[p]++ == 0) member_on(p); }
        }
        if (B1 >= MHI) break;
    }
    FILE *o = fopen(argv[6], "wb"); if (!o) die("open");
    fwrite(&nstart, 8, 1, o); fwrite(&N, 8, 1, o);
    for (u64 i = 0; i < cntn; i++) { u64 r[4] = {wf[i], wl[i], wg[i], wp[i]}; fwrite(r, 8, 4, o); }
    fclose(o);
    return 0;
}
