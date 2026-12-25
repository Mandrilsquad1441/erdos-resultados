// Engine B for Erdős #1108 (ii), written separately from powmitm.c (engine A).
// Same criterion, different implementation:
//  * split X = indices 1..a (a = ceil(N/2)), Y = indices a+1..N;
//  * residues of every X- and Y-subset mod p^2 by a Gray-code walk (add or subtract one factorial per step);
//  * matching X-residue + Y-residue = 0 (mod p) by an order-preserving bucket join:
//      X entries counting-sorted into nb buckets by floor(r*nb/p), each Y entry scans the one bucket of p - r;
//  * small primes <= 100 handled by trial division in pass 2 (cheap 64-bit residue test first);
//  * integer square / cube roots by binary search; subset sums rebuilt bit by bit in pass 2.
// Criterion: S is powerful iff no prime p <= B has v_p(S) = 1 and the part of S free of primes <= B
// is 1, a square or a cube (that part is <= Smax < B^5, so it has at most 4 prime factors, all > B).
// Usage: powB N
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32;
static int N,a,b; static u128 F[40];
static void pr128(u128 x){ char s[64]; int k=0; do{ s[k++]='0'+(int)(x%10); x/=10; }while(x); while(k) putchar(s[--k]); }
static int is_kth(u128 x,int k){ // is x = r^k for an integer r? (binary search on r)
  u128 lo=0, hi=((u128)1)<<(k==2?64:43);
  while(lo<hi){ u128 mid=lo+(hi-lo+1)/2; u128 v=1; int over=0;
    for(int t=0;t<k;t++){ if(v>(~(u128)0)/mid){over=1;break;} v*=mid; }
    if(over||v>x) hi=mid-1; else lo=mid; }
  u128 v=1; for(int t=0;t<k;t++) v*=lo; return v==x; }
static u32 mod128(u128 x,u32 p){ u64 hi=(u64)(x>>64), lo=(u64)x; u64 t=(u64)((((u128)1)<<64)%p);
  return (u32)(((u128)(hi%p)*t + lo%p)%p); }
typedef struct { u64 leaf; u32 p; } PR;
static int cmpPR(const void*x,const void*y){ u64 u=((const PR*)x)->leaf, v=((const PR*)y)->leaf; return u<v?-1:u>v; }
int main(int argc,char**argv){
  if(argc<2) return 1; N=atoi(argv[1]); if(N<2||N>33) return 1; a=(N+1)/2; b=N-a;
  F[0]=1; for(int n=1;n<=N;n++) F[n]=F[n-1]*(u128)n;
  u128 Smax=0; for(int n=1;n<=N;n++) Smax+=F[n];
  u64 lo=1, hi=1ULL<<25;                       // (2^25)^5 = 2^125 < 2^128: no overflow
  while(lo<hi){ u64 m=(lo+hi)/2; u128 v=(u128)m*m*m; v*=m; v*=m; if(v>Smax) hi=m; else lo=m+1; }
  u64 B=lo;                                    // least B with B^5 > Smax
  size_t nX=(size_t)1<<a, nY=(size_t)1<<b; u64 nleaf=(u64)1<<N;
  uint8_t *dead=calloc(nleaf/8+1,1);
  char *comp=calloc(B+1,1); for(u64 i=2;i<=B;i++) if(!comp[i]) for(u64 j=2*i;j<=B;j+=i) comp[j]=1;
  u64 *Xq=malloc(nX*8), *Yq=malloc(nY*8); u32 *Xr=malloc(nX*4);
  size_t nb=nX; u32 *cnt=malloc((nb+1)*4); u32 *ord=malloc(nX*4);
  PR *pr=NULL; size_t npr=0,cap=0; u64 np=0, hits=0;
  for(u64 p=2;p<=B;p++){ if(comp[p]) continue; np++;
    u64 q=p*p; u64 r[40]; for(int n=1;n<=N;n++) r[n]=(u64)(F[n]%q);
    u64 cur=0; Xq[0]=0;
    for(size_t k=1;k<nX;k++){ int bit=__builtin_ctzll(k); size_t g=k^(k>>1); u64 add=r[bit+1];
      if((g>>bit)&1){ cur+=add; if(cur>=q) cur-=q; } else { cur=(cur>=add)?cur-add:cur+q-add; }
      Xq[g]=cur; }
    cur=0; Yq[0]=0;
    for(size_t k=1;k<nY;k++){ int bit=__builtin_ctzll(k); size_t g=k^(k>>1); u64 add=r[a+bit+1];
      if((g>>bit)&1){ cur+=add; if(cur>=q) cur-=q; } else { cur=(cur>=add)?cur-add:cur+q-add; }
      Yq[g]=cur; }
    memset(cnt,0,(nb+1)*4);
    for(size_t x=0;x<nX;x++){ u32 rr=(u32)(Xq[x]%p); Xr[x]=rr; cnt[(u64)rr*nb/p+1]++; }
    for(size_t c=0;c<nb;c++) cnt[c+1]+=cnt[c];
    for(size_t x=0;x<nX;x++){ u64 bk=(u64)Xr[x]*nb/p; ord[cnt[bk]++]=(u32)x; }
    // after scatter cnt[bk] = end of bucket bk; start of bucket bk = cnt[bk-1] (0 for bk=0)
    for(size_t y=0;y<nY;y++){ u32 yr=(u32)(Yq[y]%p); u32 want=yr?(u32)(p-yr):0; u64 bk=(u64)want*nb/p;
      size_t s0=bk?cnt[bk-1]:0, s1=cnt[bk];
      for(size_t s=s0;s<s1;s++){ u32 x=ord[s]; if(Xr[x]!=want) continue;
        u64 leaf=((u64)y<<a)|x; if(!leaf) continue; hits++;
        u64 m=Xq[x]+Yq[y]; if(m>=q) m-=q;
        if(m) dead[leaf>>3]|=(uint8_t)(1u<<(leaf&7));
        else if(p>100){ if(npr==cap){cap=cap?2*cap:(1<<20); pr=realloc(pr,cap*sizeof(PR));} pr[npr].leaf=leaf; pr[npr].p=(u32)p; npr++; } }
    }
  }
  fprintf(stderr,"B: N=%d B=%llu primes=%llu hits=%llu pairs=%zu\n",N,(unsigned long long)B,(unsigned long long)np,(unsigned long long)hits,npr);
  qsort(pr,npr,sizeof(PR),cmpPR);
  u32 sp[32]; int nsp=0; for(u32 p=2;p<=100;p++){ int c=1; for(u32 d=2;d*d<=p;d++) if(p%d==0){c=0;break;} if(c) sp[nsp++]=p; }
  u64 surv=0, found=0, odd=0; size_t k=0;
  for(u64 leaf=1;leaf<nleaf;leaf++){
    if((dead[leaf>>3]>>(leaf&7))&1) continue;
    surv++;
    u128 S=0; for(int n=1;n<=N;n++) if((leaf>>(n-1))&1) S+=F[n];   // bit n-1 of leaf <-> index n
    u128 R=S; int bad=0;
    for(int t=0;t<nsp && !bad;t++){ u32 p=sp[t]; if(mod128(R,p)) continue; int e=0; while(mod128(R,p)==0){ R/=p; e++; } if(e==1) bad=1; }
    while(k<npr && pr[k].leaf<leaf) k++;
    for(size_t z=k; z<npr && pr[z].leaf==leaf; z++){ int e=0; while(R%pr[z].p==0){R/=pr[z].p;e++;} if(e<2) bad=1; }
    if(bad){ odd++; continue; }
    if(R==1 || is_kth(R,2) || is_kth(R,3)){ found++; printf("POWERFUL "); pr128(S); printf(" set"); for(int n=1;n<=N;n++) if((leaf>>(n-1))&1) printf(" %d",n); printf("\n"); }
  }
  printf("B: N=%d B=%llu primes=%llu leaves=%llu survivors=%llu powerful=%llu extra_kills=%llu pairs=%zu\n",N,(unsigned long long)B,(unsigned long long)np,(unsigned long long)(nleaf-1),(unsigned long long)surv,(unsigned long long)found,(unsigned long long)odd,npr);
  return 0;
}
