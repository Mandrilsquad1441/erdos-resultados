// Bose-Chowla (GF(q^3)) and Singer (GF(q^4)) B_3 sets for all generators gamma (deduplicated lines),
// all dilations u, all windows of k cyclically consecutive elements. Keeps the best NT spans per k.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static int p,N; static long Q; static int *expt; static int *logt; static int poly[64];
static long ipow(long b,int e){long r=1;while(e--)r*=b;return r;}
static int addc(int a,int b){int r=0;long pw=1;for(int i=0;i<N;i++){int da=a%p,db=b%p;a/=p;b/=p;r+=((da+db)%p)*pw;pw*=p;}return r;}
static int mulx(int a){ int d[64]; for(int i=0;i<N;i++){d[i]=a%p;a/=p;}
  int top=d[N-1]; for(int i=N-1;i>0;i--) d[i]=d[i-1]; d[0]=0;
  for(int i=0;i<N;i++) d[i]=((d[i]-top*poly[i])%p+p)%p;
  int r=0; long pw=1; for(int i=0;i<N;i++){r+=d[i]*pw;pw*=p;} return r; }
static int tryprim(void){ int a=1; memset(logt,-1,sizeof(int)*Q);
  for(long i=0;i<Q-1;i++){ if(logt[a]!=-1) return 0; logt[a]=i; expt[i]=a; a=mulx(a);} return a==1; }
static long gcdl(long a,long b){while(b){long t=a%b;a=b;b=t;}return a;}
static int cmpl(const void*a,const void*b){long x=*(long*)a,y=*(long*)b;return x<y?-1:x>y;}
#define NT 8
typedef struct { long span; long set[64]; } Rec;
static Rec best[64][NT]; static int nb[64];
static void consider(int k,long span,long *B,long n,long i,long M){
  // insert if among NT best distinct spans/sets
  Rec r; r.span=span; long base=B[i]; for(int t=0;t<k;t++){ long v=B[(i+t)%n]-base; if(v<0)v+=M; r.set[t]=v; }
  for(int j=0;j<nb[k];j++){ if(best[k][j].span==span){ int same=1; for(int t=0;t<k;t++) if(best[k][j].set[t]!=r.set[t]){same=0;break;} if(same) return; } }
  if(nb[k]<NT){ best[k][nb[k]++]=r; } else { int w=0; for(int j=1;j<NT;j++) if(best[k][j].span>best[k][w].span) w=j; if(span<best[k][w].span) best[k][w]=r; else return; }
}
int main(int argc,char**argv){
  if(argc<6){fprintf(stderr,"usage: p m type(B|S) kmin kmax [maxlines] [seconds]\n");return 1;}
  p=atoi(argv[1]); int m=atoi(argv[2]); char ty=argv[3][0]; int kmin=atoi(argv[4]), kmax=atoi(argv[5]);
  long maxlines=argc>6?atol(argv[6]):1000000; double tl=argc>7?atof(argv[7]):1e9;
  int h1 = ty=='B'?3:4; N=m*h1; Q=ipow(p,N); long q=ipow(p,m);
  expt=malloc(sizeof(int)*Q); logt=malloc(sizeof(int)*Q); srand(12345);
  for(;;){ for(int i=0;i<N;i++) poly[i]=rand()%p; if(poly[0]==0) continue; if(tryprim()) break; }
  long M = ty=='B'? Q-1 : (Q-1)/(q-1);
  long n = ty=='B'? q : q+1; if(kmax>n) kmax=n;
  long *A=malloc(sizeof(long)*(n+1)), *B=malloc(sizeof(long)*(n+1));
  long sub = ty=='B' ? (Q-1)/(q-1) : (Q-1)/(q*q-1); // gamma in GF(q) iff log divisible by (Q-1)/(q-1); in GF(q^2) iff divisible by (Q-1)/(q^2-1)
  // dedupe sets via hash table
  long HS=1<<20; uint64_t *H=calloc(HS,8); long nlines=0; clock_t t0=clock();
  char *seen=malloc(M);
  for(long b=1;b<Q-1 && nlines<maxlines;b++){
    if(b % sub == 0) continue; // gamma in subfield
    if((double)(clock()-t0)/CLOCKS_PER_SEC>tl) break;
    int g=expt[b]; long t=0;
    for(long j=0;j<q;j++){ int c = j==0? 0 : expt[(j-1)*((Q-1)/(q-1))]; int e=addc(g,c); A[t++]=((long)logt[e])%M; }
    if(ty=='S') A[t++]=0;
    qsort(A,n,sizeof(long),cmpl);
    // normalize translation: min-rotation canonical? use set with A[0] shifted to 0 (translation by -A[0])
    long a0=A[0]; for(long i=0;i<n;i++) A[i]-=a0;
    uint64_t hv=1469598103934665603ULL; for(long i=0;i<n;i++){hv^=A[i];hv*=1099511628211ULL;} if(hv==0)hv=1;
    long hp=hv&(HS-1); int dup=0; while(H[hp]){ if(H[hp]==hv){dup=1;break;} hp=(hp+1)&(HS-1);} if(dup) continue; H[hp]=hv;
    // verify B3 mod M
    memset(seen,0,M); int bad=0; for(long i=0;i<n&&!bad;i++)for(long j=i;j<n&&!bad;j++)for(long l=j;l<n;l++){long s=(A[i]+A[j]+A[l])%M; if(seen[s]){bad=1;break;} seen[s]=1;}
    if(bad){ fprintf(stderr,"not B3 at b=%ld\n",b); continue; }
    nlines++;
    for(long u=1;u<M;u++){ if(gcdl(u,M)!=1) continue;
      for(long i=0;i<n;i++) B[i]=(A[i]*u)%M; qsort(B,n,sizeof(long),cmpl);
      for(int k=kmin;k<=kmax;k++){ long thr = nb[k]<NT? (1L<<60) : 0; if(nb[k]==NT){ for(int j=0;j<NT;j++) if(best[k][j].span>thr) thr=best[k][j].span; }
        for(long i=0;i<n;i++){ long j=i+k-1; long sp = j<n? B[j]-B[i] : B[j-n]+M-B[i]; if(sp<thr || (nb[k]<NT)) { consider(k,sp,B,n,i,M); if(nb[k]==NT){ thr=0; for(int jj=0;jj<NT;jj++) if(best[k][jj].span>thr) thr=best[k][jj].span; } } } } }
  }
  fprintf(stderr,"q=%ld %c M=%ld n=%ld lines=%ld time=%.1fs\n",q,ty,M,n,nlines,(double)(clock()-t0)/CLOCKS_PER_SEC);
  for(int k=kmin;k<=kmax;k++){ // sort recs
    for(int a=0;a<nb[k];a++)for(int c=a+1;c<nb[k];c++) if(best[k][c].span<best[k][a].span){Rec t=best[k][a];best[k][a]=best[k][c];best[k][c]=t;}
    for(int j=0;j<nb[k];j++){ printf("%c q=%ld k=%d span=%ld :",ty,q,k,best[k][j].span); for(int t=0;t<k;t++) printf(" %ld",best[k][j].set[t]); printf("\n"); } }
}
