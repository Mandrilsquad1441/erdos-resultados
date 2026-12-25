/* lb461b.c -- program B for Erdos #461 (written separately from program A).
 * Small primes (2p < t) enumerated by distinct capped-valuation patterns (ascending), classes kept as explicit ids
 * refined by (old id, valuation); a position becomes "big" (singleton) when a cap is reached or the class product
 * reaches t. Large primes (2p >= t) are not enumerated as patterns: by the large-prime lemma each one only turns
 * the positions it divides into singletons, so at a leaf the exact minimum of  sum_classes min(removed, size-1)
 * over the offsets of the large primes is added. No reflection symmetry, no look-ahead.
 * Updates are sparse (only positions with v_p >= 1 are touched).
 * Usage: ./lb461b t UB   -> "none<=UB" or "min=<v> count=<c>" (count per period Q_small*prod(L), where
 * Q_small = prod_{2p<t} p^{a_p} and L runs over the large primes; multiply by prod(L) to count modulo Q_t).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef unsigned __int128 u128;
#define MT 130
#define MAXID 4096
static int t, UB, ns, nl;
static int sp[40], sa[40]; static long long spk[40]; static int lp[40];
typedef struct { int nh; unsigned char pos[MT]; unsigned char v[MT]; long long mult; } pat_t;
static pat_t *pat[40]; static int pcnt[40];
static int best; static u128 bestcnt; static long long leaves, nodes;

static int cls[MT + 1];          /* class id of position (1..t), -1 = big */
static int csize[MAXID];         /* size of class id */
static long long cprod[MAXID];   /* product (partial smooth part) of class id */
static int nclasses;             /* #big + #nonempty ids */
static int nextid;

/* ---------- large prime stage ---------- */
static int Lrem[MAXID], Lremoved[MT + 1], Lminpen; static u128 Lcount;
static void ldfs(int j, int pen) {
  if (pen > Lminpen) return;
  if (j == nl) { if (pen < Lminpen) { Lminpen = pen; Lcount = 1; } else Lcount++; return; }
  int p = lp[j];
  for (int i0 = 1; i0 <= p; i0++) {
    int add = 0, ch[4], nch = 0;
    for (int i = i0; i <= t; i += p) {
      if (Lremoved[i]) continue;
      Lremoved[i] = 1; ch[nch++] = i;
      int c = cls[i];
      if (c >= 0) { Lrem[c]++; if (Lrem[c] <= csize[c] - 1) add++; }
    }
    ldfs(j + 1, pen + add);
    for (int q = 0; q < nch; q++) { int i = ch[q]; Lremoved[i] = 0; int c = cls[i]; if (c >= 0) Lrem[c]--; }
  }
}
static int large_stage(int lim, u128 *cnt) {
  u128 prod = 1;
  int ok_all = 1;
  for (int j = 0; j < nl && ok_all; j++) {
    int p = lp[j], z = 0;
    for (int i0 = 1; i0 <= p; i0++) {
      int ok = 1;
      for (int i = i0; i <= t; i += p) { int c = cls[i]; if (c >= 0 && csize[c] >= 2) { ok = 0; break; } }
      z += ok;
    }
    if (!z) ok_all = 0; else prod *= (u128)z;
  }
  if (ok_all) { *cnt = prod; return 0; }
  if (lim <= 0) return -1;
  memset(Lrem, 0, sizeof(int) * nextid); memset(Lremoved, 0, sizeof(Lremoved));
  Lminpen = lim + 1; Lcount = 0; ldfs(0, 0);
  if (Lminpen > lim) return -1;
  *cnt = Lcount; return Lminpen;
}

/* ---------- small prime stage ---------- */
static void sdfs(int lev, u128 mult) {
  nodes++;
  if (lev == ns) {
    leaves++;
    u128 c2; int pen = large_stage(best - nclasses, &c2);
    if (pen < 0) return;
    int v = nclasses + pen;
    if (v < best) { best = v; bestcnt = mult * c2; } else if (v == best) bestcnt += mult * c2;
    return;
  }
  int p = sp[lev], a = sa[lev];
  int oldc[MT]; static int keyid[MAXID][8];
  static int keystamp[MAXID][8]; static int stampv = 0;
  for (int k = 0; k < pcnt[lev]; k++) {
    pat_t *pt = &pat[lev][k];
    int myst = ++stampv; int id0 = nextid; int c0 = nclasses;
    for (int h = 0; h < pt->nh; h++) {
      int i = pt->pos[h], c = cls[i]; oldc[h] = c;
      if (c < 0) continue;
      int e = pt->v[h];
      int newc;
      if (e >= a) newc = -1;
      else {
        long long pr = cprod[c]; for (int q = 0; q < e; q++) pr *= p;
        if (pr >= t) newc = -1;
        else {
          if (keystamp[c][e] != myst) { keystamp[c][e] = myst; keyid[c][e] = nextid; cprod[nextid] = pr; csize[nextid] = 0; nextid++; }
          newc = keyid[c][e];
        }
      }
      if (--csize[c] == 0) nclasses--;
      if (newc < 0) nclasses++; else if (csize[newc]++ == 0) nclasses++;
      cls[i] = newc;
    }
    if (nclasses <= best) sdfs(lev + 1, mult * (u128)pt->mult);
    for (int h = pt->nh - 1; h >= 0; h--) {
      int i = pt->pos[h], c = oldc[h];
      if (c < 0) continue;
      int newc = cls[i];
      if (newc < 0) nclasses--; else if (--csize[newc] == 0) nclasses--;
      if (csize[c]++ == 0) nclasses++;
      cls[i] = c;
    }
    nextid = id0;
    if (nclasses != c0) { fprintf(stderr, "undo error\n"); exit(1); }
  }
}

static void pr128(u128 x) { char b[64]; int k = 0; if (!x) { printf("0"); return; } while (x) { b[k++] = '0' + (int)(x % 10); x /= 10; } while (k) putchar(b[--k]); }

int main(int argc, char **argv) {
  t = atoi(argv[1]); UB = atoi(argv[2]);
  for (int p = 2; p < t; p++) {
    int isp = 1; for (int d = 2; d * d <= p; d++) if (p % d == 0) isp = 0;
    if (!isp) continue;
    if (2 * p >= t) { lp[nl++] = p; continue; }
    int a = 0; long long pk = 1; while (pk < t) { pk *= p; a++; }
    sp[ns] = p; sa[ns] = a; spk[ns] = pk;
    pat[ns] = calloc(pk, sizeof(pat_t)); pcnt[ns] = 0;
    unsigned char *store = calloc(pk * t, 1), buf[MT];
    for (long long r = 0; r < pk; r++) {
      for (int i = 1; i <= t; i++) { long long m = r + i; int e = 0; while (e < a && m % p == 0) { m /= p; e++; } buf[i - 1] = (unsigned char)e; }
      int f = -1;
      for (int q = 0; q < pcnt[ns]; q++) if (!memcmp(store + (long long)q * t, buf, t)) { f = q; break; }
      if (f >= 0) { pat[ns][f].mult++; continue; }
      memcpy(store + (long long)pcnt[ns] * t, buf, t);
      pat_t *pt = &pat[ns][pcnt[ns]++]; pt->mult = 1; pt->nh = 0;
      for (int i = 1; i <= t; i++) if (buf[i - 1]) { pt->pos[pt->nh] = (unsigned char)i; pt->v[pt->nh] = buf[i - 1]; pt->nh++; }
    }
    free(store); ns++;
  }
  for (int i = 1; i <= t; i++) cls[i] = 0;
  csize[0] = t; cprod[0] = 1; nextid = 1; nclasses = 1;
  best = UB; bestcnt = 0;
  sdfs(0, 1);
  printf("t=%d UB=%d ", t, UB);
  if (bestcnt == 0) printf("none<=UB"); else { printf("min=%d count=", best); pr128(bestcnt); }
  printf(" nodes=%lld leaves=%lld\n", nodes, leaves);
  return 0;
}
