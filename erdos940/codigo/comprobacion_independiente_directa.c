// m940.c  -- independent check for Erdos #940 (coordinator's own program).
// E_r(X): n <= X that are NOT a sum of at most r r-full numbers (1 is r-full, 0 allowed).
// Method: F0 = {0} u {r-full <= B}. p = r/2, q = r - p. Sp = all sums of p elements of F0,
// Sq = all sums of q elements (sorted, unique, <= B). For each window [L, L+W) of [A, B),
// mark every s + t (s in Sp, t in Sq) that falls in the window; unmarked n are exceptions.
// Usage: m940 r A B listfile   (A, B as integers; counts printed per power of 10)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64;
static u64 B_;
static int R;
static u64 *F; static size_t nF, cF;
static void push(u64 **a, size_t *n, size_t *c, u64 v){ if(*n==*c){*c=*c?*c*2:1024;*a=realloc(*a,*c*sizeof(u64)); if(!*a){perror("realloc");exit(1);} } (*a)[(*n)++]=v; }
static int primes[200]; static int np;
static void gen(int i, u64 v){
  push(&F,&nF,&cF,v);
  for(int j=i;j<np;j++){
    u64 p=primes[j], w=v;
    int ok=1;
    for(int e=0;e<R;e++){ if(w> B_/p){ok=0;break;} w*=p; }
    if(!ok) break;            // primes increasing: p^r * v too big for all later p
    for(;;){ gen(j+1,w); if(w> B_/p) break; w*=p; }
  }
}
static int cmpu(const void*a,const void*b){ u64 x=*(const u64*)a,y=*(const u64*)b; return x<y?-1:x>y; }
static void sortuniq(u64 *a, size_t *n){ qsort(a,*n,sizeof(u64),cmpu); size_t m=0; for(size_t i=0;i<*n;i++) if(m==0||a[i]!=a[m-1]) a[m++]=a[i]; *n=m; }
// all sums of k elements of F0 (multiset, nondecreasing indices) <= B_
static void sums(int k, size_t start, u64 acc, u64 **out, size_t *n, size_t *c){
  if(k==0){ push(out,n,c,acc); return; }
  for(size_t i=start;i<nF;i++){ u64 v=acc+F[i]; if(v>B_) break; sums(k-1,i,v,out,n,c); }
}
int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: m940 r A B listfile\n");return 1;}
  R=atoi(argv[1]); u64 A=strtoull(argv[2],0,10); B_=strtoull(argv[3],0,10);
  FILE*lf=fopen(argv[4],"w"); if(!lf){perror("list");return 1;}
  for(int n=2;np<200;n++){ int pr=1; for(int d=2;d*d<=n;d++) if(n%d==0){pr=0;break;} if(pr) primes[np++]=n; if(n>100000) break; }
  push(&F,&nF,&cF,0);           // 0 = "fewer summands"
  gen(0,1);                     // all r-full numbers <= B, including 1
  sortuniq(F,&nF);
  int p=R/2, q=R-p;
  u64 *Sp=0,*Sq=0; size_t nSp=0,cSp=0,nSq=0,cSq=0;
  sums(p,0,0,&Sp,&nSp,&cSp); sortuniq(Sp,&nSp);
  sums(q,0,0,&Sq,&nSq,&cSq); sortuniq(Sq,&nSq);
  fprintf(stderr,"r=%d |F0|=%zu (largest %llu) |Sp|=%zu |Sq|=%zu\n",R,nF,(unsigned long long)F[nF-1],nSp,nSq);
  const u64 W=1ull<<25; u64 *bm=malloc(W/8);
  size_t *ptr=calloc(nSp,sizeof(size_t));   // per s: first index in Sq with s+t >= L
  for(size_t i=0;i<nSp;i++){ u64 s=Sp[i]; size_t lo=0,hi=nSq; while(lo<hi){size_t m=(lo+hi)/2; if(Sp[i]+Sq[m]<A) lo=m+1; else hi=m;} ptr[i]=lo; (void)s; }
  u64 dec[20]={0}; u64 total=0, last=0; int haveLast=0;
  for(u64 L=A; L<=B_; L+=W){
    u64 H=L+W; if(H>B_+1) H=B_+1;
    memset(bm,0,W/8);
    for(size_t i=0;i<nSp;i++){
      u64 s=Sp[i]; if(s>=H) break;
      size_t j=ptr[i];
      while(j<nSq){ u64 v=s+Sq[j]; if(v>=H) break; u64 o=v-L; bm[o>>6]|=1ull<<(o&63); j++; }
      ptr[i]=j;
    }
    for(u64 n=L;n<H;n++){ u64 o=n-L; if(!((bm[o>>6]>>(o&63))&1)){
        total++; last=n; haveLast=1; fprintf(lf,"%llu\n",(unsigned long long)n);
        int d=0; u64 t=n; while(t>=10){t/=10;d++;} dec[d]++; } }
  }
  fclose(lf);
  printf("r=%d range [%llu,%llu] exceptions=%llu largest=%llu\n",R,(unsigned long long)A,(unsigned long long)B_,(unsigned long long)total,haveLast?(unsigned long long)last:0ull);
  u64 cum=0; for(int d=0;d<20;d++){ cum+=dec[d]; if(dec[d]||cum) printf("  below 10^%d: %llu\n",d+1,(unsigned long long)cum); }
  return 0;
}
