// h423.c -- holes (omitted integers) of Hofstadter's consecutive-sum sequence (OEIS A005243,
// complement A048973), Erdos problem 423.
//
//   h423 dense LIMIT                      -> prints all holes < LIMIT (plain sieve from the definition)
//   h423 range HOLESFILE KNOWN LO HI V0   -> prints all holes in [LO,HI); HOLESFILE must contain
//                                            every hole < KNOWN, and (HI+16)/2 <= KNOWN is required.
//                                            LO, HI multiples of 2^20; V0 = 6 in the reported run.
//
// Method of "range" (see the write-up for the proofs):
//  For A >= 0 and m >= 2 let F_m(A) = sum of the m terms that follow the integer A.  Then
//  N >= 3 is a term iff N = F_m(A) for some m >= 2, A >= 0.  If j1 = #holes <= A, B = position of the
//  m-th term after A, j2 = #holes <= B, w = B - A = m + j2 - j1, then
//       F_m(A) = w*A + w(w+1)/2 - (sum of the holes in (A,B]).
//  F_m is nondecreasing in A, and strictly increasing in m.
//  (1) integers N with v2(N) < V0: N = 2^v q is a term if the window of 2^(v+1) consecutive integers
//      that sums to N contains no hole; only the others ("candidates") are tested, one by one, by
//      scanning m = 2,3,... (function is_term).
//  (2) integers N divisible by 2^V0: segmented sieve over N/2^V0; for every m the values F_m(A) are
//      arithmetic progressions in A (step w) between two "hole events"; only the members divisible by
//      2^V0 are marked.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

typedef int64_t i64;
typedef uint64_t u64;

static i64 *h;   // h[0]=0, h[1..nh] holes increasing, h[nh+1]=sentinel
static u64 *HS;  // HS[j] = h[1]+...+h[j] mod 2^64
static long nh;

static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+1e-9*t.tv_nsec; }

// exact value of F_m(A); j1,j2 are hints on entry and the true hole counts on exit
static inline i64 evalF(i64 A, i64 m, long *pj1, long *pj2, i64 *pw, i64 *pc0){
  long j1=*pj1, j2=*pj2;
  while (h[j1] > A) j1--;
  while (h[j1+1] <= A) j1++;
  if (j2 < j1) j2 = j1;
  for(;;){
    i64 B = A + m + (j2 - j1);
    long nj = j2;
    while (h[nj] > B) nj--;
    while (h[nj+1] <= B) nj++;
    if (nj == j2) break;
    j2 = nj;
  }
  i64 w = m + (j2 - j1);
  i64 c0 = w*(w+1)/2 - (i64)(HS[j2]-HS[j1]);
  *pj1=j1; *pj2=j2; *pw=w; *pc0=c0;
  return w*A + c0;
}

// least A >= 0 with F_m(A) >= T.  Returns A; *pF = F_m(A); j1,j2,w,c0 describe that A.
static i64 lowerbound(i64 m, i64 T, long *pj1, long *pj2, i64 *pw, i64 *pc0, i64 *pF){
  i64 lo = -1, hi = T/m + 1;   // F_m(hi) >= m*(hi+1) > T
  int hi_eval = 0;
  long j1=*pj1, j2=*pj2; if (j2<j1) j2=j1;
  i64 w = m + (j2-j1), c0 = w*(w+1)/2 - (i64)(HS[j2]-HS[j1]);
  i64 A = (T - c0 + w - 1) / w;
  if (T - c0 <= 0) A = 0;
  if (A > hi) A = hi;
  i64 bF=0,bw=0,bc0=0; long bj1=0,bj2=0;
  int it=0;
  for(;;){
    i64 F = evalF(A,m,&j1,&j2,&w,&c0);
    i64 nA;
    if (F >= T){
      hi = A; hi_eval=1; bF=F; bw=w; bc0=c0; bj1=j1; bj2=j2;
      if (hi - lo == 1) break;
      i64 d = (F-T)/w; if (d < 1) d = 1;
      nA = A - d;
    } else {
      lo = A;
      if (hi - lo == 1){ if (hi_eval) break; A = hi; continue; }
      i64 d = (T-F+w-1)/w;
      nA = A + d;
    }
    if (++it > 24) nA = lo + (hi-lo)/2;
    if (nA <= lo) nA = lo+1;
    if (nA >= hi) nA = hi_eval ? hi-1 : hi;
    A = nA;
  }
  *pj1=bj1; *pj2=bj2; *pw=bw; *pc0=bc0; *pF=bF;
  return hi;
}

static long hc_search(i64 x){ // number of holes <= x
  long lo=0, hi=nh;
  while (lo<hi){ long mid=(lo+hi+1)/2; if (h[mid]<=x) lo=mid; else hi=mid-1; }
  return lo;
}

static u64 nsteps=0, nslow=0, nreseat=0;
static int32_t *HT; static int HTS;   // HT[x>>HTS] = number of holes < (x>>HTS)<<HTS
static void build_ht(i64 known){
  HTS=0; while ((known>>HTS) > (1<<21)) HTS++;
  long nb=(long)(known>>HTS)+2; HT=malloc(4*nb); long j=0;
  for (long b=0;b<nb;b++){ i64 x=(i64)b<<HTS; while (j<nh && h[j+1]<x) j++; HT[b]=(int32_t)j; }
}
static inline long seat(i64 x){ // number of holes <= x  (x < known)
  long j=HT[x>>HTS]; while (h[j+1]<=x) j++; return j; }

// is N (>=3) a sum of at least two consecutive terms?
static int is_term(i64 N){
  long j1 = hc_search(N/2), j2 = j1;
  for (i64 m=2;;m++){
    i64 w = m + (j2-j1);
    i64 c0 = w*(w+1)/2 - (i64)(HS[j2]-HS[j1]);
    i64 num = N - c0;
    nsteps++;
    if (num >= 0){
      i64 A = num / w, r = num - A*w;
      if (h[j1] <= A && A+1 < h[j1+1] && h[j2] <= A+w && A+w+1 < h[j2+1]){
        if (r == 0) return 1;
        continue;   // F_m(A) < N < F_m(A+1) = F_m(A)+w
      }
    }
    {  // re-seat the pointers assuming a hole-free window, and try again
      i64 num0 = N - m*(m+1)/2;
      if (num0 >= 0){
        i64 A = num0 / m, r = num0 - A*m;
        nreseat++;
        j1 = seat(A); j2 = j1;
        if (A+m+1 < h[j1+1]){   // h[j1] <= A by construction; no hole in (A, A+m+1]
          if (r == 0) return 1;
          continue;
        }
      }
    }
    nslow++;
    i64 F; i64 A = lowerbound(m,N,&j1,&j2,&w,&c0,&F);
    if (F == N) return 1;
    if (A == 0) return 0;   // F_m(0) > N, hence F_{m'}(A') > N for all m' >= m
  }
}

static int cmp64(const void*a,const void*b){ i64 x=*(const i64*)a,y=*(const i64*)b; return (x>y)-(x<y); }

static void dense(i64 L){
  unsigned char *is = calloc(L+1,1);
  uint32_t *terms = malloc(sizeof(uint32_t)*(L+2)); long nt=0;
  is[1]=is[2]=1; terms[nt++]=1;
  for (i64 v=2; v<=L; v++){
    if (!is[v]) continue;
    i64 s=v;
    for (long k=nt-1;k>=0;k--){ s+=terms[k]; if (s>L) break; is[s]=1; }
    terms[nt++]=(uint32_t)v;
  }
  for (i64 v=1; v<L; v++) if (!is[v]) printf("%lld\n",(long long)v);
}

int main(int argc,char**argv){
  if (argc>=3 && !strcmp(argv[1],"dense")){ dense(atoll(argv[2])); return 0; }
  if (argc<7 || strcmp(argv[1],"range")){ fprintf(stderr,"usage\n"); return 2; }
  const char *hf=argv[2]; i64 known=atoll(argv[3]), lo=atoll(argv[4]), hi=atoll(argv[5]); int V0=atoi(argv[6]);
  int SB = argc>7 ? atoi(argv[7]) : 26;
  if ((hi+16)/2 > known || lo>=hi || (lo & ((1LL<<20)-1)) || (hi & ((1LL<<20)-1)) || V0<1 || V0>14 || lo < (1LL<<(2*V0+4))){
    fprintf(stderr,"bad parameters\n"); return 2; }
  double t0=now();
  // load holes < known
  FILE *f=fopen(hf,"r"); if(!f){perror(hf);return 2;}
  long cap=1<<20; h=malloc(sizeof(i64)*cap); nh=0; h[0]=0;
  long long x; i64 prev=0;
  while (fscanf(f,"%lld",&x)==1){
    if (x<=prev){ fprintf(stderr,"holes file not increasing\n"); return 2; }
    prev=x;
    if (x>=known) break;
    if (nh+3>=cap){ cap*=2; h=realloc(h,sizeof(i64)*cap); }
    h[++nh]=x;
  }
  fclose(f);
  h[nh+1]=INT64_MAX/4;
  HS=malloc(sizeof(u64)*(nh+2)); HS[0]=0; for(long j=1;j<=nh;j++) HS[j]=HS[j-1]+(u64)h[j];
  fprintf(stderr,"loaded %ld holes < %lld\n",nh,(long long)known);
  { long c=0; for (long j=nh; j>=1 && h[j]>=known-8; j--) c++;
    if (c>=8){ fprintf(stderr,"no term in [KNOWN-8,KNOWN)\n"); return 2; } }   // needed for exactness, see write-up
  build_ht(known);

  long ocap=1<<16, nout=0; i64 *out=malloc(sizeof(i64)*ocap);
#define PUSH(v) do{ if(nout>=ocap){ocap*=2; out=realloc(out,sizeof(i64)*ocap);} out[nout++]=(v);}while(0)

  // ---------- part 1: v2(N) < V0, candidates + scan ----------
  u64 ncand=0; long n1=0;
  for (int v=0; v<V0; v++){
    i64 L = 1LL<<(v+1), c = L*(L+1)/2;
    // N = L*A + c, A >= 0, runs over all N with v2(N)=v, N >= c
    i64 Alo = (lo - c + L - 1)/L, Ahi = (hi - 1 - c)/L;   // inclusive
    i64 lastA = Alo - 1;
    long j = hc_search(Alo);   // holes h[j+1..] are > Alo
    for (long t=j+1; t<=nh && h[t] <= Ahi + L; t++){
      i64 a = h[t]-L; if (a <= lastA) a = lastA+1;
      i64 b = h[t]-1; if (b > Ahi) b = Ahi;
      for (; a<=b; a++){
        i64 N = L*a + c; ncand++;
        if (!is_term(N)) { PUSH(N); n1++; }
      }
      if (b > lastA) lastA = b;
    }
  }
  double t1=now();
  fprintf(stderr,"part1: %llu candidates, %ld holes, %llu steps, %llu reseat, %llu slow, %.1fs\n",
          (unsigned long long)ncand,n1,(unsigned long long)nsteps,(unsigned long long)nreseat,(unsigned long long)nslow,t1-t0);

  // ---------- part 2: N divisible by 2^V0, segmented sieve ----------
  i64 mcap=2; while (mcap*(mcap+1)/2 < hi) mcap++; mcap+=16;
  i64 *As=malloc(sizeof(i64)*(mcap+1)); int32_t *J1=malloc(4*(mcap+1)), *J2=malloc(4*(mcap+1));
  i64 mmax=1;
  { long j1=hc_search(lo/2), j2=j1; i64 w,c0,F;
    for (i64 m=2; m<=mcap; m++){
      i64 A=lowerbound(m,lo,&j1,&j2,&w,&c0,&F);
      As[m]=A; J1[m]=(int32_t)j1; J2[m]=(int32_t)j2; mmax=m;
      if (A==0 && F>=hi) break;
      if (m==mcap){ fprintf(stderr,"mcap too small\n"); return 3; }
    }
  }
  unsigned invtab[1<<14]; { unsigned M=(1u<<V0)-1; for(unsigned a=1;a<=M;a+=2){ unsigned xinv=a; for(int i=0;i<5;i++) xinv=xinv*(2-a*xinv); invtab[a]=xinv&M; } }
  i64 DW = 1LL<<(V0+SB); u64 nwords=(1ULL<<SB)/64; u64 *bm=malloc(8*nwords);
  u64 nseg=0, nmark=0; long n2=0; u64 VM=(1ULL<<V0)-1;
  for (i64 W0=lo; W0<hi; W0+=DW){
    i64 W1=W0+DW; if (W1>hi) W1=hi;
    memset(bm,0,8*nwords);
    for (i64 m=2; m<=mmax; m++){
      i64 A=As[m]; long j1=J1[m], j2=J2[m]; i64 w,c0;
      int first_seg=1, stop=0;
      for(;;){
        i64 F=evalF(A,m,&j1,&j2,&w,&c0);
        if (F>=W1){ if (first_seg && A==0) stop=1; break; }
        first_seg=0;
        i64 Aend=h[j1+1]-1, e2=h[j2+1]-1-w; if (e2<Aend) Aend=e2;
        i64 Amax=(W1-1-c0)/w; if (Amax<Aend) Aend=Amax;
        nseg++;
        // mark F = w*a + c0 for a in [A,Aend] with F == 0 mod 2^V0
        int jz=__builtin_ctzll((u64)w); i64 first, stepA;
        int ok=1;
        if (jz>=V0){ if ((u64)c0 & VM) ok=0; first=A; stepA=1; }
        else {
          if ((u64)c0 & ((1ULL<<jz)-1)) ok=0;
          u64 mod=1ULL<<(V0-jz);
          u64 wo=((u64)w>>jz)&VM;
          u64 tt=(0-(u64)(c0>>jz))&(mod-1);
          u64 a0=(tt*invtab[wo])&(mod-1);
          first=A+(i64)((a0-(u64)A)&(mod-1)); stepA=(i64)mod;
        }
        if (ok && first<=Aend){
          u64 idx=(u64)(w*first+c0-W0)>>V0, step=(u64)(w*stepA)>>V0; i64 cnt=(Aend-first)/stepA+1;
          nmark+=cnt;
          for (; cnt>0; cnt--, idx+=step) bm[idx>>6] |= 1ULL<<(idx&63);
        }
        A=Aend+1;
      }
      As[m]=A; J1[m]=(int32_t)j1; J2[m]=(int32_t)j2;
      if (stop) break;   // F_m(0) >= W1: nothing for this or larger m in this window
    }
    u64 nb=(u64)(W1-W0)>>V0;
    for (u64 i=0;i<nb;i++) if (!((bm[i>>6]>>(i&63))&1)) { PUSH(W0+(i64)(i<<V0)); n2++; }
  }
  double t2=now();
  fprintf(stderr,"part2: mmax=%lld segments=%llu marks=%llu holes=%ld %.1fs\n",(long long)mmax,
          (unsigned long long)nseg,(unsigned long long)nmark,n2,t2-t1);
  qsort(out,nout,sizeof(i64),cmp64);
  for (long i=0;i<nout;i++) printf("%lld\n",(long long)out[i]);
  fprintf(stderr,"range [%lld,%lld): %ld holes, total %.1fs\n",(long long)lo,(long long)hi,nout,t2-t0);
  return 0;
}
