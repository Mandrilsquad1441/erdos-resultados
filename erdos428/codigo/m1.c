/* Method 1 for Erdos #428, quantity R(H) of the site's report (eq. 4.1):
   R(H) = max_{H<=m<n<=2H} #{1<=a<=floor(m/2): m-a, n-a prime} / pi(floor(m/2)).
   With p=m-a, d=n-m: count of p in [ceil(m/2), m-1] with p and p+d prime.
   Outer loop over even d (odd d give 0 for H>=10), odd-only prime bitset (Eratosthenes),
   pairs (p,p+d) from B & (B>>d/2); for fixed d the ratio is non-increasing between
   consecutive additions to the window, so only m=H and m=p+1 (p a pair, p>=H) are tried.
   Tie rule: largest ratio, then smallest m, then smallest n.
   Also returns S = sum over all (m,n) of the count, via a closed form per pair.
   usage: m1 H threads [perd_file]  */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
typedef uint64_t u64; typedef uint32_t u32; typedef unsigned __int128 u128;
static u64 H, N; static u64 *B; static u64 nwords; static u32 *pic; static int T;
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static inline int bit(u64 j){ return (B[j>>6]>>(j&63))&1; }
typedef struct { u64 num, den, m, n; u64 S; u64 dmin, dmax; u64 dstep; FILE *pf; } Res;
static void better(Res *r, u64 num, u64 den, u64 m, u64 n){
  u128 a=(u128)num*r->den, b=(u128)r->num*den;
  if(r->den==0 || a>b || (a==b && (m<r->m || (m==r->m && n<r->n)))){ r->num=num; r->den=den; r->m=m; r->n=n; }
}
static void *work(void *arg){ Res *r=(Res*)arg; u64 cap=1<<16; u64 *pairs=malloc(cap*8);
  for(u64 d=r->dmin; d<=r->dmax; d+=r->dstep){ u64 e=d/2;
    /* pairs p odd, p in [ceil(H/2), 2H-d-1], p and p+d prime; p=2j+1 */
    u64 plo=(H+1)/2, phi=2*H-d-1; if(plo<3) plo=3; if(phi<plo) continue;
    u64 jlo=(plo-1+1)/2;  /* smallest j with 2j+1>=plo */
    if(2*jlo+1<plo) jlo++;
    u64 jhi=(phi-1)/2;    /* largest j with 2j+1<=phi */
    u64 K=0;
    u64 sh=e&63, wo=e>>6;
    for(u64 w=jlo>>6; w<=(jhi>>6); w++){
      u64 x=B[w];
      u64 y = sh? ((B[w+wo]>>sh) | (B[w+wo+1]<<(64-sh))) : B[w+wo];
      u64 q=x&y;
      if(w==(jlo>>6)) q &= ~0ull<<(jlo&63);
      if(w==(jhi>>6) && (jhi&63)!=63) q &= (1ull<<((jhi&63)+1))-1;
      while(q){ int b=__builtin_ctzll(q); q&=q-1; if(K==cap){cap*=2; pairs=realloc(pairs,cap*8);} pairs[K++]=2*((w<<6)+b)+1; }
    }
    /* sum over m in [H,2H-d] of N(m,m+d): pair p counts for m in [max(p+1,H), min(2p,2H-d)] */
    u64 S=0; for(u64 i=0;i<K;i++){ u64 p=pairs[i]; u64 lo=p+1>H?p+1:H, hi=2*p<2*H-d?2*p:2*H-d; if(hi>=lo) S+=hi-lo+1; }
    r->S+=S;
    /* candidates */
    u64 bnum=0,bden=0,bm=0; /* per-d best, smallest m */
    u64 ih=0, il=0; /* ih = #pairs <= m-1 ; il = #pairs <= ceil(m/2)-1 */
    u64 idx=0; /* next pair index to use as candidate p>=H */
    while(idx<K && pairs[idx]<H) idx++;
    for(int first=1;;first=0){ u64 m;
      if(first) m=H; else { if(idx>=K) break; m=pairs[idx]+1; idx++; if(m>2*H-d) break; }
      if(m>2*H-d) break;
      while(ih<K && pairs[ih]<=m-1) ih++;
      u64 lb=(m+1)/2; while(il<K && pairs[il]<=lb-1) il++;
      u64 cnt=ih-il; u64 den=pic[m/2];
      if(bden==0 || (u128)cnt*bden > (u128)bnum*den){ bnum=cnt; bden=den; bm=m; }
    }
    if(bden){ better(r,bnum,bden,bm,bm+d); if(r->pf) fprintf(r->pf,"%llu %llu %llu %llu\n",(unsigned long long)d,(unsigned long long)bm,(unsigned long long)bnum,(unsigned long long)bden); }
  }
  free(pairs); return 0; }
int main(int argc,char**argv){ H=strtoull(argv[1],0,10); T=argc>2?atoi(argv[2]):1; const char*pfn=argc>3?argv[3]:0;
  double t0=now(); N=2*H+64;
  /* odd-only sieve: bit j <-> 2j+1, j < N/2 */
  u64 nb=N/2+1; nwords=nb/64+4; B=malloc(nwords*8); memset(B,0xff,nwords*8);
  B[0]&=~1ull; /* 1 is not prime */
  for(u64 i=1; (2*i+1)*(2*i+1)<N; i++) if((B[i>>6]>>(i&63))&1){ u64 p=2*i+1; for(u64 k=(p*p-1)/2; k<nb; k+=p) B[k>>6]&=~(1ull<<(k&63)); }
  for(u64 k=nb;k<nwords*64;k++) B[k>>6]&=~(1ull<<(k&63));
  /* pi(x) for x<=H */
  pic=malloc((H+1)*sizeof(u32)); u32 c=0; for(u64 x=0;x<=H;x++){ if(x==2) c++; else if(x>2 && (x&1) && bit((x-1)/2)) c++; pic[x]=c; }
  u64 pi2H=0; for(u64 x=2;x<=2*H;x++){ if(x==2||((x&1)&&bit((x-1)/2))) pi2H++; }
  Res *rs=calloc(T,sizeof(Res)); pthread_t th[64]; FILE *pf=pfn?fopen(pfn,"w"):0;
  for(int t=0;t<T;t++){ rs[t].dmin=2+2*t; rs[t].dmax=H; rs[t].dstep=2*T; rs[t].pf=(t==0&&T==1)?pf:0; pthread_create(&th[t],0,work,&rs[t]); }
  Res g={0}; u64 S=0;
  for(int t=0;t<T;t++){ pthread_join(th[t],0); S+=rs[t].S; if(rs[t].den) better(&g,rs[t].num,rs[t].den,rs[t].m,rs[t].n); }
  if(pf) fclose(pf);
  printf("H=%llu pi(2H)=%llu R=%llu/%llu=%.9f m=%llu n=%llu d=%llu S=%llu t=%.2fs\n",(unsigned long long)H,(unsigned long long)pi2H,
    (unsigned long long)g.num,(unsigned long long)g.den,(double)g.num/g.den,(unsigned long long)g.m,(unsigned long long)g.n,(unsigned long long)(g.n-g.m),(unsigned long long)S,now()-t0);
  return 0; }
