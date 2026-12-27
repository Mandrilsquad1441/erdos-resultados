// sa.c (SOLVER): simulated annealing for a Turan (n,5,3)-system with K triples, started from the mono triples of a graph
// (stdin: n + hex rows) with (mono-K) triples dropped. cost = number of 5-sets containing no chosen triple.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
static int n; static uint32_t adj[40]; static long C[41][6];
static unsigned long long s=88172645463325252ULL; static inline unsigned long long rnd(){ s^=s<<13; s^=s>>7; s^=s<<17; return s; }
static inline double urand(){ return (double)(rnd()>>11)/9007199254740992.0; }
static inline int E(int a,int b){ return (adj[a]>>b)&1; }
static int T[4000][3]; static int NT; static unsigned char *cnt; static char in[4000]; static int *f5;
static int per;
static long r5(int a,int b,int c,int x,int y){ int v[5]={a,b,c,x,y}; for(int i=1;i<5;i++){ int k=v[i],j=i-1; while(j>=0&&v[j]>k){v[j+1]=v[j];j--;} v[j+1]=k; } return C[v[0]][1]+C[v[1]][2]+C[v[2]][3]+C[v[3]][4]+C[v[4]][5]; }
int main(int argc,char**argv){ int K=atoi(argv[1]); double secs=atof(argv[2]); double T0=atof(argv[3]); if(argc>4) s^=strtoull(argv[4],0,10)*0x9E3779B97F4A7C15ULL; for(int i=0;i<10;i++) rnd();
  if(scanf("%d",&n)!=1) return 1; for(int i=0;i<n;i++){ unsigned x; if(scanf("%x",&x)!=1) return 1; adj[i]=x; }
  for(int i=0;i<=40;i++){ C[i][0]=1; for(int k=1;k<=5;k++) C[i][k]= i==0?0:C[i-1][k-1]+C[i-1][k]; }
  per=(n-3)*(n-4)/2; NT=0; for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)for(int c=b+1;c<n;c++){ T[NT][0]=a;T[NT][1]=b;T[NT][2]=c; NT++; }
  f5=malloc(sizeof(int)*NT*per); for(int t=0;t<NT;t++){ int a=T[t][0],b=T[t][1],c=T[t][2],k=0; for(int x=0;x<n;x++){ if(x==a||x==b||x==c) continue; for(int y=x+1;y<n;y++){ if(y==a||y==b||y==c) continue; f5[t*per+k++]=r5(a,b,c,x,y); } } }
  long n5=C[n][5]; cnt=calloc(n5,1); int size=0; int *inl=malloc(sizeof(int)*NT), *outl=malloc(sizeof(int)*NT);
  for(int t=0;t<NT;t++){ int e=E(T[t][0],T[t][1])+E(T[t][0],T[t][2])+E(T[t][1],T[t][2]); in[t]=(e==0||e==3); if(in[t]) size++; }
  while(size>K){ int t=rnd()%NT; if(in[t]){in[t]=0;size--;} } while(size<K){ int t=rnd()%NT; if(!in[t]){in[t]=1;size++;} }
  int ni=0,no=0; for(int t=0;t<NT;t++){ if(in[t]){ inl[ni++]=t; for(int k=0;k<per;k++) cnt[f5[t*per+k]]++; } else outl[no++]=t; }
  long cost=0; for(long i=0;i<n5;i++) if(!cnt[i]) cost++; long best=cost; printf("start K=%d cost=%ld\n",K,cost); fflush(stdout);
  clock_t t0=clock(); long it=0; double Tm=T0;
  while(cost>0){ it++; if((it&0xFFFF)==0){ double el=(double)(clock()-t0)/CLOCKS_PER_SEC; if(el>secs) break; Tm=T0*(1-el/secs)+0.02; }
    int ii=rnd()%ni, oo=rnd()%no; int tr=inl[ii], ta=outl[oo]; long d=0; int *p=f5+tr*per, *q=f5+ta*per;
    for(int k=0;k<per;k++) if(--cnt[p[k]]==0) d++;
    for(int k=0;k<per;k++) if(cnt[q[k]]++==0) d--;
    if(d<=0 || urand()<exp(-d/Tm)){ cost+=d; inl[ii]=ta; outl[oo]=tr; in[tr]=0; in[ta]=1; if(cost<best){ best=cost; } }
    else { for(int k=0;k<per;k++) cnt[q[k]]--; for(int k=0;k<per;k++) cnt[p[k]]++; } }
  printf("END K=%d cost=%ld best=%ld its=%ld\n",K,cost,best,it);
  if(cost==0){ printf("SYSTEM %d\n",K); for(int t=0;t<NT;t++) if(in[t]) printf("%d %d %d\n",T[t][0],T[t][1],T[t][2]); }
  return 0; }
