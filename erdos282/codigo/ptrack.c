/* ptrack.c -- Implementation 1: per-prime p-adic tracker for the odd greedy
 * algorithm applied to A/b (A fixed small numerator, b odd, gcd(A,b)=1).
 *
 * For each tracked prime p we keep x_p = b_t mod p^{prec_p} (stored as a
 * residue mod Q_p = p^{E_p} < 2^62, of which only the low prec_p p-adic digits
 * are meaningful).  One step of the unconstrained odd greedy algorithm on a/b:
 *     r = b mod 2a;  c = a - r (r<a) or 3a - r (r>a);   n = (b+c)/a (odd)
 *     g = gcd(c, b n);  a' = c/g;  b' = b n / g = b (b+c) / (a g).
 * b' mod p^{prec - v} with v = v_p(a g) is obtained as
 *     [x (x+c) mod Q] / p^v * ((a g)/p^v)^{-1}  (mod Q).
 * Every exact division is asserted.  If a needed prime is not tracked, or the
 * remaining precision is insufficient, the tier fails (never guesses) and the
 * next tier (more primes) is tried; if all tiers fail, b is written to the
 * "hard" list for the arbitrary-precision Python checker.
 *
 * Usage: ptrack A BLO BHI [hardfile]
 *   scans odd b in [BLO,BHI] with gcd(A,b)=1 and A/b < 2/3 is REQUIRED
 *   (3A < 2b), so the "not used before" rule never binds.
 * Output: histogram of term counts, records (first b reaching a new maximum
 * length, with numerator sequence), count, number of hard cases.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef unsigned __int128 u128;
typedef uint64_t u64;
#define MAXT_FIRST 4096

#define PLIM 8192                 /* primes below PLIM are available */
#define NPMAX 1100
static int PR[NPMAX], NP = 0;     /* primes < PLIM, increasing */
static u64 Q[NPMAX];              /* Q_i = p^E_i < 2^62 */
static int E[NPMAX];
static u64 PW[NPMAX][64];         /* p^k for k<=E */
#define NINVP 54                  /* inverse tables for the first 54 primes */
#define INVN 512
static u64 INV[NINVP][INVN];      /* k^{-1} mod Q, for k coprime to p */

static u64 mulmod(u64 x, u64 y, u64 m) { return (u64)(((u128)x * y) % m); }

static u64 invmod(u64 a, u64 m) { /* a coprime to m, m < 2^62 */
  __int128 t = 0, nt = 1, r = m, nr = a % m;
  while (nr) { __int128 q = r / nr, tmp;
    tmp = t - q * nt; t = nt; nt = tmp;
    tmp = r - q * nr; r = nr; nr = tmp; }
  if (r != 1) { fprintf(stderr, "invmod fail\n"); exit(2); }
  if (t < 0) t += m;
  return (u64)t;
}

static void init(void) {
  static char comp[PLIM];
  for (int i = 2; i < PLIM; i++) if (!comp[i]) { PR[NP++] = i; for (int j = 2 * i; j < PLIM; j += i) comp[j] = 1; }
  for (int i = 0; i < NP; i++) {
    u64 p = PR[i], q = 1; int e = 0;
    PW[i][0] = 1;
    while ((u128)q * p < ((u128)1 << 62)) { q *= p; e++; PW[i][e] = q; }
    Q[i] = q; E[i] = e;
    if (i < NINVP) for (int k = 1; k < INVN; k++) INV[i][k] = (k % p) ? invmod(k, q) : 0;
  }
}

static u64 inv_small(int i, u64 k) { /* k coprime to PR[i] */
  if (i < NINVP && k < INVN) return INV[i][k];
  return invmod(k % Q[i], Q[i]);
}

static u64 gcdu(u64 a, u64 b) { while (b) { u64 t = a % b; a = b; b = t; } return a; }

/* residue of b_t modulo m (m < 2^20) from per-prime data; -1 on failure */
static long long resmod(u64 m, const u64 *x, const int *prec, int np) {
  u64 R = 0, M = 1; /* current CRT: value R mod M */
  u64 mm = m;
  for (int i = 0; i < np && mm > 1; i++) {
    u64 p = PR[i];
    if (mm % p) continue;
    int k = 0; u64 pk = 1;
    while (mm % p == 0) { mm /= p; k++; pk *= p; }
    if (k > prec[i]) return -1;
    u64 rp = x[i] % pk;
    /* combine R mod M with rp mod pk */
    u64 Minv = invmod(M % pk, pk);
    u64 tt = ((rp + pk - R % pk) % pk) * Minv % pk;
    R = R + M * tt; M *= pk;
  }
  if (mm > 1) return -1; /* untracked prime factor */
  return (long long)R;
}

#define MAXSTEP 4000
static int nums[MAXSTEP];

/* run trajectory of A/b using primes PR[0..np-1]; returns number of terms,
 * or -1 if this tier cannot certify it. nums[] filled, *nl = length. */
static int run(int A, u64 b, int np, int *nl) {
  u64 x[NPMAX]; int prec[NPMAX];
  for (int i = 0; i < np; i++) { x[i] = b % Q[i]; prec[i] = E[i]; }
  u64 a = A; int terms = 0; int L = 0;
  for (;;) {
    if (L >= MAXSTEP) return -1;
    nums[L++] = (int)a;
    if (a == 1) { terms++; break; }
    if (a >= (1u << 15)) return -1; /* keep a*c < 2^31 so 64-bit products in resmod/w cannot overflow */
    long long r = resmod(2 * a, x, prec, np);
    if (r < 0) return -1;
    if (r % 2 == 0 || (u64)r == a) { fprintf(stderr, "parity/gcd violation b=%llu\n", (unsigned long long)b); exit(3); }
    u64 c = ((u64)r < a) ? a - r : 3 * a - r;
    long long u = resmod(a * c, x, prec, np);
    if (u < 0) return -1;
    u64 w = ((u64)u * ((u64)u + c)) % (a * c);
    if (w % a) { fprintf(stderr, "division by a failed b=%llu\n", (unsigned long long)b); exit(3); }
    u64 s = (w / a) % c;
    u64 g = gcdu(c, s);
    u64 d = a * g;
    for (int i = 0; i < np; i++) {
      u64 p = PR[i];
      int va = 0, vg = 0; u64 aa = a, gg = g;
      while (aa % p == 0) { aa /= p; va++; }
      while (gg % p == 0) { gg /= p; vg++; }
      int v = va + vg;
      if (v > prec[i]) return -1;
      u64 z = mulmod(x[i], x[i] + c, Q[i]);
      if (v) {
        if (z % PW[i][v]) { fprintf(stderr, "p-adic division failed b=%llu p=%llu\n", (unsigned long long)b, (unsigned long long)p); exit(3); }
        z /= PW[i][v];
      }
      z = mulmod(z, inv_small(i, aa), Q[i]);
      if (gg > 1) z = mulmod(z, inv_small(i, gg), Q[i]);
      x[i] = z; prec[i] -= v;
    }
    (void)d;
    a = c / g; terms++;
  }
  *nl = L;
  return terms;
}


/* order-independent checksum of all (b, numerator sequence) pairs: sum over b of hseq(b, seq) mod 2^64 */
static inline unsigned long long hseq(unsigned long long b, const int *s, int n) {
  unsigned long long h = b * 0x9E3779B97F4A7C15ULL;
  for (int i = 0; i < n; i++) { h = (h ^ (unsigned long long)s[i]) * 0x100000001B3ULL; h ^= h >> 29; }
  return h;
}

int main(int argc, char **argv) {
  if (argc < 4) { fprintf(stderr, "usage: ptrack A BLO BHI [hardfile]\n"); return 1; }
  init();
  int A = atoi(argv[1]);
  u64 blo = strtoull(argv[2], 0, 10), bhi = strtoull(argv[3], 0, 10);
  int verbose = (argc > 4 && strcmp(argv[4], "-v") == 0);
  FILE *hf = (argc > 4 && !verbose) ? fopen(argv[4], "w") : NULL;
  if (blo % 2 == 0) blo++;
  if (3 * (u64)A >= 2 * blo) { fprintf(stderr, "need 3A < 2*BLO\n"); return 1; }
  static long long hist[MAXSTEP + 1];
  long long count = 0, hard = 0, tier2 = 0;
  int best = 0;
  static unsigned long long firstb[MAXT_FIRST]; unsigned long long maxnum = 0, maxnum_b = 0;
  const int np1 = 11, np2 = 54; /* tier 1: primes <= 31; tier 2: primes <= 251; tier 3: all primes < 8192 */
  long long tier3 = 0;
  unsigned long long cks = 0;
  for (u64 b = blo; b <= bhi; b += 2) {
    if (gcdu(b, A) != 1) continue;
    count++;
    int nl, t = run(A, b, np1, &nl);
    if (t < 0) { tier2++; t = run(A, b, np2, &nl); }
    if (t < 0) { tier3++; t = run(A, b, NP, &nl); }
    if (t < 0) { hard++; if (hf) fprintf(hf, "%llu\n", (unsigned long long)b); continue; }
    hist[t]++;
    cks += hseq(b, nums, nl);
    if (t < MAXT_FIRST && firstb[t] == 0) firstb[t] = b;
    for (int i = 0; i < nl; i++) if ((unsigned long long)nums[i] > maxnum) { maxnum = nums[i]; maxnum_b = b; }
    if (verbose) {
      printf("%llu %d ", (unsigned long long)b, t);
      for (int i = 0; i < nl; i++) printf(i ? ",%d" : "%d", nums[i]);
      printf("\n");
    }
    if (t > best) {
      best = t;
      printf("RECORD b=%llu terms=%d nums=", (unsigned long long)b, t);
      for (int i = 0; i < nl; i++) printf(i ? ",%d" : "%d", nums[i]);
      printf("\n"); fflush(stdout);
    }
  }
  for (int t = 0; t < MAXT_FIRST; t++) if (firstb[t]) printf("FIRST %d %llu\n", t, firstb[t]);
  printf("MAXNUM %llu %llu\n", maxnum, maxnum_b);
  printf("CHECKSUM %llu\n", cks);
  printf("HIST");
  for (int t = 0; t <= MAXSTEP; t++) if (hist[t]) printf(" %d:%lld", t, hist[t]);
  printf("\nSUMMARY A=%d blo=%llu bhi=%llu count=%lld tier2=%lld tier3=%lld hard=%lld maxterms_certified=%d\n",
         A, (unsigned long long)blo, (unsigned long long)bhi, count, tier2, tier3, hard, best);
  if (hf) fclose(hf);
  return 0;
}
