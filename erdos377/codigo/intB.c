/* intB.c -- Erdos #377, program B (interval / digit method), written
 * independently of recA.c (no valuations, no factorisation of n).
 *
 * Kummer/Lucas: for an odd prime p, p does not divide C(2n,n) iff every
 * base-p digit of n is <= (p-1)/2.  Writing n = k p + r (0 <= r < p), the
 * set of n >= p with this property is
 *     G_p = union over k >= 1 with all base-p digits of k <= (p-1)/2
 *           of the interval [k p, k p + (p-1)/2].
 * W(n) = sum_{p : n in G_p} floor(2^60/p) is obtained as the prefix sum of a
 * difference array: +w_p at n = k p and -w_p at n = k p + (p+1)/2.
 *
 *  - primes p <= PB : per prime, walk through the "good" k in increasing
 *    order (next_good jumps over every k with a digit > (p-1)/2);
 *  - primes q >  PB : per multiplier k, the q with k q in the segment form a
 *    window; the q with k q + (q+1)/2 in the segment, i.e. (2k+1) q in
 *    [2A-1, 2E-1), form another window.  Primes in a window come from a
 *    sieve of Eratosthenes: one streaming window sieve per small multiplier
 *    (k < K1, 2k+1 < 2K1) and a prime bitmap up to N/K1 for the others.
 *    The digit condition on k is still tested (it is automatic when q*q > 2N).
 *
 * usage: intB N [L] [PB] [K1] [flist] [listfile]
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef uint64_t u64; typedef int64_t i64; typedef uint32_t u32;
#define S60 (1ULL<<60)

static void die(const char *m, u64 a, u64 b){ fprintf(stderr,"FATAL %s %llu %llu\n",m,(unsigned long long)a,(unsigned long long)b); exit(1); }

/* all base-p digits of k at most h=(p-1)/2 ? */
static inline int good(u64 k, u64 p){
  u64 h=(p-1)/2;
  if(k<p) return k<=h;
  while(k){ if(k%p>h) return 0; k/=p; }
  return 1;
}
/* smallest good number > k */
static u64 next_good(u64 k, u64 p){
  u64 h=(p-1)/2;
  k++;
  for(;;){
    if(k<p){ if(k<=h) return k; k=p; continue; }
    u64 t=k, pw=1, bad=0;
    while(t){ if(t%p>h) bad=pw; t/=p; if(t) pw*=p; }
    if(!bad) return k;
    u64 B=bad*p; k=(k/B+1)*B;
  }
}

/* ---- sieving primes (odd), shared ---- */
static u32 *sv; static u64 nsv;

typedef struct { u64 lo; u64 *nxt; } Stream;
static unsigned char *buf; static u64 bufcap;

static void stream_init(Stream *s){ s->lo=1; s->nxt=malloc(8*nsv); for(u64 i=0;i<nsv;i++) s->nxt[i]=(u64)sv[i]*sv[i]; }
/* sieve odd numbers of [lo,hi) (lo must equal s->lo); afterwards buf[i]=1 iff base+2i is
   not divisible by any sieving prime below its square root; returns base and count */
static void stream_sieve(Stream *s, u64 lo, u64 hi, u64 *pbase, u64 *pcnt){
  if(lo!=s->lo) die("stream contiguity",lo,s->lo);
  s->lo=hi;
  u64 base=lo|1;
  if(hi<=base){ *pbase=base; *pcnt=0; return; }
  u64 cnt=(hi-base+1)/2;
  if(cnt>bufcap) die("buf",cnt,bufcap);
  memset(buf,1,cnt);
  for(u64 i=0;i<nsv;i++){
    u64 p=sv[i]; if(p*p>=hi) break;
    u64 m=s->nxt[i];
    if(m<base) die("nxt<base",m,base);
    u64 st=2*p;
    for(;m<hi;m+=st) buf[(m-base)>>1]=0;
    s->nxt[i]=m;
  }
  *pbase=base; *pcnt=cnt;
}

int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage\n");return 1;}
  u64 N=strtoull(argv[1],0,10);
  u64 L = argc>2? strtoull(argv[2],0,10) : (1ULL<<22);
  u64 PB= argc>3? strtoull(argv[3],0,10) : (1ULL<<22);
  u64 K1= argc>4? strtoull(argv[4],0,10) : 16;
  double flist = argc>5? atof(argv[5]) : 1.10;
  const char *lf = argc>6? argv[6] : "listB.txt";
  FILE *LF=fopen(lf,"w"); if(!LF) die("open",0,0);
  i64 Wlist=(i64)ldexp(flist,60);
  u64 SQ=(u64)sqrt((double)(2*N))+3;
  if((SQ-3)*(SQ-3)>2*N) die("sq",SQ,0);
  if(PB*PB<=2*N) fprintf(stdout,"note: PB*PB <= 2N (slow but still correct: digit test of k is general)\n");
  u64 PM = PB>SQ? PB:SQ;
  /* simple sieve to PM */
  unsigned char *c=calloc(PM+1,1);
  for(u64 i=2;i*i<=PM;i++) if(!c[i]) for(u64 j=i*i;j<=PM;j+=i) c[j]=1;
  /* sieving primes: odd primes <= SQ */
  nsv=0; for(u64 i=3;i<=SQ;i++) if(!c[i]) nsv++;
  sv=malloc(4*nsv); { u64 t=0; for(u64 i=3;i<=SQ;i++) if(!c[i]) sv[t++]=(u32)i; }
  /* small primes: odd primes <= min(PB,N) */
  u64 nsm=0; for(u64 i=3;i<=PB && i<=N;i++) if(!c[i]) nsm++;
  u64 *sp=malloc(8*nsm), *spw=malloc(8*nsm), *skn=malloc(8*nsm), *spend=malloc(8*nsm);
  { u64 t=0; for(u64 i=3;i<=PB && i<=N;i++) if(!c[i]){ sp[t]=i; spw[t]=S60/i; skn[t]=1; spend[t]=0; t++; } }
  free(c);
  fprintf(stdout,"N=%llu L=%llu PB=%llu K1=%llu sieving_primes=%llu small_primes=%llu\n",(unsigned long long)N,(unsigned long long)L,(unsigned long long)PB,(unsigned long long)K1,(unsigned long long)nsv,(unsigned long long)nsm);

  bufcap=L/2+16; buf=malloc(bufcap);
  /* streams: plus[k] for 1<=k<K1, minus[t] for j=2t+3 < 2K1 */
  Stream *plus=malloc(sizeof(Stream)*K1), *minus=malloc(sizeof(Stream)*K1);
  for(u64 k=1;k<K1;k++) stream_init(&plus[k]);
  u64 nminus=0; for(u64 j=3;j<2*K1;j+=2) stream_init(&minus[nminus++]);
  /* bitmap of odd primes below BMAX */
  u64 BMAX=(N+L)/K1+130;
  u64 nwords=BMAX/128+2;
  u64 *bm=calloc(nwords,8); if(!bm) die("bitmap alloc",nwords,0);
  Stream bs; stream_init(&bs); u64 built=1;

  i64 *delta=malloc(8*L);
  i64 W=0; i64 best=-1,second=-1; u64 bestn=0,secondn=0; i64 rec=-1;
  u64 hash=1469598103934665603ULL; unsigned __int128 sumW=0;
  u64 hist[512]; memset(hist,0,sizeof hist); u64 nlist=0;
  u64 dlo=1,dhi=10; i64 dbest=-1; u64 dbestn=0; u64 nextcheck=10;
  i64 dsec=-1; u64 dsecn=0; u64 nnear=0;
  /* TOL >= pi(N) (Rosser-Schoenfeld: pi(x) < 1.25506 x/ln x for x>1); then W(n) <= 2^60 f(n) < W(n)+TOL */
  i64 TOL = (i64)(1.25506*(double)N/log((double)N)) + 1000; if(N<100) TOL=100;
  fprintf(stdout,"TOL(>=pi(N))=%lld\n",(long long)TOL);
  u64 nevl=0;
  clock_t t0=clock();

  for(u64 A=1; A<=N; A+=L){
    u64 E=A+L; if(E>N+1) E=N+1;
    u64 len=E-A;
    memset(delta,0,8*len);
    /* ---- small primes ---- */
    for(u64 t=0;t<nsm;t++){
      u64 p=sp[t], w=spw[t];
      u64 y=spend[t];
      if(y){ if(y<E){ if(y<A) die("pend<A",y,A); delta[y-A]-=(i64)w; spend[t]=0; } }
      u64 k=skn[t];
      while(k*p<E){
        u64 x=k*p; delta[x-A]+=(i64)w;
        y=x+(p+1)/2;
        if(y<E) delta[y-A]-=(i64)w; else { if(spend[t]) die("double pend",p,y); spend[t]=y; }
        k=next_good(k,p);
      }
      skn[t]=k;
    }
    /* ---- extend bitmap to cover [1, ceil(E/K1)) ---- */
    u64 need=(E+K1-1)/K1;
    if(need>built){
      u64 hi=need; if(hi>BMAX) die("BMAX",hi,BMAX);
      /* sieve in chunks of at most L */
      while(built<hi){
        u64 h2=built+L; if(h2>hi) h2=hi;
        u64 base,cnt; stream_sieve(&bs,built,h2,&base,&cnt);
        for(u64 i=0;i<cnt;i++) if(buf[i]){ u64 q=base+2*i; if(q>=3){ u64 b=(q-1)>>1; bm[b>>6]|=1ULL<<(b&63); } }
        built=h2;
      }
    }
    /* ---- large primes, + events (n = k q) ---- */
    for(u64 k=1;;k++){
      u64 lo=(A+k-1)/k, hi=(E+k-1)/k;      /* q in [lo,hi)  <=>  k q in [A,E) */
      if(k<K1){
        u64 base,cnt; stream_sieve(&plus[k],lo,hi,&base,&cnt);
        for(u64 i=0;i<cnt;i++) if(buf[i]){
          u64 q=base+2*i; if(q<=PB) continue;
          if(good(k,q)){ u64 n=k*q; if(n<A||n>=E) die("plus range",n,q); delta[n-A]+=(i64)(S60/q); nevl++; }
        }
      } else {
        if(hi<=PB+1) break;
        if(lo<PB+1) lo=PB+1;
        if(hi>built) die("bitmap not built (plus)",hi,built);
        u64 o=lo|1; if(o>=hi) continue;
        u64 o2=((hi-1)&1)? hi-1 : hi-2; if(o2<o) continue;
        u64 i0=(o-1)>>1, i1=(o2-1)>>1;
        for(u64 wd=i0>>6; wd<=(i1>>6); wd++){
          u64 bits=bm[wd];
          if(wd==(i0>>6)) bits&= ~0ULL << (i0&63);
          if(wd==(i1>>6)) { u64 r=i1&63; if(r<63) bits&= (1ULL<<(r+1))-1; }
          while(bits){ u64 b=(wd<<6)+__builtin_ctzll(bits); bits&=bits-1;
            u64 q=2*b+1;
            if(good(k,q)){ u64 n=k*q; if(n<A||n>=E) die("plus range b",n,q); delta[n-A]+=(i64)(S60/q); nevl++; }
          }
        }
      }
    }
    /* ---- large primes, - events (n = k q + (q+1)/2, i.e. (2k+1) q = 2n-1) ---- */
    for(u64 j=3, t=0;; j+=2, t++){
      u64 k=(j-1)/2;
      u64 lo=(2*A-1+j-1)/j, hi=(2*E-1+j-1)/j;   /* q in [lo,hi) <=> j q in [2A-1, 2E-1) */
      if(j<2*K1){
        u64 base,cnt; stream_sieve(&minus[t],lo,hi,&base,&cnt);
        for(u64 i=0;i<cnt;i++) if(buf[i]){
          u64 q=base+2*i; if(q<=PB) continue;
          if(good(k,q)){ u64 n=(j*q+1)/2; if(n<A||n>=E) die("minus range",n,q); delta[n-A]-=(i64)(S60/q); nevl++; }
        }
      } else {
        if(hi<=PB+1) break;
        if(lo<PB+1) lo=PB+1;
        if(hi>built) die("bitmap not built (minus)",hi,built);
        u64 o=lo|1; if(o>=hi) continue;
        u64 o2=((hi-1)&1)? hi-1 : hi-2; if(o2<o) continue;
        u64 i0=(o-1)>>1, i1=(o2-1)>>1;
        for(u64 wd=i0>>6; wd<=(i1>>6); wd++){
          u64 bits=bm[wd];
          if(wd==(i0>>6)) bits&= ~0ULL << (i0&63);
          if(wd==(i1>>6)) { u64 r=i1&63; if(r<63) bits&= (1ULL<<(r+1))-1; }
          while(bits){ u64 b=(wd<<6)+__builtin_ctzll(bits); bits&=bits-1;
            u64 q=2*b+1;
            if(good(k,q)){ u64 n=(j*q+1)/2; if(n<A||n>=E) die("minus range b",n,q); delta[n-A]-=(i64)(S60/q); nevl++; }
          }
        }
      }
    }
    /* ---- prefix sums and statistics ---- */
    for(u64 i=0;i<len;i++){
      u64 n=A+i;
      W+=delta[i];
      if(W<0) die("W<0",n,0);
      hash=(hash^(u64)W)*0x100000001b3ULL;
      sumW+=(u64)W;
      hist[(u64)W>>55]++;
      if(W>best){ second=best; secondn=bestn; best=W; bestn=n; }
      else if(W>second){ second=W; secondn=n; }
      if(W>rec){ i64 mg = rec<0 ? W : W-rec; fprintf(stdout,"record n=%llu W=%lld f~%.15f margin=%lld %s\n",(unsigned long long)n,(long long)W,ldexp((double)W,-60),(long long)mg, (rec<0 || mg>TOL)?"certified":"AMBIGUOUS"); rec=W; }
      else if(rec-W<=TOL){ nnear++; if(nnear<=50) fprintf(stdout,"near-tie n=%llu W=%lld runmax=%lld diff=%lld\n",(unsigned long long)n,(long long)W,(long long)rec,(long long)(rec-W)); }
      if(n>=dhi){
        fprintf(stdout,"decade [%llu,%llu) max at n=%llu W=%lld f~%.15f second n=%llu W2=%lld gap=%lld %s\n",(unsigned long long)dlo,(unsigned long long)dhi,(unsigned long long)dbestn,(long long)dbest,ldexp((double)dbest,-60),(unsigned long long)dsecn,(long long)dsec,(long long)(dbest-dsec),(dbest-dsec>TOL)?"certified":"AMBIGUOUS");
        dlo=dhi; dhi*=10; dbest=-1; dsec=-1;
      }
      if(W>dbest){ dsec=dbest; dsecn=dbestn; dbest=W; dbestn=n; } else if(W>dsec){ dsec=W; dsecn=n; }
      if(W>=Wlist){ fprintf(LF,"%llu %lld\n",(unsigned long long)n,(long long)W); nlist++; }
      if(n==nextcheck){
        fprintf(stdout,"check n=%llu hash=%llu best=%llu W=%lld second=%llu W2=%lld gap=%lld sec=%.1f\n",(unsigned long long)n,(unsigned long long)hash,(unsigned long long)bestn,(long long)best,(unsigned long long)secondn,(long long)second,(long long)(best-second),(double)(clock()-t0)/CLOCKS_PER_SEC);
        fflush(stdout); nextcheck*=10;
      }
    }
  }
  fprintf(stdout,"decade [%llu,%llu] (partial, to N) max at n=%llu W=%lld f~%.15f second n=%llu W2=%lld gap=%lld\n",(unsigned long long)dlo,(unsigned long long)N,(unsigned long long)dbestn,(long long)dbest,ldexp((double)dbest,-60),(unsigned long long)dsecn,(long long)dsec,(long long)(dbest-dsec));
  fprintf(stdout,"near_ties_to_running_max(within TOL)=%llu ; global gap %s\n",(unsigned long long)nnear,(best-second>TOL)?"certified":"AMBIGUOUS");
  fprintf(stdout,"FINAL N=%llu best_n=%llu W=%lld f~%.17f second_n=%llu W2=%lld gap=%lld hash=%llu meanf~%.12f nlist(f>=%.4f)=%llu large_events=%llu cpu=%.1f\n",
    (unsigned long long)N,(unsigned long long)bestn,(long long)best,ldexp((double)best,-60),(unsigned long long)secondn,(long long)second,(long long)(best-second),(unsigned long long)hash,
    (double)sumW/ldexp(1.0,60)/(double)N, flist,(unsigned long long)nlist,(unsigned long long)nevl,(double)(clock()-t0)/CLOCKS_PER_SEC);
  fprintf(stdout,"hist (bin width 1/32 in f):");
  for(int b=0;b<512;b++) if(hist[b]) fprintf(stdout," [%d]=%llu",b,(unsigned long long)hist[b]);
  fprintf(stdout,"\n");
  fclose(LF);
  return 0;
}
