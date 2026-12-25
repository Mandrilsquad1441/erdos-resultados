/* a726.c -- Program A for Erdos #726.
   S(n) = sum_{p<=n, n mod p in (p/2,p)} 1/p,  H(n) = sum_{p<=n} 1/p,  R(n)=2S(n)/H(n).
   Uses the exact telescoping identity (p odd):
     S(n+1)-S(n) = sum_{p | 2n+1, p<2n+1} 1/p  -  sum_{p | n+1, p odd, p<n+1} 1/p .
   Each 1/p is replaced by fl(1/p) (IEEE double, correctly rounded), stored EXACTLY as an
   integer multiple of 2^-SC (SC=92), so all sums below are exact sums of fl(1/p); hence
   |S_fl - S| <= 2^-53 S and |H_fl - H| <= 2^-53 H rigorously.
   Factorisations of n+1 and 2n+1 come from a segmented sieve (prime-power product trick).
   Usage: a726 N [dumpN] [samplefile]  */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef __int128 i128;
#define SC 92
#define BS (1<<16)

static inline u128 vfl(uint64_t p){
  double d = 1.0/(double)p; uint64_t b; memcpy(&b,&d,8);
  uint64_t mant = (b & ((1ULL<<52)-1)) | (1ULL<<52);
  int e = (int)((b>>52)&0x7ff) - 1075;
  if (e+SC < 0) { fprintf(stderr,"scale overflow p=%llu\n",(unsigned long long)p); exit(2);} 
  return ((u128)mant) << (e+SC);
}
static uint32_t *pr; static int npr; static u128 *pv;
static void small_primes(uint64_t lim){
  char *c = calloc(lim+1,1); npr=0; pr = malloc(sizeof(uint32_t)*(lim/2+10));
  for (uint64_t i=2;i<=lim;i++) if(!c[i]){ pr[npr++]=(uint32_t)i; for(uint64_t j=i*i;j<=lim;j+=i) c[j]=1; }
  free(c); pv = malloc(sizeof(u128)*npr); for(int i=0;i<npr;i++) pv[i]=vfl(pr[i]);
}
static u128 acc1[BS], acc2[BS]; static uint64_t prod1[BS], prod2[BS];
static uint8_t cnt1[BS], cnt2[BS], sq1[BS], sq2[BS], isp1[BS], isp2[BS], om1[BS], om2[BS];

/* elements m_i = lo + i*stride, i<len, stride 1 or 2 (lo odd if stride 2) */
static void sieve_stream(uint64_t lo, int stride, int len, u128 *acc, uint64_t *prod, uint8_t *cnt,
                         uint8_t *sq, uint8_t *isp, uint8_t *om){
  uint64_t hi = lo + (uint64_t)stride*(len-1);
  for(int i=0;i<len;i++){acc[i]=0;prod[i]=1;cnt[i]=0;sq[i]=0;}
  for(int k=1;k<npr;k++){ /* odd primes only */
    uint64_t p = pr[k]; if (p*p > hi) break;
    uint64_t r = lo % p, i0 = r ? p-r : 0;
    if (stride==2) i0 = (i0 * ((p+1)/2)) % p;
    u128 v = pv[k];
    for(uint64_t i=i0;i<(uint64_t)len;i+=p){ acc[i]+=v; prod[i]*=p; cnt[i]++; }
    uint64_t pe = p*p;
    while (pe <= hi){
      uint64_t r2 = lo % pe, j0 = r2 ? pe-r2 : 0;
      if (stride==2) j0 = (uint64_t)(((u128)j0 * ((pe+1)/2)) % pe);
      for(uint64_t i=j0;i<(uint64_t)len;i+=pe){ prod[i]*=p; sq[i]=1; }
      if (pe > hi/p) break; pe*=p;
    }
  }
  for(int i=0;i<len;i++){
    uint64_t m = lo + (uint64_t)stride*i;
    uint64_t mo = m >> __builtin_ctzll(m);
    uint64_t cof = mo / prod[i];
    if (cof*prod[i] != mo){ fprintf(stderr,"factor error m=%llu\n",(unsigned long long)m); exit(3);} 
    om[i] = cnt[i];
    if (cof > 1){ acc[i] += vfl(cof); om[i]++; }
    if (m==2) isp[i]=1;
    else if (!(m&1) || m<3) isp[i]=0;
    else isp[i] = (cof==m) || (cnt[i]==1 && !sq[i] && cof==1);
  }
}
typedef struct { double best, second; uint64_t arg; i128 S,H; int have; } ext_t;
static void upd_min(ext_t *e, double x, uint64_t n, i128 S, i128 H){
  if(!e->have){e->have=1;e->best=x;e->arg=n;e->S=S;e->H=H;e->second=INFINITY;return;}
  if (x < e->best){ e->second = e->best; e->best=x; e->arg=n; e->S=S; e->H=H; }
  else if (x < e->second) e->second = x;
}
static void upd_max(ext_t *e, double x, uint64_t n, i128 S, i128 H){
  if(!e->have){e->have=1;e->best=x;e->arg=n;e->S=S;e->H=H;e->second=-INFINITY;return;}
  if (x > e->best){ e->second = e->best; e->best=x; e->arg=n; e->S=S; e->H=H; }
  else if (x > e->second) e->second = x;
}
static void pr128(FILE*f, i128 x){ char b[64]; int k=63; b[k]=0; u128 y = x<0? -x : x; if(!y) b[--k]='0'; while(y){ b[--k]='0'+(int)(y%10); y/=10;} if(x<0) b[--k]='-'; fputs(b+k,f);} 
#define ND 16
static ext_t rmin[ND], rmax[ND], dmin[ND], dmax[ND];
static double sumD2[ND]; static uint64_t cntd[ND];
int main(int argc, char**argv){
  uint64_t N = strtoull(argv[1],0,10);
  uint64_t dumpN = argc>2 ? strtoull(argv[2],0,10) : 0;
  FILE *sf = NULL; uint64_t *samp=NULL; int ns=0, si=0;
  if (argc>3){ sf=fopen(argv[3],"r"); samp=malloc(8*200000); unsigned long long x; while(fscanf(sf,"%llu",&x)==1) samp[ns++]=x; fclose(sf);} 
  if (2*N+1 >= (1ULL<<38)) { fprintf(stderr,"N too large\n"); return 1; }
  uint64_t lim = (uint64_t)sqrt((double)(2*N+1)) + 2; small_primes(lim);
  const u128 v2 = ((u128)1) << (SC-1);
  i128 S=0, H=0; int64_t C=0; uint64_t piN=0; u128 sumC=0; uint64_t hashC=0; 
  uint64_t p10[ND]; p10[0]=1; for(int i=1;i<ND;i++) p10[i]=p10[i-1]*10;
  int dec=0;
  const double sc = ldexp(1.0,-SC);
  for (uint64_t L=1; L<=N; L+=BS){
    int len = (N-L+1 < BS) ? (int)(N-L+1) : BS;
    sieve_stream(L+1, 1, len, acc1, prod1, cnt1, sq1, isp1, om1);
    sieve_stream(2*L+1, 2, len, acc2, prod2, cnt2, sq2, isp2, om2);
    for(int i=0;i<len;i++){
      uint64_t n = L+i;
      /* state is S(n),H(n),C(n) */
      sumC += (u128)C; hashC = hashC*1000003ULL + (uint64_t)C;
      if (n <= dumpN){ printf("D %llu ",(unsigned long long)n); pr128(stdout,S); printf(" "); pr128(stdout,H); printf(" %lld\n",(long long)C);} 
      while (si<ns && samp[si]<n) si++;
      if (si<ns && samp[si]==n){ printf("P %llu ",(unsigned long long)n); pr128(stdout,S); printf(" "); pr128(stdout,H); printf(" %lld\n",(long long)C); si++; }
      if (n >= 100){
        while (dec+1<ND && n >= p10[dec+1]) dec++;
        int d = (n==N && n==p10[dec]) ? ND-1 : dec; /* endpoint 10^k reported separately */
        double sd = (double)S, hd=(double)H;
        double r = 2.0*sd/hd; double D = (sd - 0.5*hd)*sc;
        upd_min(&rmin[d], r, n, S, H); upd_max(&rmax[d], r, n, S, H);
        upd_min(&dmin[d], D, n, S, H); upd_max(&dmax[d], D, n, S, H);
        sumD2[d] += D*D; cntd[d]++;
      }
      /* step to n+1 */
      uint64_t m1 = n+1;
      i128 enter = isp2[i] ? 0 : (i128)acc2[i];
      int64_t ce = isp2[i] ? 0 : om2[i];
      int m1oddprime = (m1&1) && isp1[i];
      i128 leave = m1oddprime ? 0 : (i128)acc1[i];
      int64_t cl = m1oddprime ? 0 : om1[i];
      S += enter - leave; C += ce - cl;
      if (S < 0 || C < 0){ fprintf(stderr,"negative at n=%llu\n",(unsigned long long)n); return 4; }
      if (isp1[i]){ piN++; H += (m1==2) ? (i128)v2 : (i128)acc1[i]; }
    }
  }
  printf("# N=%llu pi(N+1)=%llu sumC=", (unsigned long long)N,(unsigned long long)piN); pr128(stdout,(i128)sumC); printf(" hashC=%llu\n",(unsigned long long)hashC);
  for(int d=0; d<ND; d++){ if(!rmin[d].have) continue;
    ext_t *E[4]={&rmin[d],&rmax[d],&dmin[d],&dmax[d]}; const char*nm[4]={"Rmin","Rmax","Dmin","Dmax"};
    for(int t=0;t<4;t++){ printf("X %d %s n=%llu val=%.17g second=%.17g S=",d,nm[t],(unsigned long long)E[t]->arg,E[t]->best,E[t]->second); pr128(stdout,E[t]->S); printf(" H="); pr128(stdout,E[t]->H); printf("\n"); }
    printf("M %d count=%llu meanD2=%.12g\n", d, (unsigned long long)cntd[d], sumD2[d]/cntd[d]);
  }
  return 0;
}
