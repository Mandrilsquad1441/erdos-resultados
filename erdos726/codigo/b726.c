/* b726.c -- Program B for Erdos #726 (independent implementation).
   Weights w_p = floor(2^100 / p) (exact integer division), error tracked by counting terms:
     2^100*S(n) in [A(n), A(n)+C(n)],   2^100*H(n) in [B(n), B(n)+pi(n)-1]  (p=2 exact).
   A(n), C(n) updated through enter/leave events: p enters at n+1 when p | 2n+1 (p != 2n+1),
   p leaves at n+1 when p | n+1 (p odd, p != n+1).
   Factorisation by trial division of each element by the sieving primes that hit it. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef unsigned __int128 U;
#define SEG 32768
static const U Q = ((U)1)<<100;
static uint64_t *P; static int NP; static char *isc; static uint64_t LIM;
static void mkprimes(uint64_t lim){
  LIM=lim; isc = malloc(lim+1); memset(isc,1,lim+1); isc[0]=isc[1]=0;
  for(uint64_t i=2;i*i<=lim;i++) if(isc[i]) for(uint64_t j=i*i;j<=lim;j+=i) isc[j]=0;
  NP=0; for(uint64_t i=3;i<=lim;i++) if(isc[i]) NP++;
  P = malloc(8*NP); int k=0; for(uint64_t i=3;i<=lim;i++) if(isc[i]) P[k++]=i;
}
typedef struct { U W[SEG]; uint64_t rem[SEG]; uint8_t om[SEG]; uint8_t prime[SEG]; } blk_t;
static blk_t B1, B2;
/* fill block for numbers x_j = first + step*j, j<cnt  (step 1, or step 2 with first odd) */
static void fill(blk_t *b, uint64_t first, uint64_t step, int cnt){
  uint64_t last = first + step*(uint64_t)(cnt-1);
  for(int j=0;j<cnt;j++){ uint64_t x = first+step*j; while(!(x&1)) x>>=1; b->rem[j]=x; b->W[j]=0; b->om[j]=0; }
  for(int k=0;k<NP;k++){
    uint64_t p=P[k]; if(p*p>last) break;
    /* smallest j>=0 with p | first+step*j */
    uint64_t j0;
    if(step==1){ uint64_t r=first%p; j0 = r? p-r:0; }
    else { /* first+2j == 0 mod p ; try j = t where 2t == -first mod p */
      uint64_t t = (p - first%p)%p; if (t&1) t+=p; j0 = (t/2)%p; }
    U w = Q / p;
    for(uint64_t j=j0;j<(uint64_t)cnt;j+=p){
      uint64_t r=b->rem[j]; do { r/=p; } while(r%p==0); b->rem[j]=r; b->W[j]+=w; b->om[j]++;
    }
  }
  for(int j=0;j<cnt;j++){
    uint64_t x = first+step*j;
    if (b->rem[j]>1){ b->W[j] += Q / b->rem[j]; b->om[j]++; }
    int pr;
    if (x==2) pr=1; else if (x<3 || !(x&1)) pr=0;
    else if (x<=LIM) pr = isc[x];
    else pr = (b->rem[j]==x);
    b->prime[j]=pr;
  }
}
static void p128(U x){ char s[50]; int k=49; s[k]=0; if(!x) s[--k]='0'; while(x){ s[--k]='0'+(int)(x%10); x/=10; } fputs(s+k,stdout); }
typedef struct { int on; double v, v2; uint64_t n; U A,B; uint64_t C,pi; } ex_t;
static void put(ex_t *e, int ismax, double v, uint64_t n, U A, U B, uint64_t C, uint64_t pi){
  if(!e->on){ e->on=1; e->v=v; e->v2 = ismax? -INFINITY: INFINITY; e->n=n; e->A=A;e->B=B;e->C=C;e->pi=pi; return; }
  int better = ismax ? (v>e->v) : (v<e->v);
  if (better){ e->v2=e->v; e->v=v; e->n=n; e->A=A;e->B=B;e->C=C;e->pi=pi; }
  else { int b2 = ismax ? (v>e->v2) : (v<e->v2); if(b2) e->v2=v; }
}
static ex_t E[17][4]; static double msum[17]; static uint64_t mcnt[17];
int main(int argc,char**argv){
  uint64_t N=strtoull(argv[1],0,10);
  uint64_t *smp=0; int ns=0, si=0;
  if(argc>2){ FILE*f=fopen(argv[2],"r"); smp=malloc(8*300000); unsigned long long x; while(fscanf(f,"%llu",&x)==1) smp[ns++]=x; fclose(f); }
  mkprimes((uint64_t)sqrtl((long double)(2*N+1))+2);
  U A=0, Bh=0; uint64_t C=0, pi=0; U sumC=0; uint64_t hashC=0;
  const double inv = ldexp(1.0,-100);
  for(uint64_t n0=1; n0<=N; n0+=SEG){
    int cnt = (N-n0+1<SEG)? (int)(N-n0+1): SEG;
    fill(&B1, n0+1, 1, cnt);      /* x = n+1 */
    fill(&B2, 2*n0+1, 2, cnt);    /* x = 2n+1 */
    for(int j=0;j<cnt;j++){
      uint64_t n=n0+j;
      sumC += C; hashC = hashC*1000003ULL + C;
      while(si<ns && smp[si]<n) si++;
      if(si<ns && smp[si]==n){ printf("P %llu ",(unsigned long long)n); p128(A); printf(" "); p128(Bh); printf(" %llu %llu\n",(unsigned long long)C,(unsigned long long)pi); si++; }
      if(n>=100){
        int d = (int)floor(log10((double)n)+1e-12);
        uint64_t t=1; for(int i=0;i<d;i++) t*=10; if (t>n) { d--; } else if (t*10<=n) d++;
        if (n==N){ uint64_t tt=1; int dd=0; while(tt<N){tt*=10;dd++;} if(tt==N) d=16; }
        double a=(double)A, b=(double)Bh;
        double r = 2*a/b, D=(a-0.5*b)*inv;
        put(&E[d][0],0,r,n,A,Bh,C,pi); put(&E[d][1],1,r,n,A,Bh,C,pi);
        put(&E[d][2],0,D,n,A,Bh,C,pi); put(&E[d][3],1,D,n,A,Bh,C,pi);
        msum[d]+=D*D; mcnt[d]++;
      }
      /* advance to n+1 */
      uint64_t x1=n+1;
      if(!B2.prime[j]){ A += B2.W[j]; C += B2.om[j]; }
      if(!((x1&1) && B1.prime[j])){ if (A < B1.W[j] || C < B1.om[j]) { fprintf(stderr,"underflow n=%llu\n",(unsigned long long)n); return 5;} A -= B1.W[j]; C -= B1.om[j]; }
      if(B1.prime[j]){ pi++; Bh += (x1==2) ? (Q>>1) : B1.W[j]; }
    }
  }
  printf("# N=%llu pi(N+1)=%llu sumC=",(unsigned long long)N,(unsigned long long)pi); p128(sumC); printf(" hashC=%llu\n",(unsigned long long)hashC);
  const char*nm[4]={"Rmin","Rmax","Dmin","Dmax"};
  for(int d=0;d<17;d++){ if(!E[d][0].on) continue;
    for(int t=0;t<4;t++){ ex_t*e=&E[d][t]; printf("X %d %s n=%llu val=%.17g second=%.17g A=",d,nm[t],(unsigned long long)e->n,e->v,e->v2); p128(e->A); printf(" B="); p128(e->B); printf(" C=%llu pi=%llu\n",(unsigned long long)e->C,(unsigned long long)e->pi); }
    printf("M %d count=%llu meanD2=%.12g\n",d,(unsigned long long)mcnt[d],msum[d]/mcnt[d]);
  }
  return 0;
}
