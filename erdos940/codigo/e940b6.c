// Program B6 (independent of program A) for Erdos #940, r = 6.
// E_6(X) = { 1 <= n <= X : n is NOT a sum of at most six 6-full numbers }.
// Generator: n = m^6 * d, d = prod_{p|m} p^{s_p}, 0 <= s_p <= 5 (unique form of a 6-full number).
// Sumset: S3 = sorted distinct sums of at most 3 elements of A0 = {0} u {6-full} (list).
//   Window [L, L+W): S4 bitmap on [L-2B, L+W) = S3 + A0; S5 on [L-B, L+W) = OR_{a<=B} S4<<a;
//   S6 on [L, L+W) = OR_{a<=B} S5<<a (word-level shift-OR).  Each n left uncovered is then tested
//   against every pair (a, a2) of A0 with a > B (a2 any): n - a - a2 in S4 <=> n - a - a2 - a3 in S3
//   for some a3 in A0 (binary search); pairs with both a, a2 <= B were already covered.
// Usage: e940b6 X [log2W log2B]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
#define R 6
static u64 X;
static int cmp(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b;return x<y?-1:x>y;}
static size_t uniq(u64*v,size_t n){ if(!n)return 0; qsort(v,n,8,cmp); size_t k=1; for(size_t i=1;i<n;i++) if(v[i]!=v[k-1]) v[k++]=v[i]; return k; }
static int has(const u64*v,size_t n,u64 x){ size_t lo=0,hi=n; while(lo<hi){size_t m=lo+(hi-lo)/2; if(v[m]<x) lo=m+1; else hi=m;} return lo<n && v[lo]==x; }
static size_t lb(const u64*v,size_t n,u64 x){ size_t lo=0,hi=n; while(lo<hi){size_t m=lo+(hi-lo)/2; if(v[m]<x) lo=m+1; else hi=m;} return lo; }
static u64 ipow(u64 b,int e){ u64 r=1; while(e--) r*=b; return r; }
static u64 *A0; static size_t nA0; static u64 *S3; static size_t n3;
static int inS4(u64 m){ for(size_t i=0;i<nA0;i++){ u64 a=A0[i]; if(a>m) break; if(has(S3,n3,m-a)) return 1; } return 0; }
// dst bit k (k in [0,nbits_dst)) |= src bit (k + d) for signed d; src has nsrc words
static void shor(u64*dst,u64 nwd,const u64*src,u64 nws,long long d){
  if(d>=0){ u64 ws=(u64)d>>6; int bs=d&63;
    for(u64 k=0;k<nwd && k+ws<nws;k++){ u64 v=src[k+ws]>>bs; if(bs && k+ws+1<nws) v|=src[k+ws+1]<<(64-bs); dst[k]|=v; } }
  else { u64 e=(u64)(-d); u64 ew=e>>6; int eb=e&63;
    for(u64 k=ew;k<nwd && k-ew<nws;k++){ u64 v=src[k-ew]<<eb; if(eb && k>ew) v|=src[k-ew-1]>>(64-eb); dst[k]|=v; } }
}
int main(int argc,char**argv){
  X=strtoull(argv[1],0,10);
  u64 W=1ULL<<30, B=1ULL<<30; if(argc>3){ W=1ULL<<atoi(argv[2]); B=1ULL<<atoi(argv[3]); }
  u64 *A=malloc(8*1000000); size_t nA=0;
  for(u64 m=1; ; m++){
    u64 mr=1; int ok=1; for(int e=0;e<R;e++){ if(mr > X/m){ok=0;break;} mr*=m; } if(!ok) break;
    u64 pf[16]; int k=0; u64 t=m; for(u64 p=2;p*p<=t;p++) if(t%p==0){ pf[k++]=p; while(t%p==0) t/=p; } if(t>1) pf[k++]=t;
    int s[16]={0};
    while(1){ u64 d=1; int over=0; for(int i=0;i<k;i++){ u64 q=ipow(pf[i],s[i]); if(d > X/q){over=1;break;} d*=q; }
      if(!over && mr <= X/d) A[nA++]=mr*d;
      int i=0; while(i<k){ s[i]++; if(s[i]<R) break; s[i]=0; i++; } if(i==k) break; }
  }
  nA=uniq(A,nA); A0=malloc(8*(nA+1)); A0[0]=0; memcpy(A0+1,A,8*nA); nA0=nA+1;
  fprintf(stderr,"X=%llu #6-full(incl 1)=%zu\n",(unsigned long long)X,nA);
  size_t cnt=0; for(size_t i=0;i<nA0;i++) for(size_t j=i;j<nA0;j++){ u64 s=A0[i]+A0[j]; if(s>X) break; for(size_t l=j;l<nA0;l++){ if(s+A0[l]>X) break; cnt++; } }
  S3=malloc(8*cnt); n3=0;
  for(size_t i=0;i<nA0;i++) for(size_t j=i;j<nA0;j++){ u64 s=A0[i]+A0[j]; if(s>X) break; for(size_t l=j;l<nA0;l++){ u64 v=s+A0[l]; if(v>X) break; S3[n3++]=v; } }
  n3=uniq(S3,n3); fprintf(stderr,"#S3=%zu\n",n3);
  size_t nsmall=lb(A0,nA0,B+1);
  u64 n4w=(W+2*B)/64+4, n5w=(W+B)/64+4, n6w=W/64+4;
  u64 *b4=malloc(n4w*8), *b5=malloc(n5w*8), *b6=malloc(n6w*8);
  u64 total=0,last=0,cand=0,ck=10;
  for(u64 L=0; L<=X; L+=W){
    u64 hi=L+W-1; if(hi>X) hi=X;
    long long lo4=(long long)L-2*(long long)B, lo5=(long long)L-(long long)B; // may be negative: bits below 0 stay empty
    memset(b4,0,n4w*8); memset(b5,0,n5w*8); memset(b6,0,n6w*8);
    // S4 on [lo4, hi]
    for(size_t i=0;i<nA0;i++){ u64 a=A0[i]; if(a>hi) break;
      long long from=lo4-(long long)a; size_t j=lb(S3,n3,from<0?0:(u64)from);
      for(;j<n3;j++){ u64 v=S3[j]+a; if(v>hi) break; u64 o=v-lo4; b4[o>>6]|=1ULL<<(o&63); } }
    // S5 on [lo5, hi]: b5 bit k <-> lo5+k ; covered by a: S4 at lo5+k-a = lo4 + (k + B - a)
    for(size_t i=0;i<nsmall;i++) shor(b5,n5w,b4,n4w,(long long)B-(long long)A0[i]);
    // S6 on [L, hi]: b6 bit k <-> L+k ; S5 at L+k-a = lo5 + (k + B - a)
    for(size_t i=0;i<nsmall;i++) shor(b6,n6w,b5,n5w,(long long)B-(long long)A0[i]);
    for(u64 n=(L==0?1:L); n<=hi; n++){ u64 k=n-L;
      if(!((b6[k>>6]>>(k&63))&1)){ cand++; int cov=0;
        for(size_t i=nsmall;i<nA0 && !cov;i++){ u64 a=A0[i]; if(a>n) break;
          for(size_t j=0;j<nA0;j++){ u64 a2=A0[j]; if(a+a2>n) break; if(inS4(n-a-a2)){cov=1;break;} } }
        if(!cov){ total++; last=n; printf("%llu\n",(unsigned long long)n); } }
      while(n==ck){ fprintf(stderr,"N=%llu exceptions=%llu last=%llu\n",(unsigned long long)n,(unsigned long long)total,(unsigned long long)last); ck*=10; } }
    fprintf(stderr,"window L=%llu: exceptions %llu last %llu candidates %llu\n",(unsigned long long)L,(unsigned long long)total,(unsigned long long)last,(unsigned long long)cand);
  }
  fprintf(stderr,"FINAL X=%llu exceptions=%llu last=%llu\n",(unsigned long long)X,(unsigned long long)total,(unsigned long long)last);
  return 0;
}
