/* sei1.c — generator for the Erdős #149 census on circulant graphs.
   For each class of connection sets S (up to multiplication by units) of Circ(n,S) with more than
   B(D) edges it outputs a strong edge colouring with at most B(D) colours, where D is the degree and
   B(D) = 5*D^2/4 (D even), (5*D^2-2*D+1)/4 (D odd). Classes with at most B(D) edges print nothing.
   Line formats:
     n S D B C k c_0 ... c_{m-1}   (colouring with k<=B colours; edges in canonical order)
     n S D B FAIL best             (no colouring found; never happened for n <= 55)
   S is coded as sum of 2^(d-1) over d in S.
   Canonical edge order: for d in S increasing, for x = 0..n-1 (x = 0..n/2-1 if 2d = n): edge {x, x+d mod n}.
   Method: DSATUR on the conflict graph of the edges; random restarts and a tabu search as fallbacks.
   Usage: sei1 n [seed] [mode]   mode 0 = certificates, 1 = statistics only (stderr) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 64
#define MAXM 2048
#define W (MAXM/64)
typedef uint64_t u64;
static int n,h,m,D,B;
static int eu[MAXM],ev[MAXM];
static u64 cf[MAXM][W];          /* conflict graph on edges */
static int cdeg[MAXM];
static unsigned char adj[MAXN][MAXN];
static int col[MAXM],best[MAXM];
static u64 rs=88172645463325252ULL;
static inline u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int nw;
static void build(u64 S){
  int d,x; m=0; memset(adj,0,sizeof adj);
  for(d=1;d<=h;d++) if(S>>(d-1)&1){
    int lim=(2*d==n)?n/2:n;
    for(x=0;x<lim;x++){eu[m]=x;ev[m]=(x+d)%n;m++;}
    for(x=0;x<n;x++){adj[x][(x+d)%n]=1;adj[(x+d)%n][x]=1;}
  }
}
static void buildcf(void){
  int e,f; nw=(m+63)/64;
  for(e=0;e<m;e++){memset(cf[e],0,8*nw);cdeg[e]=0;}
  for(e=0;e<m;e++)for(f=e+1;f<m;f++){
    int a=eu[e],b=ev[e],c=eu[f],d=ev[f];
    if(a==c||a==d||b==c||b==d||adj[a][c]||adj[a][d]||adj[b][c]||adj[b][d]){
      cf[e][f>>6]|=1ULL<<(f&63);cf[f][e>>6]|=1ULL<<(e&63);cdeg[e]++;cdeg[f]++;}
  }
}
/* DSATUR greedy with random tie-breaking; returns number of colours */
static int dsatur(int randomize){
  static u64 used[MAXM][W]; /* colours used by neighbours: need up to MAXM colours */
  static int sat[MAXM],ud[MAXM];
  int e,i,k=0,done;
  for(e=0;e<m;e++){col[e]=-1;sat[e]=0;ud[e]=cdeg[e];memset(used[e],0,8*nw);}
  for(done=0;done<m;done++){
    int bv=-1,bs=-1,bd=-1;u64 br=0;
    for(e=0;e<m;e++) if(col[e]<0){
      u64 r=randomize?rnd():0;
      if(sat[e]>bs||(sat[e]==bs&&(ud[e]>bd||(ud[e]==bd&&r>br)))){bv=e;bs=sat[e];bd=ud[e];br=r;}
    }
    int c=0; while(used[bv][c>>6]>>(c&63)&1)c++;
    col[bv]=c; if(c+1>k)k=c+1;
    for(i=0;i<nw;i++){u64 w=cf[bv][i];while(w){int f=i*64+__builtin_ctzll(w);w&=w-1;
      if(col[f]<0){ud[f]--; if(!(used[f][c>>6]>>(c&63)&1)){used[f][c>>6]|=1ULL<<(c&63);sat[f]++;}}}}
  }
  return k;
}
/* TabuCol: try to find proper colouring with k colours starting from current col (colours >= k recoloured randomly) */
static int tabucol(int k,long maxit){
  static int *gam=NULL,*tabu=NULL; /* gam[e*k+c] = number of neighbours of e with colour c */
  static int cap=0;
  int e,c,i; long it;
  if((long)m*k>cap){cap=m*k+1000;gam=realloc(gam,sizeof(int)*cap);tabu=realloc(tabu,sizeof(int)*cap);}
  for(e=0;e<m;e++) if(col[e]>=k||col[e]<0) col[e]=rnd()%k;
  memset(gam,0,sizeof(int)*m*k); memset(tabu,0,sizeof(int)*m*k);
  for(e=0;e<m;e++)for(i=0;i<nw;i++){u64 w=cf[e][i];while(w){int f=i*64+__builtin_ctzll(w);w&=w-1;gam[e*k+col[f]]++;}}
  long conf=0; for(e=0;e<m;e++)conf+=gam[e*k+col[e]]; conf/=2;
  long bestc=conf;
  for(it=1;it<=maxit&&conf>0;it++){
    int be=-1,bc=-1,bdlt=1<<30,cnt=0;
    for(e=0;e<m;e++){int g0=gam[e*k+col[e]]; if(g0==0)continue;
      for(c=0;c<k;c++){ if(c==col[e])continue; int dl=gam[e*k+c]-g0;
        if(tabu[e*k+c]>it && !(conf+dl<bestc)) continue;
        if(dl<bdlt){bdlt=dl;be=e;bc=c;cnt=1;}
        else if(dl==bdlt){cnt++; if(rnd()%cnt==0){be=e;bc=c;}}
      }}
    if(be<0)continue;
    int oc=col[be]; col[be]=bc; conf+=bdlt;
    for(i=0;i<nw;i++){u64 w=cf[be][i];while(w){int f=i*64+__builtin_ctzll(w);w&=w-1;gam[f*k+oc]--;gam[f*k+bc]++;}}
    tabu[be*k+oc]=it+(int)(0.6*conf)+rnd()%10;
    if(conf<bestc)bestc=conf;
  }
  return conf==0;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); if(argc>2)rs^=strtoull(argv[2],0,10)*0x9E3779B97F4A7C15ULL; int mode=argc>3?atoi(argv[3]):0;
  h=n/2; int u,d; u64 S;
  /* units and their action on distance bits */
  int nu=0; static int perm[MAXN][MAXN]; 
  for(u=2;u<n;u++){int a=u,b=n;while(b){int t=a%b;a=b;b=t;} if(a!=1)continue; if(u>n-u)continue;
    for(d=1;d<=h;d++){int y=(int)((long)u*d%n); if(y>n-y)y=n-y; perm[nu][d-1]=y-1;} nu++;}
  /* byte tables */
  int nb=(h+7)/8; static u64 *tab; tab=malloc(sizeof(u64)*(size_t)(nu?nu:1)*nb*256);
  for(u=0;u<nu;u++)for(int b=0;b<nb;b++)for(int v=0;v<256;v++){u64 r=0;for(int j=0;j<8;j++)if((v>>j&1)&&b*8+j<h)r|=1ULL<<perm[u][b*8+j];tab[((size_t)u*nb+b)*256+v]=r;}
  long ncl=0,ntriv=0,ncol=0,nfail=0,nd0=0,ntabu=0; long hist[8]={0};
  double maxratio=0; 
  for(S=1;S<(1ULL<<h);S++){
    int canon=1;
    for(u=0;u<nu&&canon;u++){u64 r=0;for(int b=0;b<nb;b++)r|=tab[((size_t)u*nb+b)*256+((S>>(8*b))&255)]; if(r<S)canon=0;}
    if(!canon)continue;
    ncl++;
    D=2*__builtin_popcountll(S); if(n%2==0&&(S>>(h-1)&1))D--;
    B=(D%2==0)?5*D*D/4:(5*D*D-2*D+1)/4; int me=n*D/2;
    if(me<=B){ntriv++; continue;}
    build(S); buildcf();
    int k=dsatur(0),t,bk=k; memcpy(best,col,sizeof(int)*m);
    if(k>B){ for(t=0;t<30&&bk>B;t++){k=dsatur(1); if(k<bk){bk=k;memcpy(best,col,sizeof(int)*m);} } if(bk<=B)hist[1]++; }
    else hist[0]++;
    if(bk>B){ /* tabu */
      for(t=0;t<20&&bk>B;t++){ memcpy(col,best,sizeof(int)*m); /* merge colours >= B randomly */
        if(tabucol(B,200000L)){bk=B;memcpy(best,col,sizeof(int)*m);ntabu++;} }
    }
    if(bk>B){nfail++; printf("%d %llu %d %d FAIL %d\n",n,(unsigned long long)S,D,B,bk); fflush(stdout); continue;}
    ncol++; { double r=(double)bk/(D*D); if(r>maxratio)maxratio=r; }
    if(mode==0){ printf("%d %llu %d %d C %d",n,(unsigned long long)S,D,B,bk); for(int e=0;e<m;e++)printf(" %d",best[e]); printf("\n"); }
  }
  fprintf(stderr,"n=%d classes=%ld trivial=%ld coloured=%ld (dsatur %ld, rand %ld, tabu %ld) FAIL=%ld maxratio(found)=%.4f\n",n,ncl,ntriv,ncol,hist[0],hist[1],ntabu,nfail,maxratio);
  return 0;
}
