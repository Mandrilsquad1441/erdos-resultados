// Program B (independent of program A) for Erdos #940, r = 5.
// E_5(X) = { 1 <= n <= X : n is NOT a sum of at most five 5-full numbers }.
// Generator: every r-full n has a unique form n = m^r * d with d = prod_{p|m} p^{s_p}, 0 <= s_p <= r-1
//   (m = prod p^{floor(e_p/r)}, d = prod p^{e_p mod r}); we enumerate m <= X^{1/r} and all such d.
// Sumset: S3 = sorted distinct sums of at most 3 elements (list); for each window [L, L+W):
//   S4 bitmap on [L-B, L+W) = S3 + A0 (A0 = {0} u r-full); S5 on [L, L+W) = OR of S4 shifted by a,
//   over a in A0 with a <= B (word-level shift-OR); every n left uncovered is then tested against
//   each a in A0 with a > B: is n - a in S4?  decided by binary search: n - a - a' in S3 for some a'.
// Usage: e940b X [log2W log2B]  -> exceptions to stdout, summary to stderr.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64;
#define R 5
static u64 X;
static int cmp(const void*a,const void*b){u64 x=*(const u64*)a,y=*(const u64*)b;return x<y?-1:x>y;}
static size_t uniq(u64*v,size_t n){ if(!n)return 0; qsort(v,n,8,cmp); size_t k=1; for(size_t i=1;i<n;i++) if(v[i]!=v[k-1]) v[k++]=v[i]; return k; }
static int bsearch_has(const u64*v,size_t n,u64 x){ size_t lo=0,hi=n; while(lo<hi){size_t m=lo+(hi-lo)/2; if(v[m]<x) lo=m+1; else hi=m;} return lo<n && v[lo]==x; }
static size_t lb(const u64*v,size_t n,u64 x){ size_t lo=0,hi=n; while(lo<hi){size_t m=lo+(hi-lo)/2; if(v[m]<x) lo=m+1; else hi=m;} return lo; }
static u64 ipow(u64 b,int e){ u64 r=1; while(e--) r*=b; return r; }
int main(int argc,char**argv){
  X=strtoull(argv[1],0,10);
  u64 W=1ULL<<30, B=1ULL<<30; if(argc>3){ W=1ULL<<atoi(argv[2]); B=1ULL<<atoi(argv[3]); }
  // --- generator
  u64 *A=malloc(8*1000000); size_t nA=0;
  for(u64 m=1; ; m++){
    // m^R <= X ?
    u64 mr=1; int ok=1; for(int e=0;e<R;e++){ if(mr > X/m){ok=0;break;} mr*=m; } if(!ok) break;
    // prime factors of m by trial division
    u64 pf[16]; int k=0; u64 t=m; for(u64 p=2;p*p<=t;p++) if(t%p==0){ pf[k++]=p; while(t%p==0) t/=p; } if(t>1) pf[k++]=t;
    // enumerate exponent vectors s in [0,R-1]^k
    int s[16]={0};
    while(1){
      u64 d=1; int over=0; for(int i=0;i<k;i++){ u64 q=ipow(pf[i],s[i]); if(d > X/q){over=1;break;} d*=q; }
      if(!over && mr <= X/d) A[nA++]=mr*d;
      int i=0; while(i<k){ s[i]++; if(s[i]<R) break; s[i]=0; i++; } if(i==k) break;
    }
  }
  nA=uniq(A,nA);
  u64 *A0=malloc(8*(nA+1)); A0[0]=0; memcpy(A0+1,A,8*nA); size_t nA0=nA+1;
  fprintf(stderr,"X=%llu #5-full(incl 1)=%zu\n",(unsigned long long)X,nA);
  // --- S3 list
  // S3 is built in NCH value chunks [v0,v1) to bound the duplicate buffer; chunks are disjoint and increasing,
  // so concatenating the sorted distinct chunks gives the sorted distinct S3.
  int NCH = (X > 20000000000ULL) ? 16 : 1; if(getenv("E940_NCH")) NCH=atoi(getenv("E940_NCH"));
  size_t n3=0, tot3=0; u64 *S3=NULL;
  for(int pass=0; pass<2; pass++){
    if(pass==1){ S3=malloc(8*(tot3+1)); }
    for(int ch=0; ch<NCH; ch++){
      u64 v0 = (u64)((double)X*ch/NCH), v1 = (ch==NCH-1) ? X+1 : (u64)((double)X*(ch+1)/NCH);
      size_t cnt=0;
      for(size_t i=0;i<nA0;i++) for(size_t j=i;j<nA0;j++){ u64 s=A0[i]+A0[j]; if(s>=v1) break;
        for(size_t l=j;l<nA0;l++){ u64 v=s+A0[l]; if(v>=v1) break; if(v>=v0) cnt++; } }
      u64 *buf=malloc(8*(cnt+1)); size_t nb0=0;
      for(size_t i=0;i<nA0;i++) for(size_t j=i;j<nA0;j++){ u64 s=A0[i]+A0[j]; if(s>=v1) break;
        for(size_t l=j;l<nA0;l++){ u64 v=s+A0[l]; if(v>=v1) break; if(v>=v0) buf[nb0++]=v; } }
      nb0=uniq(buf,nb0);
      if(pass==0) tot3+=nb0; else { memcpy(S3+n3,buf,8*nb0); n3+=nb0; }
      free(buf);
    }
  }
  fprintf(stderr,"#S3=%zu\n",n3);
  size_t nsmall=lb(A0,nA0,B+1);
  u64 nb=(W+B)/64+4; u64 *bm=malloc(nb*8); u64 nw=W/64+2; u64 *out=malloc(nw*8);
  u64 total=0,last=0,cand=0, ck=10;
  for(u64 L=0; L<=X; L+=W){
    u64 lo=(L>=B)?L-B:0; u64 hi=L+W-1; if(hi>X) hi=X;
    memset(bm,0,nb*8);
    for(size_t i=0;i<nA0;i++){ u64 a=A0[i]; if(a>hi) break;
      u64 from=(lo>a)?lo-a:0; size_t j=lb(S3,n3,from);
      for(;j<n3;j++){ u64 v=S3[j]+a; if(v>hi) break; u64 o=v-lo; bm[o>>6]|=1ULL<<(o&63); } }
    // out bit k <-> n = L + k ; covered if bm bit (n - a - lo) set for some a <= B with n - a >= lo
    memset(out,0,nw*8);
    u64 base=L-lo; // offset of L in bm
    for(size_t ia=0; ia<nsmall; ia++){ u64 a=A0[ia];
      // out[k] |= bm bits at offset base - a + 64k ... ; valid when base >= a (i.e. L - a >= lo)
      if(a>base){ // only in the first window (lo=0, base=0): out bit k <- bm bit k-e, e=a-base, k>=e
        u64 e=a-base; u64 ew=e>>6; int eb=e&63; u64 nwords=((hi-L)>>6)+1;
        for(u64 k=ew;k<nwords;k++){ u64 v=bm[k-ew]<<eb; if(eb && k>ew) v|=bm[k-ew-1]>>(64-eb); out[k]|=v; }
        continue; }
      u64 off=base-a; u64 ws=off>>6; int bs=off&63; u64 nwords=((hi-L)>>6)+1;
      if(bs==0) for(u64 k=0;k<nwords;k++) out[k]|=bm[ws+k];
      else for(u64 k=0;k<nwords;k++) out[k]|=(bm[ws+k]>>bs)|(bm[ws+k+1]<<(64-bs));
    }
    for(u64 n=(L==0?1:L); n<=hi; n++){
      u64 kk=n-L;
      if(!((out[kk>>6]>>(kk&63))&1)){
        cand++; int cov=0;
        for(size_t ia=nsmall; ia<nA0 && !cov; ia++){ u64 a=A0[ia]; if(a>n) break; u64 m=n-a;
          for(size_t ib=0; ib<nA0; ib++){ u64 a2=A0[ib]; if(a2>m) break; if(bsearch_has(S3,n3,m-a2)){cov=1;break;} } }
        if(!cov){ total++; last=n; printf("%llu\n",(unsigned long long)n); }
      }
      while(n==ck){ fprintf(stderr,"N=%llu exceptions=%llu last=%llu\n",(unsigned long long)n,(unsigned long long)total,(unsigned long long)last); ck*=10; }
    }
    fprintf(stderr,"window L=%llu: exceptions %llu last %llu candidates %llu\n",(unsigned long long)L,(unsigned long long)total,(unsigned long long)last,(unsigned long long)cand);
  }
  fprintf(stderr,"FINAL X=%llu exceptions=%llu last=%llu\n",(unsigned long long)X,(unsigned long long)total,(unsigned long long)last);
  return 0;
}
