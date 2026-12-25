// t675.c -- exact least squarefree-preserving shift T(N) (OEIS A401757), Erdos #675 (squarefree question)
// T(N) = least t>=1 with: for all 1<=j<=N, j squarefree <=> j+t squarefree.
// Method: (Lemma) if t is valid for N then for every prime p, r = t mod p^2 lies in
//   A_p(N) = { r : every j in [1,N] with j == -r (mod p^2) is NOT squarefree }.
// Candidates = all t in a window satisfying this for all p <= sqrt(N) (CRT for a prefix of the primes,
// table lookup for the rest) + a necessary filter with primes sqrt(N) < q <= Q1; every surviving candidate
// is then tested EXACTLY (all j) in increasing order of t.  Usage: ./t675 Nmax [Q1]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
#define PLIM 2200000
#define NMAXX 4000
static uint32_t *pr; static int npr;
static unsigned char sfs[NMAXX+1];          // small squarefree table
static void init(void){
  char *c=calloc(PLIM+1,1); pr=malloc(sizeof(uint32_t)*170000); npr=0;
  for(u64 i=2;i<=PLIM;i++){ if(!c[i]){ pr[npr++]=(uint32_t)i; for(u64 k=i*i;k<=PLIM;k+=i)c[k]=1; } }
  free(c);
  for(int j=1;j<=NMAXX;j++){ sfs[j]=1; for(int d=2;d*d<=j;d++) if(j%(d*d)==0){sfs[j]=0;break;} }
}
static u64 isqrt64(u64 x){ u64 s=(u64)sqrtl((long double)x); while(s*s>x)s--; while((s+1)*(s+1)<=x)s++; return s; }
// exact squarefree test for 1 <= x < 2^63
static int sqfree_big(u64 x){
  u64 rem=x;
  for(int i=0;i<npr;i++){ u64 p=pr[i]; if(p*p*p>rem) break;
    if(rem%p==0){ rem/=p; if(rem%p==0) return 0; } }
  if(rem==1) return 1;
  u64 s=isqrt64(rem); return s*s!=rem;
}
static int N; static int Q1=1500;
static int np_small; static int ps[64]; static unsigned char *okp[64]; static int cntA[64];
static void build_A(void){
  np_small=0;
  for(int i=0;i<npr && (int)(pr[i]*pr[i])<=N;i++){
    int p=pr[i],p2=p*p; ps[np_small]=p; okp[np_small]=realloc(okp[np_small],p2); int c=0;
    for(int r=0;r<p2;r++){ int ok=1; int j0=(p2-r)%p2; if(j0==0)j0=p2;
      for(int j=j0;j<=N;j+=p2) if(sfs[j]){ok=0;break;}
      okp[np_small][r]=ok; c+=ok; }
    cntA[np_small]=c; np_small++;
  }
}
static u64 *cand; static u64 ncand, capcand=20000000; static int overflow; static u64 nenum;
static u64 LO,HI; static int nmod;
static inline void try_t(u64 t){
  nenum++;
  for(int i=nmod;i<np_small;i++){ if(!okp[i][t%(u64)(ps[i]*ps[i])]) return; }
  for(int i=np_small;i<npr && (int)pr[i]<=Q1;i++){ u64 q2=(u64)pr[i]*pr[i]; u64 r=t%q2; if(r){ u64 j=q2-r; if(j<=(u64)N && sfs[j]) return; } }
  if(ncand<capcand) cand[ncand++]=t; else overflow=1;
}
static u64 invmod(u64 a,u64 m){ // a^{-1} mod m, gcd=1
  int64_t t0=0,t1=1; int64_t r0=(int64_t)m,r1=(int64_t)(a%m);
  while(r1){ int64_t q=r0/r1; int64_t tmp=r0-q*r1; r0=r1; r1=tmp; tmp=t0-q*t1; t0=t1; t1=tmp; }
  if(t0<0) t0+=(int64_t)m; return (u64)t0;
}
static void dfs(int i,u64 R,u64 M){
  if(overflow) return;
  if(i==nmod){
    u64 t; if(R>=LO) t=R; else { u64 k=(LO-R+M-1)/M; t=R+k*M; }
    for(; t<=HI; t+=M){ try_t(t); if(t>HI-M) break; }
    return;
  }
  u64 p2=(u64)ps[i]*ps[i]; u64 inv=invmod(M%p2,p2); u64 Rm=R%p2;
  for(u64 r=0;r<p2;r++) if(okp[i][r]){
    u64 k=((r+p2-Rm)%p2)*inv%p2;
    dfs(i+1,R+k*M,M*p2);
  }
}
static int cmpu(const void*a,const void*b){ u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y; }
static int valid_full(u64 t){
  for(int j=1;j<=N;j++) if(!sfs[j]){ if(sqfree_big(t+j)) return 0; }
  for(int j=1;j<=N;j++) if(sfs[j]){ if(!sqfree_big(t+j)) return 0; }
  return 1;
}
static u64 search(u64 tcur){
  build_A();
  u64 lo=tcur+1;
  u64 width = lo<1000000?1000000:lo;
  for(;;){
    if(lo>(((u64)1)<<62)) return 0;
    u64 hi=lo+width-1;
    // choose modulus prefix
    nmod=0; u64 M=1;
    while(nmod<np_small){ u64 p2=(u64)ps[nmod]*ps[nmod]; if((u128)M*p2>(u128)width) break; M*=p2; nmod++; }
    LO=lo; HI=hi; ncand=0; overflow=0;
    dfs(0,0,1);
    if(overflow){ width/=2; fprintf(stderr,"# overflow, shrinking width to %llu\n",(unsigned long long)width); continue; }
    qsort(cand,ncand,sizeof(u64),cmpu);
    for(u64 i=0;i<ncand;i++) if(valid_full(cand[i])) { fprintf(stderr,"#   N=%d window [%llu,%llu] nmod=%d ncand=%llu idx=%llu\n",N,(unsigned long long)lo,(unsigned long long)hi,nmod,(unsigned long long)ncand,(unsigned long long)i); return cand[i]; }
    lo=hi+1; width=lo;
  }
}
int main(int argc,char**argv){
  int Nmax=argc>1?atoi(argv[1]):200; if(argc>2)Q1=atoi(argv[2]);
  if(Nmax>NMAXX-1){fprintf(stderr,"Nmax too large\n");return 1;}
  init(); cand=malloc(sizeof(u64)*capcand);
  u64 t=0; clock_t c0=clock();
  for(N=1;N<=Nmax;N++){
    int keep = (t>=1) && (sfs[N]==sqfree_big(t+(u64)N));
    if(!keep){
      nenum=0; u64 tn=search(t);
      if(tn==0){ printf("# stop: T(%d) > 2^62\n",N); break; }
      t=tn;
      fprintf(stderr,"# JUMP N=%d T=%llu enumerated=%llu time=%.1fs\n",N,(unsigned long long)t,(unsigned long long)nenum,(double)(clock()-c0)/CLOCKS_PER_SEC);
    }
    printf("%d %llu\n",N,(unsigned long long)t); fflush(stdout);
  }
  return 0;
}
