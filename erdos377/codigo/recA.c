/* recA.c -- Erdos #377, program A (recurrence over n).
 *
 * f(n) = sum of 1/p over primes p <= n with p not dividing C(2n,n).
 * W(n) = sum over the same primes of floor(2^60/p)   (exact integer).
 * Then W(n) <= 2^60 f(n) < W(n) + pi(n).
 *
 * Method: B_n = C(2n,n) satisfies B_n/B_{n-1} = 2(2n-1)/n, so
 * v_p(B_n) = v_p(B_{n-1}) + v_p(2n-1) - v_p(n)  for odd p.
 * We factor n and 2n-1 for every n by a segmented sieve over the
 * "small" odd primes p with p*p <= 2N (state v_p kept explicitly), and
 * the remaining cofactor (if > 1) is a single "large" prime q (q*q > 2N),
 * for which v_q(B_n) is 0 or 1 and changes only at q | n (becomes 0)
 * and at q | 2n-1 (becomes 1).  A prime only counts when p <= n.
 * p = 2 never counts (2 | B_n for n >= 1).
 *
 * usage: recA N [L] [flist] [listfile]
 *   prints records, per-decade maxima, top-2, histogram, stream hash;
 *   writes every n with f(n) >= flist (via W) to listfile.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef uint64_t u64; typedef int64_t i64; typedef uint32_t u32;
#define S60 (1ULL<<60)

typedef struct { u64 p, nd, ni, w; u32 kd, ki; int v; int pad; } SP;

static void die(const char *m, u64 a, u64 b){ fprintf(stderr,"FATAL %s %llu %llu\n",m,(unsigned long long)a,(unsigned long long)b); exit(1); }

int main(int argc, char **argv){
  if(argc<2){fprintf(stderr,"usage\n");return 1;}
  u64 N = strtoull(argv[1],0,10);
  u64 L = argc>2 ? strtoull(argv[2],0,10) : (1ULL<<20);
  double flist = argc>3 ? atof(argv[3]) : 1.10;
  const char *lf = argc>4 ? argv[4] : "listA.txt";
  FILE *LF = fopen(lf,"w"); if(!LF) die("open",0,0);
  i64 Wlist = (i64)ldexp(flist,60);

  /* R = floor(sqrt(2N)) */
  u64 R = (u64)sqrtl((long double)(2*N));
  while(R*R > 2*N) R--; while((R+1)*(R+1) <= 2*N) R++;
  /* sieve primes up to R */
  unsigned char *c = calloc(R+1,1);
  u64 ns=0;
  for(u64 i=2;i<=R;i++) if(!c[i]){ if(i>2) ns++; for(u64 j=i*i;j<=R;j+=i) c[j]=1; }
  SP *sp = malloc(sizeof(SP)*(ns+1)); u64 k=0;
  for(u64 i=3;i<=R;i++) if(!c[i]){
    sp[k].p=i; sp[k].w=S60/i; sp[k].v=0;
    sp[k].nd=i; sp[k].kd=1;          /* next n = 1*p, k=1 */
    sp[k].ni=(i+1)/2; sp[k].ki=1;    /* next n with 2n-1 = 1*p */
    k++;
  }
  free(c);
  fprintf(stdout,"N=%llu R=%llu small_odd_primes=%llu L=%llu\n",(unsigned long long)N,(unsigned long long)R,(unsigned long long)ns,(unsigned long long)L);

  u64 *prodN = malloc(8*L), *prodM = malloc(8*L); i64 *delta = malloc(8*L);
  i64 W = 0;
  i64 best=-1, second=-1; u64 bestn=0, secondn=0;
  i64 rec=-1;
  u64 hash = 1469598103934665603ULL;   /* word-wise FNV: h=(h^W)*0x100000001b3 */
  unsigned __int128 sumW = 0;
  u64 hist[512]; memset(hist,0,sizeof hist);
  u64 nlist=0;
  /* decade tracking */
  u64 dlo=1, dhi=10; i64 dbest=-1; u64 dbestn=0;
  u64 nextcheck=10;
  u64 npl=0, npm=0; /* counts of large-prime events, for sanity */
  clock_t t0=clock();

  for(u64 A=1; A<=N; A+=L){
    u64 len = L; if(A+len-1 > N) len = N-A+1;
    u64 end = A+len;
    for(u64 i=0;i<len;i++){ u64 n=A+i; prodN[i]= n & (~n+1); prodM[i]=1; delta[i]=0; }
    for(u64 j=0;j<ns;j++){
      SP s = sp[j]; u64 p=s.p;
      for(;;){
        if(s.nd < s.ni){
          u64 n=s.nd; if(n>=end) break;
          int e=1; u64 pe=p;
          if(s.kd==0){ u64 t=n/p/p; e=2; pe=p*p; while(t%p==0){t/=p;e++;pe*=p;} }
          prodN[n-A]*=pe;
          s.v-=e;
          if(s.v<0) die("negative v",p,n);
          if(s.v==0) delta[n-A]+=(i64)s.w;
          s.nd=n+p; if(++s.kd==p) s.kd=0;
        } else {
          u64 n=s.ni; if(n>=end) break;
          int e=1; u64 pe=p;
          if(s.ki==0){ u64 t=(2*n-1)/p/p; e=2; pe=p*p; while(t%p==0){t/=p;e++;pe*=p;} }
          prodM[n-A]*=pe;
          if(s.v==0 && p<=n) delta[n-A]-=(i64)s.w;
          s.v+=e;
          s.ni=n+p; s.ki+=2; if(s.ki>=p) s.ki-=p;
        }
      }
      sp[j]=s;
    }
    for(u64 i=0;i<len;i++){
      u64 n=A+i;
      u64 pn=prodN[i]; u64 q=n/pn; if(q*pn!=n) die("prodN",n,pn);
      if(q>1){ if(q<=R) die("small cofactor n",n,q); delta[i]+=(i64)(S60/q); npl++; }
      u64 m=2*n-1, pm=prodM[i]; u64 r=m/pm; if(r*pm!=m) die("prodM",n,pm);
      if(r>1){ if(r<=R) die("small cofactor m",n,r); if(r<=n){ delta[i]-=(i64)(S60/r); npm++; } }
      W+=delta[i];
      if(W<0) die("W<0",n,0);
      hash=(hash^(u64)W)*0x100000001b3ULL;
      sumW+=(u64)W;
      hist[(u64)W>>55]++;
      if(W>best){ second=best; secondn=bestn; best=W; bestn=n; }
      else if(W>second){ second=W; secondn=n; }
      if(W>rec){ rec=W; fprintf(stdout,"record n=%llu W=%lld f~%.15f\n",(unsigned long long)n,(long long)W,ldexp((double)W,-60)); }
      if(n>=dhi){ /* close decade [dlo,dhi) */
        fprintf(stdout,"decade [%llu,%llu) max at n=%llu W=%lld f~%.15f\n",(unsigned long long)dlo,(unsigned long long)dhi,(unsigned long long)dbestn,(long long)dbest,ldexp((double)dbest,-60));
        dlo=dhi; dhi*=10; dbest=-1;
      }
      if(W>dbest){ dbest=W; dbestn=n; }
      if(W>=Wlist){ fprintf(LF,"%llu %lld\n",(unsigned long long)n,(long long)W); nlist++; }
      if(n==nextcheck){
        fprintf(stdout,"check n=%llu hash=%llu best=%llu W=%lld second=%llu W2=%lld gap=%lld sec=%.1f\n",(unsigned long long)n,(unsigned long long)hash,(unsigned long long)bestn,(long long)best,(unsigned long long)secondn,(long long)second,(long long)(best-second),(double)(clock()-t0)/CLOCKS_PER_SEC);
        fflush(stdout); nextcheck*=10;
      }
    }
  }
  fprintf(stdout,"decade [%llu,%llu] (partial, to N) max at n=%llu W=%lld f~%.15f\n",(unsigned long long)dlo,(unsigned long long)N,(unsigned long long)dbestn,(long long)dbest,ldexp((double)dbest,-60));
  /* sanity: all small primes must have v_p(B_N) consistent with Legendre */
  u64 bad=0;
  for(u64 j=0;j<ns;j++){ u64 p=sp[j].p; int v=0; u64 pk=p; for(;;){ v += (int)((2*N)/pk - 2*(N/pk)); if(pk > (2*N)/p) break; pk*=p; } if(v!=sp[j].v) bad++; }
  fprintf(stdout,"legendre_check_small_primes_at_N mismatches=%llu\n",(unsigned long long)bad);
  fprintf(stdout,"FINAL N=%llu best_n=%llu W=%lld f~%.17f second_n=%llu W2=%lld gap=%lld hash=%llu meanf~%.12f nlist(f>=%.4f)=%llu largeN_events=%llu largeM_events=%llu cpu=%.1f\n",
    (unsigned long long)N,(unsigned long long)bestn,(long long)best,ldexp((double)best,-60),(unsigned long long)secondn,(long long)second,(long long)(best-second),(unsigned long long)hash,
    (double)sumW/ldexp(1.0,60)/(double)N, flist,(unsigned long long)nlist,(unsigned long long)npl,(unsigned long long)npm,(double)(clock()-t0)/CLOCKS_PER_SEC);
  fprintf(stdout,"hist (bin width 1/32 in f):");
  for(int b=0;b<512;b++) if(hist[b]) fprintf(stdout," [%d]=%llu",b,(unsigned long long)hist[b]);
  fprintf(stdout,"\n");
  fclose(LF);
  return 0;
}
