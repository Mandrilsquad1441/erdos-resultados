/* chk454b.c -- Erdos #454, second independent program (B).
 *   M_n = min_{1<=i<n} (p_{n+i} + p_{n-i} - 2 p_n),  p_1 = 2.
 * Strict prefix records for 2 <= n <= N.
 *
 * Differences from program A (rec454a.c):
 *  - sieve: odd-only BIT array (1 bit per odd number, 1 = composite), 64-bit words,
 *    presieve pattern for 3,5,7,11 of 1155 words, extraction with ~word & ctz;
 *  - storage: ring of the low 32 bits of the primes themselves (not gaps), size 2^26;
 *    S_n(i) = (p_{n+i}-p_n) - (p_n-p_{n-i}) computed from wrap-around differences;
 *  - other radius R and table stride T (command line);
 *  - far range for candidates: sparse table only up to index N+I1, and for
 *    i > I1 the explicit lower bound of P. Dusart, "The kth prime is greater
 *    than k(ln k + ln ln k - 1) for k >= 2", Math. Comp. 68 (1999) 411-415,
 *        p_k >= k (ln k + ln ln k - 1)   (k >= 2),
 *    together with p_1 = 2, checked on an adaptive grid using only
 *    the monotonicity of k -> p_k.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WB 16384u                 /* words per segment: 16384*64 odd numbers */
#define LRB 26
#define LMASK ((1u<<LRB)-1)

static void fatal(const char *m){ printf("FATAL %s\n",m); fprintf(stderr,"FATAL %s\n",m); exit(2); }
static uint32_t *P; static int NP;        /* odd primes up to sqrt */
static uint32_t *lowring;                  /* low 32 bits of p_k at k & LMASK */
static uint64_t *sparse; static uint64_t TB, KMAX;

typedef struct { uint64_t n, p; int64_t m; uint64_t at; } cd_t;

static void tostr128(unsigned __int128 v, char *o){ char t[50]; int l=0; do { t[l++]='0'+(int)(v%10); v/=10; } while(v); for(int j=0;j<l;j++) o[j]=t[l-1-j]; o[l]=0; }

/* list the primes in the closed interval [x,y] by trial with the sieve primes (segment sieve) */
static uint64_t *interval_primes(uint64_t x, uint64_t y, size_t *cnt){
  size_t L=(size_t)(y-x+1); char *c=calloc(L,1);
  for(int t=-1;t<NP;t++){
    uint64_t q = (t<0)?2:P[t]; if(q*q>y) break;
    uint64_t m=(x/q)*q; if(m<x) m+=q; if(m<q*q) m=q*q;
    for(;m<=y;m+=q) c[m-x]=1;
  }
  size_t k=0; for(size_t j=0;j<L;j++) if(!c[j] && x+j>=2) k++;
  uint64_t *o=malloc(sizeof(uint64_t)*(k+1)); size_t z=0;
  for(size_t j=0;j<L;j++) if(!c[j] && x+j>=2) o[z++]=x+j;
  free(c); *cnt=k; return o;
}

/* Dusart (1999) lower bound for p_k, k >= 2; reduced by a safety margin against rounding */
static long double dus(uint64_t k){
  long double K=(long double)k, l=logl(K), ll=logl(l);
  long double v=K*(l+ll-1.0L);
  return v - 1e-6L*v - 10.0L;
}
static long double plow(uint64_t k){   /* valid lower bound for p_k, k>=1 (p_k >= 2 always) */
  long double b=2.0L;
  if(k>=2){ long double d=dus(k); if(d>b) b=d; }
  return b;
}

int main(int argc, char **argv){
  if(argc<5){ fprintf(stderr,"usage: %s N R TB I1\n",argv[0]); return 1; }
  uint64_t N=strtoull(argv[1],0,10), R=strtoull(argv[2],0,10); TB=strtoull(argv[3],0,10); uint64_t I1=strtoull(argv[4],0,10);
  if(2*R+4 >= (1ull<<LRB)) fatal("R too big");
  if(I1>=N || R>=I1) fatal("need R < I1 < N");
  KMAX=N+I1;                                   /* primes p_1..p_KMAX */
  long double lk=logl((long double)KMAX);
  uint64_t X=(uint64_t)((long double)KMAX*(lk+logl(lk)))+100;   /* > p_KMAX */
  uint64_t r=(uint64_t)sqrtl((long double)X)+1; while(r*r<=X) r++;
  { uint8_t *z=calloc(r+1,1); P=malloc(sizeof(uint32_t)*r); NP=0;
    for(uint64_t a=3;a<=r;a+=2) if(!z[a]){ P[NP++]=(uint32_t)a; for(uint64_t b=a*a;b<=r;b+=2*a) z[b]=1; } free(z); }
  lowring=malloc(sizeof(uint32_t)*(1ull<<LRB));
  uint64_t nsp=KMAX/TB+2; sparse=calloc(nsp,sizeof(uint64_t));
  if(!lowring||!sparse) fatal("alloc");
  /* presieve pattern: bit j of word w <-> odd number 2*(64w+j)+1 ; mark multiples of 3,5,7,11 */
  const int PW=1155; uint64_t *pat=calloc(PW,8);
  for(int w=0;w<PW;w++) for(int j=0;j<64;j++){ uint64_t o=2*(64*(uint64_t)w+j)+1; if(o%3==0||o%5==0||o%7==0||o%11==0) pat[w]|=1ull<<j; }
  int fi=0; while(P[fi]<=11) fi++;
  uint64_t *nx=malloc(sizeof(uint64_t)*NP);
  for(int t=fi;t<NP;t++) nx[t]=((uint64_t)P[t]*P[t])/2;   /* odd index of p^2 */
  uint64_t *bits=malloc(8*WB);

  uint64_t k=0;                 /* number of primes produced so far */
  unsigned __int128 tot=0;      /* sum of primes */
  uint64_t fnv=1469598103934665603ull, last=0;
  uint64_t c=2, pc=3;           /* next center, p_c */
  int64_t H=INT64_MIN; uint64_t Hn=0; uint64_t wmax=0;
  cd_t *cd=NULL; size_t ncd=0, ccd=0;
  uint64_t milestone=10; time_t t0=time(NULL);
  printf("chk454b N=%llu R=%llu TB=%llu I1=%llu X=%llu\n",(unsigned long long)N,(unsigned long long)R,(unsigned long long)TB,(unsigned long long)I1,(unsigned long long)X); fflush(stdout);

  /* emit prime 2 */
  #define EMIT(q) do{ uint64_t _q=(q); k++; lowring[k&LMASK]=(uint32_t)_q; tot+=_q; \
      if(k>=2){ fnv=(fnv^(_q-last))*1099511628211ull; } last=_q; \
      if(k%TB==0) sparse[k/TB]=_q; \
      if(k==milestone){ char s_[60]; tostr128(tot,s_); printf("prime #%llu = %llu ; sum of the first %llu primes = %s\n",(unsigned long long)k,(unsigned long long)_q,(unsigned long long)k,s_); fflush(stdout); milestone*=10; } \
    }while(0)
  EMIT(2);
  uint64_t oddmax=(X-1)/2;      /* odd numbers 1..2*oddmax+1 */
  int fin=0;
  for(uint64_t seg0=0; seg0<=oddmax && !fin; seg0+=64ull*WB){
    uint64_t w0=seg0/64;
    for(uint32_t w=0;w<WB;w++) bits[w]=pat[(w0+w)%PW];
    if(seg0==0){ bits[0]|=1ull; bits[0]&=~((1ull<<1)|(1ull<<2)|(1ull<<3)|(1ull<<5)); } /* 1 composite-ish; 3,5,7,11 prime */
    uint64_t seg1=seg0+64ull*WB;
    for(int t=fi;t<NP;t++){
      uint64_t j=nx[t]; if(j>=seg1) continue; uint64_t q=P[t];
      for(;j<seg1;j+=q){ uint64_t o=j-seg0; bits[o>>6]|=1ull<<(o&63); }
      nx[t]=j;
    }
    for(uint32_t w=0;w<WB && !fin;w++){
      uint64_t free_=~bits[w];
      while(free_ && !fin){
        int b=__builtin_ctzll(free_); free_&=free_-1;
        uint64_t oi=seg0+64ull*w+b; if(oi>oddmax){ fin=1; break; }
        uint64_t q=2*oi+1;
        EMIT(q);
        /* centers: c ready once p_{c+R} known */
        while(c<=N && k>=c+R){
          uint64_t top=(c-1<R)?c-1:R;
          uint32_t lc=lowring[c&LMASK];
          int64_t best=INT64_MAX; uint64_t at=0, i;
          int ok=0;
          for(i=1;i<=top;i++){
            uint32_t up=lowring[(c+i)&LMASK]-lc, dn=lc-lowring[(c-i)&LMASK];
            int64_t s=(int64_t)up-(int64_t)dn;
            if(s<best){best=s;at=i;}
            if(s<=H){ ok=1; break; }
          }
          if(ok){ if(i>wmax) wmax=i; }
          else if(c-1<=R){ H=best; Hn=c; printf("RECORD %llu %llu %lld %llu (complete scan inside ring)\n",(unsigned long long)c,(unsigned long long)pc,(long long)best,(unsigned long long)at); fflush(stdout); }
          else { if(ncd==ccd){ ccd=ccd?ccd*2:256; cd=realloc(cd,ccd*sizeof(cd_t)); } cd[ncd++]=(cd_t){c,pc,best,at}; }
          c++; pc += (uint32_t)(lowring[c&LMASK]-lc);
        }
        if(k==KMAX) fin=2;
      }
    }
  }
  if(fin!=2) fatal("sieve stopped before p_KMAX");
  { char s_[60]; tostr128(tot,s_);
    printf("stream: %llu primes, last %llu, sum %s, fnv(gaps up to p_KMAX)=%016llx; centers to %llu; candidates %zu; max witness radius %llu; H=%lld at %llu; %lds\n",
      (unsigned long long)k,(unsigned long long)last,s_,(unsigned long long)fnv,(unsigned long long)(c-1),ncd,(unsigned long long)wmax,(long long)H,(unsigned long long)Hn,(long)(time(NULL)-t0)); fflush(stdout); }

  /* candidates */
  uint64_t *first=NULL; size_t nfirst=0;
  for(size_t z=0;z<ncd;z++){
    cd_t q=cd[z];
    if(q.m<=H) continue;
    uint64_t n=q.n, pn=q.p; int64_t best=q.m; uint64_t at=q.at; uint64_t nref=0, ncell=0;
    /* (1) R < i <= min(I1,n-1): sparse table cells */
    uint64_t hiI=(I1<n-1)?I1:n-1;
    uint64_t i=R+1;
    while(i<=hiI){
      uint64_t up=n+i, dn=n-i;
      uint64_t ju=up/TB, jd=dn/TB;
      uint64_t e1=(ju+1)*TB-n-1;          /* last i with (n+i)/TB == ju */
      uint64_t e2=n-jd*TB;                /* last i with (n-i)/TB == jd */
      uint64_t e=e1<e2?e1:e2; if(e>hiI) e=hiI;
      uint64_t lu=sparse[ju], ld=(jd==0)?2:sparse[jd];
      if(ju==0 || (jd>0 && sparse[jd]==0) || sparse[ju]==0) fatal("sparse range");
      int64_t lb=(int64_t)lu+(int64_t)ld-2*(int64_t)pn;
      ncell++;
      if(lb<=best){
        nref++;
        if((ju+1)*TB>KMAX || (jd+1)*TB>KMAX) fatal("refinement outside table");
        /* exact values: primes with indices ju*TB .. ju*TB+TB and jd*TB .. jd*TB+TB */
        size_t cu,cdn; uint64_t *U=interval_primes(sparse[ju],sparse[ju+1],&cu);
        if(cu!=TB+1) fatal("U count");
        uint64_t *D;
        if(jd>0){ D=interval_primes(sparse[jd],sparse[jd+1],&cdn); if(cdn!=TB+1) fatal("D count"); }
        else { if(!first){ first=interval_primes(2,sparse[1],&nfirst); if(nfirst!=TB) fatal("first"); } D=NULL; }
        for(uint64_t ii=i;ii<=e;ii++){
          uint64_t a=U[(n+ii)-ju*TB];
          uint64_t b= D? D[(n-ii)-jd*TB] : first[(n-ii)-1];
          int64_t s=(int64_t)a+(int64_t)b-2*(int64_t)pn;
          if(s<best){best=s;at=ii;}
        }
        free(U); if(D) free(D);
      }
      i=e+1;
    }
    /* (2) I1 < i <= n-1: Dusart grid.  For i in [u,v]:  p_{n+i} >= p_{n+u} >= plow(n+u),
           p_{n-i} >= p_{n-v} >= plow(n-v). */
    uint64_t steps=0; int okD=1;
    if(n-1>I1){
      uint64_t u=I1+1, w=1u<<20;
      while(u<=n-1){
        uint64_t v=u+w-1; if(v>n-1) v=n-1;
        long double lb=plow(n+u)+plow(n-v)-2.0L*(long double)pn;
        if(lb > (long double)best + 1.0L){ steps++; u=v+1; if(w< (1ull<<40)) w*=2; }
        else { if(w==1){ okD=0; break; } w/=2; }
      }
    }
    if(!okD){ printf("candidate %llu: Dusart grid failed\n",(unsigned long long)n); fatal("increase I1"); }
    printf("candidate n=%llu p=%llu m_R=%lld cells=%llu refined=%llu dusart_steps=%llu -> M=%lld at i=%llu (H=%lld)\n",
      (unsigned long long)n,(unsigned long long)pn,(long long)q.m,(unsigned long long)ncell,(unsigned long long)nref,(unsigned long long)steps,(long long)best,(unsigned long long)at,(long long)H);
    if(best>H){ H=best; Hn=n; printf("RECORD %llu %llu %lld %llu (candidate; table cells + Dusart tail)\n",(unsigned long long)n,(unsigned long long)pn,(long long)best,(unsigned long long)at); }
    fflush(stdout);
  }
  printf("END N=%llu max M_n = %lld first at n=%llu ; %lds\n",(unsigned long long)N,(long long)H,(unsigned long long)Hn,(long)(time(NULL)-t0));
  return 0;
}
