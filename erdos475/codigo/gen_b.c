/* Program B for Erdos #475, written separately from gen_a.c (lane W6-03).
 * p <= 61. Exponent space Z_n, n = p-1, primitive root found by the
 * prime-divisor test. Enumerates every k-subset E of Z_n with 0 in E (Gosper's
 * hack on the other n-1 positions) and keeps E iff its n-bit mask is the
 * numerically smallest among all its rotations (every rotation orbit has
 * exactly one such mask, and it contains bit 0). For C = {g^e : e in E},
 * A = F_p^* \ C, it searches an ordering of A with distinct nonempty partial
 * sums (random priority order per attempt + backtracking, then exhaustive
 * backtracking as a last resort) and checks the result with its own checker.
 * Usage: gen_b p k [sample_every]
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static int p, n, k, g;
static int powg[64];
static uint64_t seed = 0x9E3779B97F4A7C15ULL;
static uint64_t splitmix(void){ uint64_t z = (seed += 0x9E3779B97F4A7C15ULL); z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL; z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL; return z ^ (z >> 31); }

/* --- search state (iterative DFS) --- */
static int elems[64], m;          /* elements of A, m = |A| */
static int pri[64];               /* priority order (indices into elems) */
static int seq[64];               /* chosen elements, as indices into elems */
static int total;                 /* sum of A mod p */

/* returns 1 and fills seq on success; limit < 0 means unlimited */
static int search(long long limit, long long *nodes_out){
  int pos[64];                    /* pos[d]: next index into pri to try at depth d */
  int sums[64];                   /* sums[d] = partial sum after d+1 elements */
  uint64_t usedE = 0, usedS = 1ULL << total;   /* total sum reserved for the last element */
  long long nodes = 0;
  int d = 0; pos[0] = 0;
  if (m == 1) { seq[0] = 0; *nodes_out = 1; return 1; }
  while (1) {
    if (d == m - 1) {             /* the last element is forced and lands on the reserved total */
      for (int i = 0; i < m; i++) if (!((usedE >> i) & 1)) { seq[d] = i; break; }
      *nodes_out = nodes; return 1;
    }
    int prev = d ? sums[d - 1] : 0;
    int found = 0;
    while (pos[d] < m) {
      int i = pri[pos[d]++];
      if ((usedE >> i) & 1) continue;
      int s = prev + elems[i]; if (s >= p) s -= p;
      if ((usedS >> s) & 1) continue;
      seq[d] = i; sums[d] = s; usedE |= 1ULL << i; usedS |= 1ULL << s;
      found = 1; break;
    }
    if (found) {
      nodes++;
      if (limit >= 0 && nodes > limit) { *nodes_out = nodes; return 0; }
      d++; pos[d] = 0;
    } else {
      if (d == 0) { *nodes_out = nodes; return 0; }
      d--;
      usedE &= ~(1ULL << seq[d]); usedS &= ~(1ULL << sums[d]);
    }
  }
}

static int verify(const int *ord, const uint64_t inA){
  /* ord holds residues; check permutation of A and distinct partial sums */
  uint64_t seen = 0, ss = 0; int s = 0;
  for (int i = 0; i < m; i++) {
    int x = ord[i];
    if (x <= 0 || x >= p) return 0;
    if (!((inA >> x) & 1)) return 0;
    if ((seen >> x) & 1) return 0;
    seen |= 1ULL << x;
    s = (s + x) % p;
    if ((ss >> s) & 1) return 0;
    ss |= 1ULL << s;
  }
  return seen == inA;
}

int main(int argc, char **argv){
  if (argc < 3) { fprintf(stderr, "usage\n"); return 1; }
  p = atoi(argv[1]); k = atoi(argv[2]); long long sample_every = argc > 3 ? atoll(argv[3]) : 0;
  for (int d = 2; d * d <= p; d++) if (p % d == 0) { fprintf(stderr, "p not prime\n"); return 1; }
  if (p > 61 || p < 5 || k < 1 || k > p - 2) { fprintf(stderr, "range\n"); return 1; }
  n = p - 1;
  /* primitive root: g^(n/q) != 1 for every prime q | n */
  int qs[16], nq = 0, t = n;
  for (int q = 2; q <= t; q++) if (t % q == 0) { qs[nq++] = q; while (t % q == 0) t /= q; }
  for (g = 2; g < p; g++) {
    int ok = 1;
    for (int j = 0; j < nq && ok; j++) { long long r = 1; for (int e = 0; e < n / qs[j]; e++) r = r * g % p; if (r == 1) ok = 0; }
    if (ok) break;
  }
  powg[0] = 1; for (int e = 1; e < n; e++) powg[e] = powg[e - 1] * g % p;
  const uint64_t fulln = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
  unsigned long long reps = 0, sizesum = 0, fails = 0, nodes_all = 0, attempts_all = 0, maxatt = 0;
  /* Gosper over (k-1)-subsets of {1..n-1}, i.e. masks of n-1 bits; full mask = (rest<<1)|1 */
  uint64_t rest = (k == 1) ? 0 : ((1ULL << (k - 1)) - 1);
  uint64_t lim = 1ULL << (n - 1);
  while (1) {
    uint64_t mask = (rest << 1) | 1ULL;
    /* canonical test */
    int canon = 1, stab = 0;
    uint64_t r = mask;
    while (r) {
      int e = __builtin_ctzll(r); r &= r - 1;
      uint64_t rot = e ? (((mask >> e) | (mask << (n - e))) & fulln) : mask;
      if (rot < mask) { canon = 0; break; }
      if (rot == mask) stab++;
    }
    if (canon) {
      reps++;
      sizesum += (unsigned long long)(n / stab);
      if (n % stab) { fprintf(stderr, "stabilizer error\n"); return 3; }
      /* build A */
      uint64_t inC = 0; for (int e = 0; e < n; e++) if ((mask >> e) & 1) inC |= 1ULL << powg[e];
      uint64_t inA = 0; m = 0; total = 0;
      for (int x = 1; x < p; x++) if (!((inC >> x) & 1)) { inA |= 1ULL << x; elems[m++] = x; total = (total + x) % p; }
      int ok = 0; long long nd; unsigned long long att = 0;
      for (int a = 0; a < 5000 && !ok; a++) {
        for (int i = 0; i < m; i++) pri[i] = i;
        for (int i = m - 1; i > 0; i--) { int j = (int)(splitmix() % (uint64_t)(i + 1)); int tmp = pri[i]; pri[i] = pri[j]; pri[j] = tmp; }
        ok = search(a < 2500 ? 3 * m : 50000, &nd); nodes_all += nd; att++;
      }
      if (!ok) { for (int i = 0; i < m; i++) pri[i] = i; ok = search(-1, &nd); nodes_all += nd; att++; }
      if (att > maxatt) maxatt = att;
      attempts_all += att;
      int ordv[64]; for (int i = 0; i < m; i++) ordv[i] = elems[seq[i]];
      if (!ok || !verify(ordv, inA)) {
        fails++;
        printf("FAIL mask=%llx\n", (unsigned long long)mask); fflush(stdout);
      } else if (sample_every && reps % sample_every == 1) {
        printf("S C=");
        int first = 1; for (int e = 0; e < n; e++) if ((mask >> e) & 1) { printf(first ? "%d" : ",%d", powg[e]); first = 0; }
        printf(" ord="); for (int i = 0; i < m; i++) printf(i ? ",%d" : "%d", ordv[i]); printf("\n");
      }
    }
    if (k == 1) break;
    /* Gosper's hack: next (k-1)-subset of n-1 bits */
    uint64_t c = rest & -rest, rr = rest + c;
    rest = (((rr ^ rest) >> 2) / c) | rr;
    if (rest >= lim) break;
  }
  printf("RESULT_B p=%d k=%d |A|=%d g=%d reps=%llu orbit_size_sum=%llu fails=%llu nodes=%llu attempts=%llu max_attempts=%llu\n",
         p, k, n - k, g, reps, sizesum, fails, nodes_all, attempts_all, maxatt);
  return 0;
}
