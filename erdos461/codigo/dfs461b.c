/* dfs461b.c -- program A for Erdos #461: exact min over n of f(n,t).
 * For every prime p < t: the distinct patterns of capped valuations min(v_p(n+i), a_p), i = 1..t, over the
 * residues n mod p^{a_p} (a_p least with p^{a_p} >= t), with multiplicities. Depth-first search over the primes in
 * ascending order; each position carries its partial smooth part (an integer < t) or is "big" (partial part >= t,
 * or v_p >= a_p), big positions being singletons. #classes = #big + #distinct partial parts never decreases when a
 * prime is added, so a branch is cut as soon as #classes > best (best starts at UB).
 *  - patterns stored sparsely (positions with v_p >= 1 only); class counts updated incrementally;
 *  - optional reflection symmetry at the first level (prime 2): f(n,t) = f(-n-t-1,t), the map
 *    i -> t+1-i on positions; with refl=1 only one pattern of each reflection pair is tried for p = 2.
 *    (Counts are then not meaningful; use refl=0 for counting.)
 *  - optional look-ahead (look > 0): when best - #classes <= look-1, the branch is cut if some later prime raises
 *    #classes by more than best - #classes for every one of its patterns (valid by the same monotonicity).
 *  - stopfirst=1 stops at the first residue vector with f <= UB and prints it ("residues: p:p^a:r", meaning
 *    n = r mod p^a); otherwise prints the minimum and the number of minimising n modulo Q_t.
 * Usage: ./dfs461b t UB refl stopfirst look
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned __int128 u128;
#define MAXT 128
static int T, UB;
static int np_; static int P[40], A[40]; static long long PKs[40];
typedef struct { int nh; unsigned char pos[MAXT]; unsigned char v[MAXT]; long long mult; long long rep; int skip; } pat_t;
static pat_t *pats[40]; static int npat[40];
static int best; static u128 bestcount; static long long nodes;
static int stopfirst = 0, stopnow = 0, havewit = 0;
static int chosen[40], wit[40];
static int lab[MAXT];     /* current label per position: 0 = big, else < T */
static int cnt[MAXT];     /* multiplicity of each label value (index by label) */
static int classes;       /* number of classes = #big + #distinct labels */

static int LOOK = 0; static long long pruned_look = 0;
/* exact increase in #classes caused by applying pattern pt of prime index j to the current state */
static int delta_pat(int j, pat_t *pt) {
  int p = P[j], a = A[j];
  int oldlab[MAXT]; int c0 = classes;
  for (int h = 0; h < pt->nh; h++) {
    int i = pt->pos[h], L = lab[i]; oldlab[h] = L;
    if (L == 0) continue;
    int v = pt->v[h]; int Ln;
    if (v >= a) Ln = 0; else { long long x = L; for (int e = 0; e < v; e++) x *= p; Ln = x >= T ? 0 : (int)x; }
    if (--cnt[L] == 0) classes--;
    if (Ln == 0) classes++; else if (cnt[Ln]++ == 0) classes++;
    lab[i] = Ln;
  }
  int d = classes - c0;
  for (int h = pt->nh - 1; h >= 0; h--) {
    int i = pt->pos[h], L = oldlab[h];
    if (L == 0) continue;
    int Ln = lab[i];
    if (Ln == 0) classes--; else if (--cnt[Ln] == 0) classes--;
    if (cnt[L]++ == 0) classes++;
    lab[i] = L;
  }
  return d;
}
/* returns 1 if some future prime j >= level increases #classes by more than slack for every pattern */
static int look_prune(int level, int slack) {
  for (int j = level; j < np_; j++) {
    int mn = 1 << 30;
    for (int k = 0; k < npat[j] && mn > slack; k++) { if (j == 0 && pats[j][k].skip) continue; int d = delta_pat(j, &pats[j][k]); if (d < mn) mn = d; }
    if (mn > slack) return 1;
  }
  return 0;
}

static void dfs(int level, u128 mult) {
  if (stopnow) return;
  nodes++;
  if (LOOK && level < np_ && best - classes <= LOOK - 1 && look_prune(level, best - classes)) { pruned_look++; return; }
  if (level == np_) {
    int c = classes;
    if (c < best) { best = c; bestcount = mult; memcpy(wit, chosen, sizeof(wit)); havewit = 1; }
    else if (c == best) { bestcount += mult; if (!havewit) { memcpy(wit, chosen, sizeof(wit)); havewit = 1; } }
    if (stopfirst && havewit) stopnow = 1;
    return;
  }
  int p = P[level], a = A[level];
  int oldlab[MAXT];
  for (int k = 0; k < npat[level]; k++) {
    pat_t *pt = &pats[level][k];
    if (pt->skip) continue;
    int c0 = classes;
    /* apply */
    for (int h = 0; h < pt->nh; h++) {
      int i = pt->pos[h], L = lab[i]; oldlab[h] = L;
      if (L == 0) continue;
      int v = pt->v[h]; int Ln;
      if (v >= a) Ln = 0; else { long long x = L; for (int e = 0; e < v; e++) x *= p; Ln = x >= T ? 0 : (int)x; }
      if (--cnt[L] == 0) classes--;
      if (Ln == 0) classes++; else if (cnt[Ln]++ == 0) classes++;
      lab[i] = Ln;
    }
    if (classes <= best) { chosen[level] = k; dfs(level + 1, mult * (u128)pt->mult); }
    /* undo (reverse order) */
    for (int h = pt->nh - 1; h >= 0; h--) {
      int i = pt->pos[h], L = oldlab[h];
      if (L == 0) continue;
      int Ln = lab[i];
      if (Ln == 0) classes--; else if (--cnt[Ln] == 0) classes--;
      if (cnt[L]++ == 0) classes++;
      lab[i] = L;
    }
    if (classes != c0) { fprintf(stderr, "undo error\n"); exit(1); }
    if (stopnow) return;
  }
}

static void pr128(u128 x) { char t[64]; int k = 0; if (!x) { printf("0"); return; } while (x) { t[k++] = '0' + (int)(x % 10); x /= 10; } while (k) putchar(t[--k]); }

int main(int argc, char **argv) {
  T = atoi(argv[1]); UB = atoi(argv[2]); int refl = argc > 3 ? atoi(argv[3]) : 0; stopfirst = argc > 4 ? atoi(argv[4]) : 0; LOOK = argc > 5 ? atoi(argv[5]) : 0;
  np_ = 0;
  for (int p = 2; p < T; p++) { int ok = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) ok = 0; if (ok) P[np_++] = p; }
  for (int k = 0; k < np_; k++) {
    int p = P[k]; int a = 0; long long pk = 1; while (pk < T) { pk *= p; a++; } A[k] = a; PKs[k] = pk;
    pats[k] = calloc(pk, sizeof(pat_t)); npat[k] = 0;
    unsigned char full[MAXT];
    unsigned char *store = calloc(pk * T, 1);
    for (long long r = 0; r < pk; r++) {
      for (int i = 0; i < T; i++) { long long m = (r + i + 1) % pk; int v = 0; if (m == 0) v = a; else while (m % p == 0) { m /= p; v++; } full[i] = v; }
      int f = -1;
      for (int j = 0; j < npat[k]; j++) if (!memcmp(store + (long long)j * T, full, T)) { f = j; break; }
      if (f >= 0) { pats[k][f].mult++; continue; }
      memcpy(store + (long long)npat[k] * T, full, T);
      pat_t *pt = &pats[k][npat[k]]; pt->mult = 1; pt->rep = r; pt->nh = 0; pt->skip = 0;
      for (int i = 0; i < T; i++) if (full[i]) { pt->pos[pt->nh] = i; pt->v[pt->nh] = full[i]; pt->nh++; }
      npat[k]++;
    }
    if (refl && k == 0) {
      /* reflection: pattern w(i) = v(T-1-i). keep pattern j iff index(reflect(j)) >= j */
      unsigned char rf[MAXT];
      for (int j = 0; j < npat[k]; j++) {
        for (int i = 0; i < T; i++) rf[i] = store[(long long)j * T + (T - 1 - i)];
        int g = -1; for (int q = 0; q < npat[k]; q++) if (!memcmp(store + (long long)q * T, rf, T)) { g = q; break; }
        if (g < 0) { fprintf(stderr, "reflection not closed\n"); return 1; }
        if (g < j) pats[k][j].skip = 1;
      }
    }
    free(store);
  }
  for (int i = 0; i < T; i++) lab[i] = 1;
  memset(cnt, 0, sizeof(cnt)); cnt[1] = T; classes = 1;
  best = UB; bestcount = 0; nodes = 0;
  dfs(0, 1);
  printf("t=%d UB=%d refl=%d ", T, UB, refl);
  if (bestcount == 0) printf("no n with f<=UB"); else { printf("min_f=%d count_mod_Qt=", best); pr128(bestcount); }
  printf(" nodes=%lld look=%d pruned_look=%lld", nodes, LOOK, pruned_look);
  if (havewit) { printf(" residues:"); for (int k = 0; k < np_; k++) printf(" %d:%lld:%lld", P[k], PKs[k], pats[k][wit[k]].rep); }
  printf("\n");
  return 0;
}
