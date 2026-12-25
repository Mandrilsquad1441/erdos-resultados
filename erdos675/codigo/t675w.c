// t675w.c -- exact least squarefree-preserving shift T(N) (OEIS A401757), 128-bit version.
// T(N) = least t>=1 such that for all 1<=j<=N: j squarefree <=> j+t squarefree.
// Lemma used: if t is valid for N and p is prime, then r = t mod p^2 lies in
//   A_p(N) = { r : every j in [1,N] with j == -r (mod p^2) is NOT squarefree }.
// Candidates in a window = all t with t mod p^2 in A_p(N) for all p <= sqrt(N) (CRT over a prefix of
// those primes, table lookup for the others), thinned by a necessary filter with primes sqrt(N)<q<=Q1.
// Every surviving candidate is tested EXACTLY for all j, in increasing order of t; the first valid one
// is T(N).  Exact squarefree test: trial division by all primes p with p^3 <= remaining cofactor, then
// the cofactor (1, prime, prime^2 or product of two primes) is squarefree iff it is not a perfect square.
// Usage: ./t675w Nmax [Q1]     (stops when T would exceed TLIM = 8e21, the range covered by PLIM)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
#define PLIM 20000100u
#define NMAXX 6000
static uint32_t *pr; static int npr; static u64 *pw64; // 2^64 mod p
static unsigned char sfs[NMAXX+1];
static u128 TLIM;
static void pr128(FILE*f,u128 x){ char b[50]; int i=49; b[i]=0; if(x==0){b[--i]='0';} while(x){ b[--i]='0'+(int)(x%10); x/=10; } fputs(b+i,f); }
static void init(void){
  char *c=calloc(PLIM+1,1); pr=malloc(sizeof(uint32_t)*1400000); npr=0;
  for(u64 i=2;i<=PLIM;i++){ if(!c[i]){ pr[npr++]=(uint32_t)i; for(u64 k=i*i;k<=PLIM;k+=i)c[k]=1; } }
  free(c);
  pw64=malloc(sizeof(u64)*npr);
  for(int i=0;i<npr;i++){ u64 p=pr[i]; pw64[i]=(u64)((((u128)1)<<64)%p); }
  for(int j=1;j<=NMAXX;j++){ sfs[j]=1; for(int d=2;d*d<=j;d++) if(j%(d*d)==0){sfs[j]=0;break;} }
  TLIM=(u128)8000000000000ULL*1000000000ULL; // 8e21 < PLIM^3
}
static u128 isqrt128(u128 x){ u128 s=(u128)sqrtl((long double)x); while(s*s>x)s--; while((s+1)*(s+1)<=x)s++; return s; }
// exact squarefree test, 1 <= x <= PLIM^3
static int sqfree_big(u128 x){
  u128 rem=x;
  for(int i=0;i<npr;i++){ u64 p=pr[i]; if((u128)p*p*p>rem) break;
    u64 hi=(u64)(rem>>64), lo=(u64)rem; u64 r;
    if(hi==0) r=lo%p; else r=((hi%p)*pw64[i]+lo%p)%p;
    if(r==0){ rem/=p; if(rem%p==0) return 0; } }
  if(rem==1) return 1;
  { u64 pl=pr[npr-1]; if((u128)pl*pl*pl<rem){ fprintf(stderr,"FATAL: prime table too small\n"); exit(2);} }
  u128 s=isqrt128(rem); return s*s!=rem;
}
static int N; static int Q1=20000;
static int np_small; static int ps[64]; static unsigned char *okp[64];
static u64 q2tab[4000], q2pw[4000]; static int nq;   // filter primes sqrt(N)<q<=Q1: q^2 and 2^64 mod q^2
static u64 p2pw[64];
static void build_A(void){
  np_small=0; int i;
  for(i=0;i<npr && (int)(pr[i]*pr[i])<=N;i++){
    int p=pr[i],p2=p*p; ps[np_small]=p; okp[np_small]=realloc(okp[np_small],p2);
    for(int r=0;r<p2;r++){ int ok=1; int j0=(p2-r)%p2; if(j0==0)j0=p2;
      for(int j=j0;j<=N;j+=p2) if(sfs[j]){ok=0;break;}
      okp[np_small][r]=ok; }
    p2pw[np_small]=(u64)((((u128)1)<<64)%(u64)p2);
    np_small++;
  }
  nq=0;
  for(;i<npr && (int)pr[i]<=Q1 && nq<4000;i++){ u64 q2=(u64)pr[i]*pr[i]; q2tab[nq]=q2; q2pw[nq]=(u64)((((u128)1)<<64)%q2); nq++; }
}
static inline u64 mod_small(u128 t,u64 m,u64 pw){ // m < 2^32
  u64 hi=(u64)(t>>64), lo=(u64)t; if(hi==0) return lo%m; return ((hi%m)*pw+lo%m)%m; }
static u128 *cand; static u64 ncand, capcand=8000000; static int overflow; static u64 nenum;
static u128 LO,HI; static int nmod;
static inline void try_t(u128 t){
  nenum++;
  for(int i=nmod;i<np_small;i++){ if(!okp[i][mod_small(t,(u64)(ps[i]*ps[i]),p2pw[i])]) return; }
  for(int i=0;i<nq;i++){ u64 q2=q2tab[i]; u64 r=mod_small(t,q2,q2pw[i]); if(r){ u64 j=q2-r; if(j<=(u64)N && sfs[j]) return; } }
  if(ncand<capcand) cand[ncand++]=t; else overflow=1;
}
static u64 invmod(u64 a,u64 m){
  int64_t t0=0,t1=1; int64_t r0=(int64_t)m,r1=(int64_t)(a%m);
  while(r1){ int64_t q=r0/r1; int64_t tmp=r0-q*r1; r0=r1; r1=tmp; tmp=t0-q*t1; t0=t1; t1=tmp; }
  if(t0<0) t0+=(int64_t)m; return (u64)t0;
}
static void dfs(int i,u128 R,u128 M){
  if(overflow) return;
  if(i==nmod){
    u128 t; if(R>=LO) t=R; else { u128 k=(LO-R+M-1)/M; t=R+k*M; }
    for(; t<=HI; t+=M) try_t(t);
    return;
  }
  u64 p2=(u64)ps[i]*ps[i]; u64 inv=invmod((u64)(M%p2),p2); u64 Rm=(u64)(R%p2);
  for(u64 r=0;r<p2;r++) if(okp[i][r]){
    u64 k=((r+p2-Rm)%p2)*inv%p2;
    dfs(i+1,R+(u128)k*M,M*p2);
  }
}
static int cmpu(const void*a,const void*b){ u128 x=*(const u128*)a,y=*(const u128*)b; return x<y?-1:x>y; }
static int valid_full(u128 t){
  for(int j=1;j<=N;j++) if(!sfs[j]){ if(sqfree_big(t+j)) return 0; }
  for(int j=1;j<=N;j++) if(sfs[j]){ if(!sqfree_big(t+j)) return 0; }
  return 1;
}
static u128 search(u128 tcur){
  build_A();
  u128 lo=tcur+1;
  u128 width = lo<1000000?1000000:lo;
  for(;;){
    if(lo>TLIM) return 0;
    u128 hi=lo+width-1; if(hi>TLIM) hi=TLIM;
    nmod=0; u128 M=1;
    while(nmod<np_small){ u64 p2=(u64)ps[nmod]*ps[nmod]; if(M*p2>width) break; M*=p2; nmod++; }
    LO=lo; HI=hi; ncand=0; overflow=0;
    dfs(0,0,1);
    if(overflow){ width/=2; fprintf(stderr,"# overflow, shrinking width\n"); continue; }
    qsort(cand,ncand,sizeof(u128),cmpu);
    for(u64 i=0;i<ncand;i++) if(valid_full(cand[i])) { fprintf(stderr,"#   N=%d nmod=%d ncand=%llu idx=%llu\n",N,nmod,(unsigned long long)ncand,(unsigned long long)i); return cand[i]; }
    lo=hi+1; width=lo;
  }
}
int main(int argc,char**argv){
  int Nmax=argc>1?atoi(argv[1]):200; if(argc>2)Q1=atoi(argv[2]);
  if(Nmax>NMAXX-1){fprintf(stderr,"Nmax too large\n");return 1;}
  init(); cand=malloc(sizeof(u128)*capcand);
  u128 t=0; time_t c0=time(0);
  for(N=1;N<=Nmax;N++){
    int keep = (t>=1) && (sfs[N]==sqfree_big(t+(u128)N));
    if(!keep){
      nenum=0; u128 tn=search(t);
      if(tn==0){ printf("# stop: T(%d) > 8e21\n",N); break; }
      t=tn;
      fprintf(stderr,"# JUMP N=%d T=",N); pr128(stderr,t); fprintf(stderr," enumerated=%llu time=%lds\n",(unsigned long long)nenum,(long)(time(0)-c0)); fflush(stderr);
    }
    printf("%d ",N); pr128(stdout,t); printf("\n"); fflush(stdout);
  }
  return 0;
}
