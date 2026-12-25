// rec454a.c -- Erdos #454: exact strict prefix records of
//   M_n = min_{1<=i<n} (p_{n+i} + p_{n-i} - 2 p_n),   p_1 = 2,
// for 2 <= n <= N.  Program A (gaps in a ring buffer + sparse prime table).
//
// Method.
//  * Odd-only byte segmented sieve generates p_1, p_2, ..., p_{2N} in order.
//  * Gaps g_k = p_{k+1}-p_k are kept in a ring of 2^RB entries (uint16).
//  * Center n is processed as soon as g_{n+R-1} is known.  Walk
//        S_n(i) = sum_{r=1}^{i} (g_{n+r-1} - g_{n-r}),  i = 1..min(R,n-1),
//    stop at the first i with S_n(i) <= H (H = largest record value confirmed
//    so far): then n is certainly not a strict record.
//  * If no such i <= min(R,n-1):
//      - if n-1 <= R the walk covered every i < n, so M_n = min found, exact;
//        n is a strict record; H := M_n.
//      - otherwise n is a "candidate": store (n, p_n, m_R = min_{i<=R} S_n(i)).
//    (While candidates are pending H is not raised; this is safe: any witness
//     S_n(i) <= H_low <= true prefix maximum proves n is not a record.)
//  * Every T-th prime p_{jT} is stored (sparse table) up to index 2N.
//  * Post-processing of candidates in increasing n with the true running H:
//      if m_R <= H: not a record.
//      else, for R < i < n, lower-bound S_n(i) on cells where
//        floor((n+i)/T) and floor((n-i)/T) are constant:
//        S_n(i) >= p_{a} + p_{b} - 2p_n, a = T*floor((n+i)/T), b = T*floor((n-i)/T)
//        (p_0 := 2 as a lower bound for p_{n-i}); cells whose bound is <= m_R are
//        recomputed exactly by sieving the two short intervals.  Then
//        M_n = min(m_R, exact values on refined cells) is exact.
// Output: one line per record, checkpoints, fingerprints.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SEGB (1u<<19)          /* odd numbers per sieve segment */
#define RB 27                  /* ring size 2^27 gaps */
#define RMASK ((1ull<<RB)-1)

static uint32_t *sp; static int ns;      /* odd sieving primes */
static uint16_t *ring;
static uint64_t *tab; static uint64_t ntab;
static uint64_t T;

typedef struct { uint64_t n, pn; int64_t mR; uint64_t argR; } cand_t;
static cand_t *cands; static size_t ncand=0, capcand=0;

static void die(const char*m){ fprintf(stderr,"FATAL: %s\n",m); printf("FATAL: %s\n",m); exit(1); }
static void u128str(unsigned __int128 v, char *o){ char t[64]; int l=0; if(!v) t[l++]='0'; while(v){ t[l++]='0'+(int)(v%10); v/=10; } for(int j=0;j<l;j++) o[j]=t[l-1-j]; o[l]=0; }
static uint64_t Kglob;

/* primes in [x,y] (x,y >= 2) by direct sieve with sp[] ; returns count, fills out */
static size_t primes_in(uint64_t x, uint64_t y, uint64_t *out, size_t cap){
  uint64_t len=y-x+1; uint8_t *b=malloc(len); memset(b,1,len);
  for(uint64_t v=x; v<=y && v<2; v++) b[v-x]=0;
  // even numbers
  for(uint64_t v=(x%2==0?x:x+1); v<=y; v+=2) if(v!=2) b[v-x]=0;
  for(int t=0;t<ns;t++){ uint64_t p=sp[t]; if(p*p>y) break;
    uint64_t s=((x+p-1)/p)*p; if(s<p*p) s=p*p;
    for(uint64_t v=s; v<=y; v+=p) b[v-x]=0; }
  size_t c=0; for(uint64_t k=0;k<len;k++) if(b[k]){ if(c>=cap) die("primes_in cap"); out[c++]=x+k; }
  free(b); return c;
}
/* the primes p_a, p_{a+1}, ..., p_{a+T} (T+1 values), using tab[a/T], tab[a/T+1] */
static void block_primes(uint64_t a, uint64_t *out){
  // a is a multiple of T, a>=T ; a+T <= 2N
  if(a<T || a+T>Kglob) die("block_primes: block outside table");
  uint64_t x=tab[a/T], y=tab[a/T+1];
  size_t c=primes_in(x,y,out,T+1);
  if(c!=T+1 || out[0]!=x || out[T]!=y) die("block_primes mismatch");
}

int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage: %s N T R\n",argv[0]); return 1; }
  uint64_t N=strtoull(argv[1],0,10); T=strtoull(argv[2],0,10); uint64_t R=strtoull(argv[3],0,10);
  if(2*R+2 > (1ull<<RB)) die("R too large for ring");
  if(N<=R+2) die("need N > R+2");
  uint64_t K=2*N;                         /* need p_1..p_K */
  Kglob=K;
  double lk=log((double)K);
  uint64_t LIMIT=(uint64_t)((double)K*(lk+log(lk)))+1000;  /* p_k < k(ln k+lnln k), k>=6 */
  uint64_t sq=(uint64_t)sqrtl((long double)LIMIT)+2;
  { char *sm=calloc(sq+1,1); sp=malloc(sizeof(uint32_t)*(sq/2+100)); ns=0;
    for(uint64_t i=2;i<=sq;i++) if(!sm[i]){ if(i>2) sp[ns++]=(uint32_t)i; for(uint64_t j=i*i;j<=sq;j+=i) sm[j]=1; }
    free(sm); }
  ntab=K/T+2; tab=calloc(ntab,sizeof(uint64_t)); ring=calloc(1ull<<RB,sizeof(uint16_t));
  if(!tab||!ring) die("alloc");
  tab[0]=2;   /* lower bound used for p_{n-i} when floor((n-i)/T)=0 */
  const int PER=3*5*7*11*13;
  uint8_t *pat=malloc(PER+SEGB+64); memset(pat,1,PER+SEGB+64);
  int smallp[5]={3,5,7,11,13};
  for(int t=0;t<5;t++){int p=smallp[t]; for(int j=0;j<PER+(int)SEGB+64;j++) if(((2*(uint64_t)j+1)%p)==0) pat[j]=0;}
  int first=0; while(sp[first]<17) first++;
  uint64_t *nxt=malloc(sizeof(uint64_t)*ns);
  for(int t=first;t<ns;t++){ uint64_t p=sp[t]; nxt[t]=(p*p-1)/2; }
  uint8_t *seg=aligned_alloc(64,SEGB);

  /* stream state */
  uint64_t k=1, prev=2;           /* p_1=2 */
  unsigned __int128 sum=2; uint64_t fnv=1469598103934665603ull; /* fnv over gaps g_1.. */
  uint64_t n=2, pn=3;             /* next center to process, its prime (p_2 = 3) */
  int64_t H=-1000000; uint64_t Hn=0;
  uint64_t maxgap=0, maxwit=0, nwit1=0;
  uint64_t nextchk=10;
  time_t t0=time(NULL);
  uint64_t maxodd=(LIMIT-1)/2; int done=0;
  printf("rec454a N=%llu T=%llu R=%llu LIMIT=%llu\n",(unsigned long long)N,(unsigned long long)T,(unsigned long long)R,(unsigned long long)LIMIT);
  fflush(stdout);
  for(uint64_t lo=0; lo<=maxodd && !done; lo+=SEGB){
    uint64_t len=SEGB; if(lo+len>maxodd+1) len=maxodd+1-lo;
    memcpy(seg, pat+(lo%PER), len);
    if(lo==0){ seg[0]=0; for(int t=0;t<5;t++) seg[(smallp[t]-1)/2]=1; }
    uint64_t hi=lo+len;
    for(int t=first;t<ns;t++){ uint64_t j=nxt[t]; if(j>=hi) continue; uint64_t p=sp[t]; uint8_t *s=seg-lo; for(;j<hi;j+=p) s[j]=0; nxt[t]=j; }
    uint64_t base=2*lo+1;
    for(uint64_t q8=0;q8<len && !done;q8+=8){
      uint64_t w=0; if(q8+8<=len) memcpy(&w,seg+q8,8); else { for(uint64_t z=q8;z<len;z++) if(seg[z]) w|=0xFFull<<(8*(z-q8)); }
      while(w && !done){
        int b=__builtin_ctzll(w)>>3; w&=~(0xFFull<<(8*b));
        uint64_t q=base+2*(q8+b);
        /* new prime q = p_{k+1} */
        uint64_t g=q-prev; if(g>65535) die("gap overflow");
        ring[k & RMASK]=(uint16_t)g;             /* g_k */
        if(g>maxgap) maxgap=g;
        fnv=(fnv^g)*1099511628211ull;
        k++; prev=q; sum+=q;
        if(k%T==0) tab[k/T]=q;
        if(k==nextchk){ char sb[64]; u128str(sum,sb); printf("p_%llu = %llu  sum(p_1..p_k)=%s\n",(unsigned long long)k,(unsigned long long)q,sb); fflush(stdout); nextchk*=10; }
        /* process center n if g_{n+R-1} known, i.e. k-1 >= n+R-1 */
        while(n<=N && k>=n+R){
          uint64_t imax = (n-1<R)? n-1 : R;
          int64_t S=0, mn=INT64_MAX; uint64_t am=0; uint64_t i;
          int wit=0;
          for(i=1;i<=imax;i++){
            S += (int64_t)ring[(n+i-1)&RMASK] - (int64_t)ring[(n-i)&RMASK];
            if(S<mn){ mn=S; am=i; }
            if(S<=H){ wit=1; break; }
          }
          if(wit){ if(i==1) nwit1++; if(i>maxwit) maxwit=i; }
          else if(n-1<=R){
            H=mn; Hn=n;
            printf("record n=%llu p_n=%llu M_n=%lld argmin_i=%llu [exact in-ring]\n",(unsigned long long)n,(unsigned long long)pn,(long long)mn,(unsigned long long)am);
            fflush(stdout);
          } else {
            if(ncand==capcand){ capcand=capcand?2*capcand:1024; cands=realloc(cands,capcand*sizeof(cand_t)); }
            cands[ncand++] = (cand_t){n,pn,mn,am};
          }
          pn += ring[n & RMASK];   /* p_{n+1} = p_n + g_n */
          n++;
        }
        if(k==K) done=1;
      }
    }
  }
  if(!done) die("sieve ended before p_K");
  { char sb[64]; u128str(sum,sb);
  printf("stream done: p_%llu = %llu, sum(p_1..p_K)=%s, fnv(g_1..g_{K-1})=%016llx, maxgap=%llu\n",
    (unsigned long long)k,(unsigned long long)prev,sb,(unsigned long long)fnv,(unsigned long long)maxgap); }
  printf("centers processed up to n=%llu; witnessed at i=1: %llu; max witness radius %llu; candidates %zu; H_low=%lld (n=%llu); time %lds\n",
    (unsigned long long)(n-1),(unsigned long long)nwit1,(unsigned long long)maxwit,ncand,(long long)H,(unsigned long long)Hn,(long)(time(NULL)-t0));
  fflush(stdout);
  /* post-processing */
  uint64_t *A=malloc(sizeof(uint64_t)*(T+1)), *B=malloc(sizeof(uint64_t)*(T+1));
  uint64_t nref=0;
  for(size_t c=0;c<ncand;c++){
    cand_t *C=&cands[c];
    if(C->mR<=H) continue;   /* witness within R */
    uint64_t nn=C->n, p=C->pn; int64_t best=C->mR; uint64_t arg=C->argR; uint64_t cells=0, refined=0;
    uint64_t i=R+1;
    while(i<=nn-1){
      uint64_t a=((nn+i)/T)*T, b=((nn-i)/T)*T;
      uint64_t ia=a+T-nn;          /* first i with floor((n+i)/T) larger */
      uint64_t ib=nn-b+1;          /* first i with n-i < b */
      uint64_t iend=(ia<ib?ia:ib)-1; if(iend>nn-1) iend=nn-1;
      int64_t lb=(int64_t)tab[a/T]+(int64_t)tab[b/T]-2*(int64_t)p;
      cells++;
      if(lb<=best){
        /* exact recomputation on [i, iend] */
        refined++;
        block_primes(a,A);                 /* A[j] = p_{a+j} */
        int haveB = (b>=T);
        if(haveB) block_primes(b,B);
        for(uint64_t ii=i; ii<=iend; ii++){
          uint64_t pp=A[nn+ii-a];
          uint64_t pm;
          if(haveB) pm=B[nn-ii-b];
          else { /* n-ii < T : compute p_{n-ii} directly from the start */
            static uint64_t *Z=NULL; static size_t zc=0;
            if(!Z){ Z=malloc(sizeof(uint64_t)*(T+2)); zc=primes_in(2, tab[1], Z, T+2); if(zc!=T||Z[T-1]!=tab[1]) die("Z"); }
            pm=Z[nn-ii-1];
          }
          int64_t v=(int64_t)pp+(int64_t)pm-2*(int64_t)p;
          if(v<best){ best=v; arg=ii; }
        }
      }
      i=iend+1;
    }
    nref+=refined;
    printf("candidate n=%llu p_n=%llu m_R=%lld cells=%llu refined=%llu -> M_n=%lld argmin=%llu (H before=%lld)\n",
      (unsigned long long)nn,(unsigned long long)p,(long long)C->mR,(unsigned long long)cells,(unsigned long long)refined,(long long)best,(unsigned long long)arg,(long long)H);
    if(best>H){ H=best; Hn=nn;
      printf("record n=%llu p_n=%llu M_n=%lld argmin_i=%llu [candidate, far range certified]\n",(unsigned long long)nn,(unsigned long long)p,(long long)best,(unsigned long long)arg); }
    fflush(stdout);
  }
  printf("DONE N=%llu max_{2<=n<=N} M_n = %lld first at n=%llu ; candidates %zu ; refined cells %llu ; total time %lds\n",
    (unsigned long long)N,(long long)H,(unsigned long long)Hn,ncand,(unsigned long long)nref,(long)(time(NULL)-t0));
  return 0;
}
