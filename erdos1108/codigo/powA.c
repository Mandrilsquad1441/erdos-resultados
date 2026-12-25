// Erdős #1108 (part ii): all powerful numbers among sums of distinct factorials n!, 1 <= n <= N.
// Meet-in-the-middle sieve. Leaf = nonempty subset T of {1..N}, S(T) = sum_{n in T} n!.
// Pass 1: for every prime p <= B, B^5 > Smax, find all leaves with p | S; if p^2 does not divide S, the leaf is killed
//         (S has a prime with exponent exactly 1). If p^2 | S and p > SMALLP, record (leaf, p).
// Pass 2: for each surviving leaf, remove primes <= SMALLP by trial division and the recorded primes;
//         the cofactor R has all prime factors > B and R <= Smax < B^5, so R is powerful iff R = 1, a square or a cube.
// Usage: powA N   (engine A; file name in the lane: powmitm.c)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef unsigned __int128 u128;
typedef uint64_t u64;
#define SMALLP 200
static int N,h,hh; static u128 fact[40];
static u128 *Lval,*Hval;
static uint8_t *killed;
typedef struct { u64 leaf; uint32_t p; } pr_t;
static pr_t *pairs; static size_t npairs=0, cappairs=0;
static void print128(u128 x){ char b[64]; int k=0; if(!x){printf("0");return;} while(x){ b[k++]='0'+(int)(x%10); x/=10;} while(k) putchar(b[--k]); }
static u128 isqrt128(u128 x){ if(x==0) return 0; u128 r=(u128)sqrt((double)x); // refine with Newton
  for(int it=0;it<100;it++){ if(r==0) r=1; u128 nr=(r + x/r)/2; if(nr>=r && r*r<=x) break; r=nr; }
  while(r*r>x) r--; while((r+1)*(r+1)<=x) r++; return r; }
static u128 icbrt128(u128 x){ if(x==0) return 0; u128 r=(u128)cbrt((double)x); if(r==0) r=1;
  for(int it=0;it<200;it++){ u128 nr=(2*r + x/(r*r))/3; if(nr>=r && r*r*r<=x) break; r=nr; if(r==0) r=1; }
  while(r*r*r>x) r--; while((r+1)*(r+1)*(r+1)<=x) r++; return r; }
static int cmppair(const void*a,const void*b){ const pr_t*x=a,*y=b; return (x->leaf>y->leaf)-(x->leaf<y->leaf); }
int main(int argc,char**argv){
  N=atoi(argv[1]); if(N<2||N>33){fprintf(stderr,"N range\n");return 1;}
  fact[0]=1; for(int n=1;n<=N;n++) fact[n]=fact[n-1]*(u128)n;
  u128 Smax=0; for(int n=1;n<=N;n++) Smax+=fact[n];
  // B = smallest integer with B^5 > Smax
  u64 B=(u64)pow((double)Smax,0.2); while(1){ u128 b5=(u128)B*B; b5*=B; b5*=B; b5*=B; if(b5>Smax) break; B++; }
  while(B>2){ u128 b5=(u128)(B-1)*(B-1); b5*=(B-1); b5*=(B-1); b5*=(B-1); if(b5>Smax) B--; else break; }
  h=N/2; hh=N-h; // low indices 1..h, high indices h+1..N
  size_t nL=(size_t)1<<h, nH=(size_t)1<<hh;
  Lval=malloc(nL*sizeof(u128)); Hval=malloc(nH*sizeof(u128));
  Lval[0]=0; for(size_t i=1;i<nL;i++){ int t=63-__builtin_clzll(i); Lval[i]=Lval[i^((size_t)1<<t)]+fact[t+1]; }
  Hval[0]=0; for(size_t j=1;j<nH;j++){ int t=63-__builtin_clzll(j); Hval[j]=Hval[j^((size_t)1<<t)]+fact[h+t+1]; }
  size_t nleaf=(size_t)1<<N; killed=calloc(nleaf/8+1,1);
  // sieve primes up to B
  uint8_t *comp=calloc(B+1,1); for(u64 i=2;i*i<=B;i++) if(!comp[i]) for(u64 j=i*i;j<=B;j+=i) comp[j]=1;
  u64 *Lm=malloc(nL*8), *Hm=malloc(nH*8); uint32_t *Lr=malloc(nL*4);
  size_t T=1; while(T<2*nL) T<<=1; int *head=malloc(T*sizeof(int)); uint32_t *stamp=calloc(T,4); int *nxt=malloc(nL*sizeof(int));
  u64 nprimes=0, hits=0;
  for(u64 p=2;p<=B;p++){ if(comp[p]) continue; nprimes++;
    u64 q=p*p; u64 fq[40]; for(int n=1;n<=N;n++) fq[n]=(u64)(fact[n]%q);
    Lm[0]=0; for(size_t i=1;i<nL;i++){ int t=63-__builtin_clzll(i); u64 v=Lm[i^((size_t)1<<t)]+fq[t+1]; if(v>=q) v-=q; Lm[i]=v; }
    Hm[0]=0; for(size_t j=1;j<nH;j++){ int t=63-__builtin_clzll(j); u64 v=Hm[j^((size_t)1<<t)]+fq[h+t+1]; if(v>=q) v-=q; Hm[j]=v; }
    uint32_t st=(uint32_t)nprimes;
    for(size_t i=0;i<nL;i++){ uint32_t r=(uint32_t)(Lm[i]%p); Lr[i]=r; size_t s=((u64)r*0x9E3779B97F4A7C15ULL)>>(64-__builtin_ctzll(T)); if(T==1) s=0;
      if(stamp[s]!=st){ stamp[s]=st; head[s]=-1; } nxt[i]=head[s]; head[s]=(int)i; }
    for(size_t j=0;j<nH;j++){ uint32_t hr=(uint32_t)(Hm[j]%p); uint32_t want=hr?(uint32_t)(p-hr):0; size_t s=((u64)want*0x9E3779B97F4A7C15ULL)>>(64-__builtin_ctzll(T)); if(T==1) s=0;
      if(stamp[s]!=st) continue;
      for(int i=head[s];i>=0;i=nxt[i]){ if(Lr[i]!=want) continue;
        size_t leaf=(j<<h)|(size_t)i; if(leaf==0) continue; hits++;
        u64 v=Lm[i]+Hm[j]; if(v>=q) v-=q;
        if(v!=0) killed[leaf>>3]|=(uint8_t)(1u<<(leaf&7));
        else if(p>SMALLP){ if(npairs==cappairs){ cappairs=cappairs?cappairs*2:1<<20; pairs=realloc(pairs,cappairs*sizeof(pr_t)); } pairs[npairs].leaf=leaf; pairs[npairs].p=(uint32_t)p; npairs++; }
      }
    }
  }
  fprintf(stderr,"N=%d B=%llu primes=%llu hits=%llu pairs=%zu\n",N,(unsigned long long)B,(unsigned long long)nprimes,(unsigned long long)hits,npairs);
  qsort(pairs,npairs,sizeof(pr_t),cmppair);
  // pass 2
  u64 surv=0, found=0, anomalies=0; size_t pp=0;
  int smallp[64], nsp=0; for(int p=2;p<=SMALLP;p++){ int c=0; for(int d=2;d*d<=p;d++) if(p%d==0){c=1;break;} if(!c) smallp[nsp++]=p; }
  for(size_t leaf=1;leaf<nleaf;leaf++){
    if(killed[leaf>>3]&(1u<<(leaf&7))) continue;
    surv++;
    size_t i=leaf&(nL-1), j=leaf>>h; u128 S=Lval[i]+Hval[j]; u128 R=S; int bad=0;
    for(int k=0;k<nsp;k++){ int p=smallp[k]; if(R%p==0){ int e=0; while(R%p==0){R/=p;e++;} if(e==1) bad=1; } }
    while(pp<npairs && pairs[pp].leaf<leaf) pp++;
    for(size_t t=pp;t<npairs && pairs[t].leaf==leaf;t++){ u64 p=pairs[t].p; int e=0; while(R%p==0){R/=p;e++;} if(e<2) bad=1; }
    if(bad){ anomalies++; continue; }
    int ok=0; if(R==1) ok=1; else { u128 r=isqrt128(R); if(r*r==R) ok=1; else { u128 c=icbrt128(R); if(c*c*c==R) ok=1; } }
    if(ok){ found++; printf("POWERFUL "); print128(S); printf(" set"); for(int n=1;n<=N;n++){ int inT = (n<=h)? ((i>>(n-1))&1) : ((j>>(n-h-1))&1); if(inT) printf(" %d",n);} printf("\n"); }
  }
  printf("N=%d B=%llu primes=%llu leaves=%zu survivors=%llu powerful=%llu anomalies=%llu pairs=%zu\n",N,(unsigned long long)B,(unsigned long long)nprimes,nleaf-1,(unsigned long long)surv,(unsigned long long)found,(unsigned long long)anomalies,npairs);
  return 0;
}
