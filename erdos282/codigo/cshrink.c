/* cshrink.c -- Implementation 2: composite shrinking-modulus tracker for the
 * odd greedy algorithm on A/b (b odd, gcd(A,b)=1, A/b < 2/3).  Written
 * separately from ptrack.c; uses NO modular inverses, only exact divisions:
 *   keep y = b_t mod K;  step:  r = y mod 2a  (needs 2a | K)
 *        c = a - r or 3a - r;  u = y mod a*c (needs a*c | K)
 *        g = gcd(c, (u(u+c)/a) mod c);   d = a*g  (needs d | K)
 *        y <- (y (y+c) mod K) / d ;  K <- K / d ;  a <- c/g
 * Tier A: K0 < 2^62 (128-bit products).  Tier B: K0 < 2^110, products mod K
 * by 16-bit Horner chunks in unsigned __int128.  If a tier lacks a needed
 * divisor it fails (never guesses); b is then written to the hard list for
 * the arbitrary-precision Python certifier cert_big.py.
 * Usage: cshrink A BLO BHI hardfile [-v]
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
#define MAXT_FIRST 4096

static u64 gcd64(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

static u128 K0A, K0B;

static u128 mulmodB(u128 y, u128 w, u128 K) { /* y,w < K < 2^110 */
  u128 acc = 0;
  for (int s = 112; s >= 0; s -= 16) {
    u64 chunk = (u64)((w >> s) & 0xFFFF);
    acc = ((acc << 16) + y * chunk) % K;
  }
  return acc;
}

#define MAXT 100000
static int seq[MAXT];

/* tier: 0 = A (64-bit), 1 = B (110-bit). returns terms or -1 */
static int track(int A, u64 b, int tier, int *len) {
  u128 K = tier ? K0B : K0A;
  u128 y = (u128)b % K;
  u64 a = A; int terms = 0, L = 0;
  while (1) {
    if (L >= MAXT) return -1;
    seq[L++] = (int)a;
    if (a == 1) { terms++; break; }
    if (a > (1u << 20)) return -1;
    if (K % (2 * a)) return -1;
    u64 r = (u64)(y % (2 * a));
    if (!(r & 1) || r == a) { fprintf(stderr, "invariant violated b=%llu\n", (unsigned long long)b); exit(3); }
    u64 c = r < a ? a - r : 3 * a - r;
    u64 ac = a * c;
    if (K % ac) return -1;
    u64 u = (u64)(y % ac);
    u128 w = ((u128)u * (u + c)) % ac;
    if (w % a) { fprintf(stderr, "a does not divide b(b+c) b=%llu\n", (unsigned long long)b); exit(3); }
    u64 s = (u64)((w / a) % c);
    u64 g = gcd64(c, s);
    u64 d = a * g;
    if (K % d) return -1;
    u128 z;
    if (tier == 0) z = (y * (y + c)) % K;   /* y < 2^62 */
    else z = mulmodB(y, (y + c) % K, K);
    if (z % d) { fprintf(stderr, "d does not divide b(b+c) b=%llu\n", (unsigned long long)b); exit(3); }
    y = z / d; K = K / d;
    a = c / g; terms++;
  }
  *len = L;
  return terms;
}

static u128 pw(u64 p, int e) { u128 r = 1; while (e--) r *= p; return r; }


/* order-independent checksum of all (b, numerator sequence) pairs: sum over b of hseq(b, seq) mod 2^64 */
static inline unsigned long long hseq(unsigned long long b, const int *s, int n) {
  unsigned long long h = b * 0x9E3779B97F4A7C15ULL;
  for (int i = 0; i < n; i++) { h = (h ^ (unsigned long long)s[i]) * 0x100000001B3ULL; h ^= h >> 29; }
  return h;
}

int main(int argc, char **argv) {
  if (argc < 5) { fprintf(stderr, "usage: cshrink A BLO BHI hardfile [-v]\n"); return 1; }
  int A = atoi(argv[1]);
  u64 blo = strtoull(argv[2], 0, 10), bhi = strtoull(argv[3], 0, 10);
  FILE *hf = fopen(argv[4], "w");
  int verbose = argc > 5 && !strcmp(argv[5], "-v");
  /* Tier A modulus: 2^14 3^7 5^3 7^3 11 13 17 19 23  (~2^60.5) */
  K0A = pw(2,14)*pw(3,7)*pw(5,3)*pw(7,3)*11*13*17*19*23;
  /* Tier B modulus: 2^22 3^8 5^4 7^3 11^2 13^2 17 19 23 29 31 37 41 43  (~2^105.4) */
  K0B = pw(2,22)*pw(3,8)*pw(5,4)*pw(7,3)*pw(11,2)*pw(13,2)*17*19*23*29*31*37*41*43;
  if (K0A >= ((u128)1 << 62) || K0B >= ((u128)1 << 110)) { fprintf(stderr, "modulus too big\n"); return 1; }
  if (blo % 2 == 0) blo++;
  if (3 * (u64)A >= 2 * blo) { fprintf(stderr, "need 3A < 2 BLO\n"); return 1; }
  static long long hist[MAXT + 1];
  long long cnt = 0, nB = 0, nhard = 0; int best = 0;
  unsigned long long cks = 0;
  static unsigned long long firstb[MAXT_FIRST]; unsigned long long maxnum = 0, maxnum_b = 0;
  for (u64 b = blo; b <= bhi; b += 2) {
    if (gcd64(b, A) != 1) continue;
    cnt++;
    int len, t = track(A, b, 0, &len);
    if (t < 0) { nB++; t = track(A, b, 1, &len); }
    if (t < 0) { nhard++; fprintf(hf, "%llu\n", (unsigned long long)b); continue; }
    hist[t]++;
    cks += hseq(b, seq, len);
    if (t < MAXT_FIRST && firstb[t] == 0) firstb[t] = b;
    for (int i = 0; i < len; i++) if ((unsigned long long)seq[i] > maxnum) { maxnum = seq[i]; maxnum_b = b; }
    if (verbose) {
      printf("%llu %d ", (unsigned long long)b, t);
      for (int i = 0; i < len; i++) printf(i ? ",%d" : "%d", seq[i]);
      printf("\n");
    }
    if (t > best) {
      best = t;
      printf("RECORD b=%llu terms=%d nums=", (unsigned long long)b, t);
      for (int i = 0; i < len; i++) printf(i ? ",%d" : "%d", seq[i]);
      printf("\n"); fflush(stdout);
    }
  }
  for (int t = 0; t < MAXT_FIRST; t++) if (firstb[t]) printf("FIRST %d %llu\n", t, firstb[t]);
  printf("MAXNUM %llu %llu\n", maxnum, maxnum_b);
  printf("CHECKSUM %llu\n", cks);
  printf("HIST");
  for (int t = 0; t <= MAXT; t++) if (hist[t]) printf(" %d:%lld", t, hist[t]);
  printf("\nSUMMARY A=%d blo=%llu bhi=%llu count=%lld tierB=%lld hard=%lld maxterms_certified=%d\n",
         A, (unsigned long long)blo, (unsigned long long)bhi, cnt, nB, nhard, best);
  fclose(hf);
  return 0;
}
