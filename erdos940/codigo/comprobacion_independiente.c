// m940b.c -- coordinator's independent check for Erdos #940, large ranges.
// S_k = sums of at most k r-full numbers (1 is r-full; 0 = empty summand). F0 = {0} u r-full.
// For each window [L, L+W):
//   1. B4 = bitmap of S_4 = F0 + S_3 on the region [L-D, L+W)  (exact: every f in F0, every t in S_3).
//   2. cov(n) = OR over shifts a in Sh, a <= D, of B4(n - a), where Sh = F0 (r=5) or S_2 (r=6).
//      Since a + S_4 is inside S_r, a covered n is representable (sufficient condition only).
//   3. Every n left uncovered is decided exactly: n in S_r  iff  n = s + t, s in Sp, t in S_3,
//      Sp = S_2 (r=5) or S_3 (r=6); quick scan over small s with binary search, then a full
//      two-pointer scan over all of Sp and S_3.
// Output: exceptions (one per line) and counts per power of ten.
// Usage: m940b r A B D_log2 W_log2 listfile
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; typedef int64_t i64;
static u64 X; static int R;
static u64 *F; static size_t nF, cF;
static void push(u64 **a, size_t *n, size_t *c, u64 v){ if(*n==*c){*c=*c?*c*2:1024;*a=realloc(*a,*c*sizeof(u64)); if(!*a){perror("realloc");exit(1);} } (*a)[(*n)++]=v; }
static int primes[400]; static int np;
static void gen(int i, u64 v){
  push(&F,&nF,&cF,v);
  for(int j=i;j<np;j++){
    u64 p=primes[j], w=v; int ok=1;
    for(int e=0;e<R;e++){ if(w> X/p){ok=0;break;} w*=p; }
    if(!ok) break;
    for(;;){ gen(j+1,w); if(w> X/p) break; w*=p; }
  }
}
static int cmpu(const void*a,const void*b){ u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y; }
static void sortuniq(u64 *a, size_t *n){ qsort(a,*n,sizeof(u64),cmpu); size_t m=0; for(size_t i=0;i<*n;i++) if(m==0||a[i]!=a[m-1]) a[m++]=a[i]; *n=m; }
static void sums(int k, size_t start, u64 acc, u64 **out, size_t *n, size_t *c){
  if(k==0){ push(out,n,c,acc); return; }
  for(size_t i=start;i<nF;i++){ u64 v=acc+F[i]; if(v>X) break; sums(k-1,i,v,out,n,c); }
}
static size_t lb(const u64*a,size_t n,u64 v){ size_t lo=0,hi=n; while(lo<hi){size_t m=(lo+hi)>>1; if(a[m]<v) lo=m+1; else hi=m;} return lo; }
static u64 *S2,*S3; static size_t nS2,nS3;
static const u64 *Sp; static size_t nSp;
// exact membership n in Sp + S3
static int exact(u64 n, u64 *quickhits){
  size_t lim = nSp<20000?nSp:20000;
  for(size_t i=0;i<lim;i++){ u64 s=Sp[i]; if(s>n) return 0; size_t j=lb(S3,nS3,n-s); if(j<nS3&&S3[j]==n-s){(*quickhits)++; return 1;} }
  // full two-pointer over Sp ascending, S3 descending
  size_t i=0; size_t j=lb(S3,nS3,n+1); if(j==0) return 0; j--;
  while(i<nSp){ u64 s=Sp[i]; if(s>n) return 0;
    while(S3[j]+s>n){ if(j==0) return 0; j--; }
    if(S3[j]+s==n) return 1;
    i++; }
  return 0;
}
int main(int argc,char**argv){
  if(argc<7){fprintf(stderr,"usage: m940b r A B Dlog2 Wlog2 listfile\n");return 1;}
  R=atoi(argv[1]); u64 A=strtoull(argv[2],0,10); X=strtoull(argv[3],0,10);
  u64 D=1ull<<atoi(argv[4]); u64 W=1ull<<atoi(argv[5]);
  FILE*lf=fopen(argv[6],"w"); if(!lf){perror("list");return 1;}
  if(R!=5&&R!=6){fprintf(stderr,"r must be 5 or 6\n");return 1;}
  for(int n=2;np<400;n++){ int pr=1; for(int d=2;d*d<=n;d++) if(n%d==0){pr=0;break;} if(pr) primes[np++]=n; }
  push(&F,&nF,&cF,0); gen(0,1); sortuniq(F,&nF);
  size_t c2=0,c3=0;
  sums(2,0,0,&S2,&nS2,&c2); sortuniq(S2,&nS2);
  sums(3,0,0,&S3,&nS3,&c3); sortuniq(S3,&nS3);
  const u64 *Sh; size_t nSh;
  if(R==5){ Sh=F; nSh=lb(F,nF,D+1); Sp=S2; nSp=nS2; } else { Sh=S2; nSh=lb(S2,nS2,D+1); Sp=S3; nSp=nS3; }
  fprintf(stderr,"r=%d |F0|=%zu |S2|=%zu |S3|=%zu shifts<=D: %zu\n",R,nF,nS2,nS3,nSh);
  u64 RW=W+D;                                 // region [L-D, L+W)
  u64 nwR=RW/64+2, nwW=W/64;
  u64 *B=malloc(nwR*8), *cov=malloc(nwW*8); uint32_t *act=malloc(nwW*4);
  size_t *ptr=malloc(nF*sizeof(size_t));
  i64 RS0=(i64)A-(i64)D;
  for(size_t k=0;k<nF;k++){ i64 lo=RS0-(i64)F[k]; ptr[k]= lo<=0?0:lb(S3,nS3,(u64)lo); }
  u64 dec[21]={0}, total=0, last=0, resid=0, quick=0;
  for(u64 L=A; L<=X; L+=W){
    i64 RS=(i64)L-(i64)D; u64 H=L+W; if(H>X+1) H=X+1;
    memset(B,0,nwR*8);
    for(size_t k=0;k<nF;k++){                 // B4 = F0 + S3 on [RS, H)
      u64 f=F[k]; if((i64)f>=(i64)H) break;
      size_t j=ptr[k];
      while(j<nS3){ u64 v=f+S3[j]; if(v>=H) break; if((i64)v>=RS){ u64 o=(u64)((i64)v-RS); B[o>>6]|=1ull<<(o&63);} j++; }
      // next window starts at RS+W; keep j at first element with f+t >= RS+W
      size_t jj=ptr[k]; i64 nxt=RS+(i64)W; while(jj<nS3 && (i64)(f+S3[jj])<nxt) jj++; ptr[k]=jj;
    }
    u64 nw=(H-L+63)/64; size_t na=0;
    for(u64 w=0;w<nw;w++){                    // shift 0 (0 is in Sh)
      u64 o=D+64*w; u64 q=o>>6, r=o&63;
      u64 x= r? (B[q]>>r)|(B[q+1]<<(64-r)) : B[q];
      if(w==nw-1 && (H-L)%64){ x|= ~0ull<<((H-L)%64); }
      cov[w]=x; if(~x) act[na++]=(uint32_t)w;
    }
    for(size_t k=1;k<nSh && na;k++){
      u64 s=Sh[k]; size_t m=0;
      for(size_t t=0;t<na;t++){ uint32_t w=act[t]; u64 o=D+64*(u64)w-s; u64 q=o>>6,r=o&63;
        u64 x= r? (B[q]>>r)|(B[q+1]<<(64-r)) : B[q];
        u64 c=cov[w]|x; cov[w]=c; if(~c) act[m++]=w; }
      na=m;
    }
    for(size_t t=0;t<na;t++){ uint32_t w=act[t]; u64 c=~cov[w];
      while(c){ int b=__builtin_ctzll(c); c&=c-1; u64 n=L+64*(u64)w+b; if(n>=H) continue;
        resid++;
        if(!exact(n,&quick)){ total++; last=n; fprintf(lf,"%llu\n",(unsigned long long)n);
          int d=0; u64 tt=n; while(tt>=10){tt/=10;d++;} dec[d]++; } } }
  }
  fclose(lf);
  printf("r=%d range [%llu,%llu] D=2^%s W=2^%s residual_checked=%llu (quick %llu) exceptions=%llu largest=%llu\n",R,(unsigned long long)A,(unsigned long long)X,argv[4],argv[5],
    (unsigned long long)resid,(unsigned long long)quick,(unsigned long long)total,(unsigned long long)last);
  u64 cum=0; for(int d=0;d<21;d++){ cum+=dec[d]; if(dec[d]) printf("  exceptions with %d digits: %llu (cum %llu)\n",d+1,(unsigned long long)dec[d],(unsigned long long)cum); }
  return 0;
}
