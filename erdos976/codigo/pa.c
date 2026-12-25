/* pa.c - Program A: list all m in [1,M] with f(m) prime.
   Method: pre-sieve by primes p <= P0 (roots of f mod p found by brute force),
   then strong Miller-Rabin to the 13 bases 2..41 (deterministic for
   N < 3317044064679887385961981, Sorenson-Webster).
   Output: binary file of uint32 m (or uint64 if -64), ascending. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "poly.h"

/* ---------- 64-bit Montgomery (N odd, N < 2^63) ---------- */
static inline u64 inv64(u64 n){ u64 x=n; for(int i=0;i<6;i++) x*=2-n*x; return x; }
static inline u64 redc64(u128 T,u64 n,u64 ni){ u64 m=(u64)T*ni; u128 t=(T+(u128)m*n)>>64; return t>=n? (u64)(t-n):(u64)t; }
static int mr64(u64 n, const int *bases, int nb){
  u64 ni=-inv64(n);
  u64 r1=(u64)(((u128)1<<64)%n);           /* R mod n */
  u64 r2=(u64)(((u128)r1*r1)%n);           /* R^2 mod n */
  u64 one=r1, mone=n-r1;                   /* mont(1), mont(-1) */
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(int b=0;b<nb;b++){
    u64 a=(u64)bases[b]%n; if(a==0) continue;
    u64 am=redc64((u128)a*r2,n,ni);
    u64 x=one, base=am, e=d;
    while(e){ if(e&1) x=redc64((u128)x*base,n,ni); base=redc64((u128)base*base,n,ni); e>>=1; }
    if(x==one||x==mone) continue;
    int ok=0;
    for(int i=1;i<s;i++){ x=redc64((u128)x*x,n,ni); if(x==mone){ok=1;break;} }
    if(!ok) return 0;
  }
  return 1;
}
/* ---------- 128-bit Montgomery (N odd, N < 2^127) ---------- */
static inline void mul256(u128 a,u128 b,u128*hi,u128*lo){
  u64 a0=(u64)a,a1=(u64)(a>>64),b0=(u64)b,b1=(u64)(b>>64);
  u128 p00=(u128)a0*b0,p01=(u128)a0*b1,p10=(u128)a1*b0,p11=(u128)a1*b1;
  u128 mid=(p00>>64)+(u64)p01+(u64)p10;
  *lo=(mid<<64)|(u64)p00;
  *hi=p11+(p01>>64)+(p10>>64)+(mid>>64);
}
static inline u128 redc128(u128 hi,u128 lo,u128 n,u128 ni){
  u128 m=lo*ni, mh, ml; mul256(m,n,&mh,&ml);
  u128 sl=lo+ml; u128 c=(sl<lo);
  u128 t=hi+mh+c;
  return t>=n? t-n : t;
}
static inline u128 mmul128(u128 a,u128 b,u128 n,u128 ni){ u128 h,l; mul256(a,b,&h,&l); return redc128(h,l,n,ni); }
static int mr128(u128 n, const int *bases, int nb){
  u128 x0=n; for(int i=0;i<7;i++) x0*=2-n*x0; u128 ni=-x0;
  u128 r1=(-n)%n;                       /* 2^128 mod n */
  u128 r2=r1; for(int i=0;i<128;i++){ r2= (r2>=n-r2)? r2-(n-r2) : r2+r2; } /* r1*2^128 mod n */
  u128 one=r1, mone=n-r1;
  u128 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(int b=0;b<nb;b++){
    u128 a=(u128)bases[b]%n; if(a==0) continue;
    u128 am=mmul128(a,r2,n,ni);
    u128 x=one, base=am, e=d;
    while(e){ if(e&1) x=mmul128(x,base,n,ni); base=mmul128(base,base,n,ni); e>>=1; }
    if(x==one||x==mone) continue;
    int ok=0;
    for(int i=1;i<s;i++){ x=mmul128(x,x,n,ni); if(x==mone){ok=1;break;} }
    if(!ok) return 0;
  }
  return 1;
}
static const int B13[13]={2,3,5,7,11,13,17,19,23,29,31,37,41};
static int isprime_mr(u128 n){
  if(n<2) return 0;
  for(int i=0;i<13;i++){ if(n==(u128)B13[i]) return 1; if(n%B13[i]==0) return 0; }
  if(n<(u128)41*41) return 1;
  if(n < ((u128)1<<63)) return mr64((u64)n,B13,13);
  return mr128(n,B13,13);
}

int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage: pa id M outfile [P0]\n");return 1;}
  int id=atoi(argv[1]); u64 M=strtoull(argv[2],0,10); const char*out=argv[3];
  u64 P0= argc>4? strtoull(argv[4],0,10) : 65536;
  /* small primes */
  char *isc=calloc(P0+1,1); int np=0; u64 *pr=malloc(sizeof(u64)*(P0+1));
  for(u64 i=2;i<=P0;i++){ if(!isc[i]){ pr[np++]=i; for(u64 j=i*i;j<=P0;j+=i) isc[j]=1; } }
  /* roots by brute force */
  int *rs=malloc(sizeof(int)*np*4), *nr=calloc(np,sizeof(int)); /* deg<=4 => at most 4 roots */
  for(int i=0;i<np;i++){ u64 p=pr[i]; for(u64 r=0;r<p;r++) if(fmodp(id,r,p)==0){ if(nr[i]>=4){fprintf(stderr,"too many roots\n");return 2;} rs[4*i+nr[i]++]=(int)r; } }
  FILE*fo=fopen(out,"wb");
  const u64 S=1<<20; unsigned char *seg=malloc(S);
  u64 cnt=0, *nxt=malloc(sizeof(u64)*np*4);
  /* nxt[4i+j]: next m >= current segment start with m = root mod p */
  for(int i=0;i<np;i++) for(int j=0;j<nr[i];j++){ u64 r=rs[4*i+j]; nxt[4*i+j]= r==0? pr[i] : r; }
  int wide = M > 0xffffffffULL;
  for(u64 lo=1; lo<=M; lo+=S){
    u64 hi=lo+S-1; if(hi>M) hi=M; u64 len=hi-lo+1;
    memset(seg,1,len);
    for(int i=0;i<np;i++){ u64 p=pr[i];
      for(int j=0;j<nr[i];j++){ u64 m=nxt[4*i+j];
        for(; m<=hi; m+=p) seg[m-lo]=0;
        nxt[4*i+j]=m; } }
    /* unmark m whose f(m) is itself a small prime p (sieve marked it) */
    if(lo==1){ for(u64 m=1;m<=hi && fval(id,m)<=(u128)P0;m++){ u64 v=(u64)fval(id,m); if(!isc[v]) seg[m-lo]=1; } }
    for(u64 k=0;k<len;k++) if(seg[k]){ u64 m=lo+k; u128 v=fval(id,m);
      int pr_=0;
      if(v<=(u128)P0) pr_= v>=2 && !isc[(u64)v];
      else if(v<(u128)P0*P0) pr_=1;   /* no prime factor <= P0 and v < P0^2 */
      else pr_=isprime_mr(v);
      if(pr_){ cnt++; if(wide) fwrite(&m,8,1,fo); else { uint32_t w=(uint32_t)m; fwrite(&w,4,1,fo);} }
    }
  }
  fclose(fo);
  printf("id=%d M=%llu P0=%llu primes=%llu\n",id,M,P0,cnt);
  return 0;
}
