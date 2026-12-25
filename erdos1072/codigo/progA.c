/* Program A (Erdos #1072): f(p) = min{n>=1 : n! = -1 mod p} via the half-scan
   (Wilson reflection):  scan k = 1..m, m=(p-1)/2, computing k! mod p.
   - first k <= m with k! = -1            -> f(p) = k
   - else K = max even k < m with k! = +1  -> f(p) = p-1-K   (K=0 if none -> f = p-1)
   Arithmetic: 32-bit Montgomery (R = 2^32), L lanes (independent primes) in lockstep blocks.
   Output: one line "p f" per prime p in (lo, hi], in increasing order.
   Usage: progA lo hi  (primes via segmented sieve of Eratosthenes) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <arm_neon.h>

#define L 32
#define B 512   /* block length, even */

typedef struct { uint32_t p, pinv, r1, rm1, x, kM; uint64_t k, m, K; int active; } lane_t;

static inline uint32_t mont(uint32_t a, uint32_t b, uint32_t p, uint32_t pinv) {
  uint64_t t = (uint64_t)a * b;
  uint32_t mm = (uint32_t)t * pinv;
  uint64_t u = (t + (uint64_t)mm * p) >> 32;
  return (uint32_t)(u >= p ? u - p : u);
}

static uint32_t neg_inv32(uint32_t p) { /* -p^{-1} mod 2^32 */
  uint32_t inv = p; /* p*p = 1 mod 8 */
  for (int i = 0; i < 5; i++) inv *= 2 - p * inv;
  return (uint32_t)(0u - inv);
}

/* primes in (lo, hi] */
static uint32_t *primes_in(uint64_t lo, uint64_t hi, size_t *cnt) {
  uint64_t r = (uint64_t)sqrt((double)hi) + 2;
  char *small = calloc(r + 1, 1);
  for (uint64_t i = 2; i * i <= r; i++) if (!small[i]) for (uint64_t j = i * i; j <= r; j += i) small[j] = 1;
  uint64_t n = hi - lo;
  char *seg = calloc(n + 1, 1); /* seg[i] <-> lo+1+i */
  for (uint64_t q = 2; q <= r; q++) if (!small[q]) {
    if (q * q > hi) break;
    uint64_t s = ((lo + 1 + q - 1) / q) * q; if (s < q * q) s = q * q;
    for (uint64_t j = s; j <= hi; j += q) seg[j - lo - 1] = 1;
  }
  size_t c = 0; uint32_t *P = malloc(sizeof(uint32_t) * (n / 2 + 16));
  for (uint64_t i = 0; i < n; i++) { uint64_t v = lo + 1 + i; if (v >= 2 && !seg[i]) P[c++] = (uint32_t)v; }
  free(small); free(seg); *cnt = c; return P;
}

static void init_lane(lane_t *ln, uint32_t p) {
  ln->p = p; ln->pinv = neg_inv32(p);
  ln->r1 = (uint32_t)(((uint64_t)1 << 32) % p);
  ln->rm1 = p - ln->r1;
  ln->x = ln->r1; ln->kM = 0; ln->k = 0; ln->m = (p - 1) / 2; ln->K = 0; ln->active = 1;
}

/* scalar replay of up to 'steps' steps from the lane's current state; returns 1 if finished */
static int replay(lane_t *ln, uint64_t steps, uint64_t *fout) {
  for (uint64_t j = 0; j < steps; j++) {
    if (ln->k >= ln->m) { *fout = ln->p - 1 - ln->K; return 1; }
    ln->kM += ln->r1; if (ln->kM >= ln->p) ln->kM -= ln->p;
    ln->k++;
    ln->x = mont(ln->x, ln->kM, ln->p, ln->pinv);
    if (ln->x == ln->rm1) { *fout = ln->k; return 1; }
    if (!(ln->k & 1) && ln->x == ln->r1) ln->K = ln->k;
  }
  if (ln->k >= ln->m) { *fout = ln->p - 1 - ln->K; return 1; }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: fA lo hi\n"); return 1; }
  uint64_t lo = strtoull(argv[1], 0, 10), hi = strtoull(argv[2], 0, 10);
  size_t np; uint32_t *P = primes_in(lo, hi, &np);
  uint64_t *F = malloc(sizeof(uint64_t) * (np + 1));
  size_t next = 0, done = 0;
  /* small primes p < 5 handled directly */
  lane_t ln[L];
  int slot_idx[L];
  for (int i = 0; i < L; i++) ln[i].active = 0;
  while (done < np) {
    /* fill lanes */
    for (int i = 0; i < L; i++) if (!ln[i].active && next < np) {
      uint32_t p = P[next];
      if (p < 5) { F[next] = (p == 2) ? 1 : 2; next++; done++; i--; continue; }
      init_lane(&ln[i], p); slot_idx[i] = (int)next; next++;
    }
    int any = 0; for (int i = 0; i < L; i++) any |= ln[i].active; if (!any) continue;
    /* save state */
    uint32_t x[L], kM[L], p[L], pinv[L], r1[L], rm1[L], hit[L];
    for (int i = 0; i < L; i++) {
      if (ln[i].active) { x[i] = ln[i].x; kM[i] = ln[i].kM; p[i] = ln[i].p; pinv[i] = ln[i].pinv; r1[i] = ln[i].r1; rm1[i] = ln[i].rm1; }
      else { x[i] = 1; kM[i] = 0; p[i] = 3; pinv[i] = neg_inv32(3); r1[i] = 1; rm1[i] = 2; }
      hit[i] = 0;
    }
    /* B steps in lockstep (NEON, 4 vectors of 4 lanes); lane k values are all even at block start */
    {
      uint32x4_t X[8], KM[8], PP[8], PI[8], R1[8], RM1[8], H[8];
      for (int v = 0; v < 8; v++) {
        X[v] = vld1q_u32(x + 4*v); KM[v] = vld1q_u32(kM + 4*v); PP[v] = vld1q_u32(p + 4*v);
        PI[v] = vld1q_u32(pinv + 4*v); R1[v] = vld1q_u32(r1 + 4*v); RM1[v] = vld1q_u32(rm1 + 4*v);
        H[v] = vdupq_n_u32(0);
      }
#define STEP(v) { \
        uint32x4_t km = vaddq_u32(KM[v], R1[v]); km = vminq_u32(km, vsubq_u32(km, PP[v])); KM[v] = km; \
        uint64x2_t tl = vmull_u32(vget_low_u32(X[v]), vget_low_u32(km)); \
        uint64x2_t th = vmull_high_u32(X[v], km); \
        uint32x4_t lo = vuzp1q_u32(vreinterpretq_u32_u64(tl), vreinterpretq_u32_u64(th)); \
        uint32x4_t mm = vmulq_u32(lo, PI[v]); \
        tl = vmlal_u32(tl, vget_low_u32(mm), vget_low_u32(PP[v])); \
        th = vmlal_high_u32(th, mm, PP[v]); \
        uint32x4_t u = vuzp2q_u32(vreinterpretq_u32_u64(tl), vreinterpretq_u32_u64(th)); \
        X[v] = vminq_u32(u, vsubq_u32(u, PP[v])); }
      for (int j = 0; j < B; j += 2) {
        STEP(0) STEP(1) STEP(2) STEP(3) STEP(4) STEP(5) STEP(6) STEP(7)
        for (int v = 0; v < 8; v++) H[v] = vorrq_u32(H[v], vceqq_u32(X[v], RM1[v]));
        STEP(0) STEP(1) STEP(2) STEP(3) STEP(4) STEP(5) STEP(6) STEP(7)
        for (int v = 0; v < 8; v++) H[v] = vorrq_u32(H[v], vorrq_u32(vceqq_u32(X[v], RM1[v]), vceqq_u32(X[v], R1[v])));
      }
      for (int v = 0; v < 8; v++) { vst1q_u32(x + 4*v, X[v]); vst1q_u32(kM + 4*v, KM[v]); vst1q_u32(hit + 4*v, H[v]); }
    }
    for (int i = 0; i < L; i++) if (ln[i].active) {
      if (hit[i] || ln[i].k + B >= ln[i].m) { /* exact scalar replay of this block */
        uint64_t f;
        if (replay(&ln[i], B, &f)) { F[slot_idx[i]] = f; ln[i].active = 0; done++; }
      } else { ln[i].x = x[i]; ln[i].kM = kM[i]; ln[i].k += B; }
    }
  }
  for (size_t i = 0; i < np; i++) printf("%u %llu\n", P[i], (unsigned long long)F[i]);
  return 0;
}
