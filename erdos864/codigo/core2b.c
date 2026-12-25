/* Program 2 (independent organisation): Golomb-first.
   1. Enumerate Sidon (Golomb) lower halves B, 0 in B, |B| = k, by distinct-difference
      backtracking, with max B <= (LMAX-1)/2.   (no T yet)
   2. For each B and each admissible T > 2 max B, build R = B ∪ (T-B) [∪ {T/2}] and test the
      definition directly with a pair-sum count array: every pair sum other than T occurs once.
   3. For each valid core, add the m-r outliers in DECREASING order, testing each candidate with
      the count array; every complete set is re-checked from scratch by a definition-level
      checker (all pair sums a<=b counted, at most one value repeated, diameter <= LMAX).
   Usage: core2 m LMAX [rlo rhi]  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OFF 200
#define MAXS 1000
static int m, LMAX, r, k, mid, nout;
static int B[32], nb;
static unsigned char usedd[512];       /* differences used by B */
static int cnt[MAXS];                  /* pair-sum counts, index s + 2*OFF */
static int A[64], na;
static long long nB, nBT, ncore, nsol, totsol;
static int Tcur;
static int LMIN; /* final diameter lower bound C(m,2)-D(r), from the difference count (eq. 1) */
/* prefilter (necessary condition, proved in the write-up): if T = b1+b2+d with b1<=b2 in B and
   d a positive difference of B, then b1+b2 = b + (T-b') (d = b'-b) is a repeated sum below T,
   so the core is invalid.  X = B+B+D+(B) is kept as a bitset along the Golomb DFS. */
#define XW 8
typedef unsigned long long ull;
static ull SBs[32][XW], DBs[32][XW], Xs[32][XW];   /* per depth */
static inline void shl_or(ull *dst, const ull *src, int sh){
  int q=sh>>6, r=sh&63;
  for (int w=XW-1; w>=0; w--){
    int a=w-q; ull lo = (a>=0)? src[a]:0, lo2 = (a-1>=0)? src[a-1]:0;
    dst[w] |= r ? ((lo<<r) | (lo2>>(64-r))) : lo;
  }
}
static long long nfilt;
static long long coreT[512];

static int full_check(const int *a, int n){
  /* definition level: count all a_i + a_j, i<=j */
  static int c[MAXS]; memset(c,0,sizeof c);
  int mn=a[0], mx=a[0];
  for (int i=0;i<n;i++){ if(a[i]<mn)mn=a[i]; if(a[i]>mx)mx=a[i]; }
  for (int i=0;i<n;i++) for (int j=i;j<n;j++){ if (a[i]==a[j] && i!=j) return 0; c[a[i]+a[j]+2*OFF]++; }
  int rep=0; for (int s=0;s<MAXS;s++) if (c[s]>1) rep++;
  return rep<=1 && (mx-mn)<=LMAX;
}

static void out_rec(int need, int zmax, int curmin, int curmax){
  if (need==0){
    if (!full_check(A, na)){ fprintf(stderr,"INTERNAL ERROR: full check failed\n"); exit(2); }
    nsol++;
    if (nsol <= 20){
      printf("SOLUTION r=%d T=%d :", r, Tcur);
      int b[64]; memcpy(b,A,sizeof(int)*na);
      for (int i=1;i<na;i++){int v=b[i],j=i-1; while(j>=0&&b[j]>v){b[j+1]=b[j];j--;} b[j+1]=v;}
      for (int i=0;i<na;i++) printf(" %d", b[i]-b[0]); printf("\n"); fflush(stdout);
    }
    return;
  }
  int zlo = curmax - LMAX;
  /* last satellite (smallest): final diameter = curmax - min(curmin, z) must be >= LMIN */
  /* only once a larger satellite is already placed (then curmax is final) */
  if (need==1 && need < nout && curmax - curmin < LMIN){ int zz = curmax - LMIN; if (zz < zmax) zmax = zz; }
  for (int z = zmax; z >= zlo; z--){
    int nmin = z<curmin?z:curmin, nmax = z>curmax?z:curmax;
    if (nmax - nmin > LMAX) continue;
    /* new sums z+a (a in A) and 2z must all be unused (cnt==0); in particular != T */
    int ok = 1;
    if (cnt[2*z+2*OFF]) ok=0;
    for (int i=0;i<na && ok;i++) if (cnt[z+A[i]+2*OFF]) ok=0;
    if (!ok) continue;
    for (int i=0;i<na;i++) cnt[z+A[i]+2*OFF]++;
    cnt[2*z+2*OFF]++;
    A[na++]=z;
    out_rec(need-1, z-1, nmin, nmax);
    na--;
    for (int i=0;i<na;i++) cnt[z+A[i]+2*OFF]--;
    cnt[2*z+2*OFF]--;
  }
}

/* test core for B and T; returns 1 if valid (cnt left filled), else 0 (cnt cleared) */
static int touched[4096], nt;
static int build_core(int T){
  na=0;
  for (int i=0;i<nb;i++) A[na++]=B[i];
  for (int i=0;i<nb;i++) A[na++]=T-B[i];
  if (mid) A[na++]=T/2;
  nt=0;
  for (int i=0;i<na;i++) for (int j=i;j<na;j++){
    int s=A[i]+A[j]; int idx=s+2*OFF;
    if (cnt[idx] && s!=T){ cnt[idx]++; touched[nt++]=idx; goto fail; }
    cnt[idx]++; touched[nt++]=idx;
  }
  return 1;
fail:
  for (int i=0;i<nt;i++) cnt[touched[i]]--;
  return 0;
}
static void clear_core(void){ for (int i=0;i<nt;i++) cnt[touched[i]]--; }

static void handle_B(void){
  nB++;
  int bmax = B[nb-1];
  int t0 = (r*r)/4; if (t0 < 2*bmax+1) t0 = 2*bmax+1;
  for (int T=t0; T<=LMAX; T++){
    if (mid && (T&1)) continue;
    nBT++;
    if ((Xs[nb][T>>6]>>(T&63))&1ULL) { nfilt++; continue; }
    if (!build_core(T)) continue;
    ncore++; coreT[T]++;
    Tcur=T;
    /* outliers: decreasing, z <= LMAX, z >= T-LMAX */
    out_rec(nout, LMAX, 0, T);
    clear_core();
  }
}

static void golomb(int depth, int last){
  if (depth==k){ handle_B(); return; }
  int lim = (LMAX-1)/2;
  for (int x=last+1; x<=lim; x++){
    int ok=1;
    for (int i=0;i<nb;i++) if (usedd[x-B[i]]) { ok=0; break; }
    if (!ok) continue;
    /* differences x-B[i] are mutually distinct automatically */
    for (int i=0;i<nb;i++) usedd[x-B[i]]=1;
    B[nb++]=x;
    { int d=nb; /* new depth index = nb */
      memcpy(SBs[d],SBs[d-1],sizeof SBs[d]); memcpy(DBs[d],DBs[d-1],sizeof DBs[d]); memcpy(Xs[d],Xs[d-1],sizeof Xs[d]);
      /* new sums x+b (b in B incl. x), new diffs x-b (b in B, b<x) */
      for (int i=0;i<nb;i++){ int s=x+B[i]; if (s < 64*XW) SBs[d][s>>6] |= 1ULL<<(s&63); }
      for (int i=0;i<nb-1;i++){ int df=x-B[i]; DBs[d][df>>6] |= 1ULL<<(df&63); }
      /* X = SB + DB : add (all sums) + (new diffs) and (new sums) + (all diffs) */
      for (int i=0;i<nb-1;i++) shl_or(Xs[d], SBs[d], x-B[i]);
      for (int i=0;i<nb;i++) shl_or(Xs[d], DBs[d], x+B[i]);
    }
    golomb(depth+1, x);
    nb--;
    for (int i=0;i<nb;i++) usedd[x-B[i]]=0;
  }
}

int main(int argc,char**argv){
  m=atoi(argv[1]); LMAX=atoi(argv[2]);
  int rlo=2, rhi=m; if (argc>=5){ rlo=atoi(argv[3]); rhi=atoi(argv[4]); }
  long long C=(long long)m*(m-1)/2;
  for (r=rlo; r<=rhi; r++){
    k=r/2; mid=r%2; nout=m-r;
    long long p = mid?(r-1)/2:r/2;
    long long D=((long long)r*(r-1)/2-p)/2;
    if (C-D>LMAX) continue;
    LMIN = (int)(C-D);
    nB=nBT=ncore=nsol=0; memset(coreT,0,sizeof coreT);
    memset(usedd,0,sizeof usedd); nb=0; B[nb++]=0;
    memset(SBs,0,sizeof SBs); memset(DBs,0,sizeof DBs); memset(Xs,0,sizeof Xs); SBs[1][0]=1ULL; nfilt=0;
    golomb(1,0);
    printf("CASE r=%d outliers=%d : lower halves %lld, (B,T) pairs %lld, prefiltered %lld, valid cores %lld, solutions %lld\n", r,nout,nB,nBT,nfilt,ncore,nsol);
    for (int T=0;T<512;T++) if (coreT[T]) printf("  r=%d T=%d cores=%lld\n", r, T, coreT[T]);
    fflush(stdout);
    totsol+=nsol;
  }
  printf("TOTAL solutions %lld\n", totsol);
  return 0;
}
