// annealer: maximize number of distinct R values for n-subsets of a universe in Z[zeta_m]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define MAXF 8
#define MAXN 80
static int m,f,M; static int red[64][MAXF]; static int (*P)[MAXF]; static double *X,*Y;
static uint32_t *T; // M*M class ids
static uint64_t rs=88172645463325252ULL;
static inline uint64_t rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static inline double urand(){return (rnd()>>11)*(1.0/9007199254740992.0);}
typedef struct {uint64_t h; uint32_t id;} HE;
static HE *ht; static uint64_t hmask; static uint32_t nclass=0;
static uint32_t classof(long long *v){
  uint64_t h=1469598103934665603ULL; for(int i=0;i<f;i++){h^=(uint64_t)v[i]+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2); h*=1099511628211ULL;}
  if(h==0)h=1; uint64_t k=h&hmask;
  while(ht[k].h){ if(ht[k].h==h) return ht[k].id; k=(k+1)&hmask;}
  ht[k].h=h; ht[k].id=nclass++; return ht[k].id;
}
int n; int S[MAXN]; uint32_t D[MAXN][MAXN]; int R[MAXN];
static inline int rowR(int i){ int c=0; for(int j=0;j<n;j++){ if(j==i)continue; uint32_t d=D[i][j]; int dup=0; for(int k=0;k<j;k++){ if(k!=i && D[i][k]==d){dup=1;break;} } c+=!dup;} return c;}
static double energy(int *Dout){ int cnt[MAXN+1]; memset(cnt,0,sizeof cnt); for(int i=0;i<n;i++)cnt[R[i]]++; int d=0; double e=0; for(int v=0;v<=n;v++){ if(cnt[v]){d++; e+=cnt[v]*cnt[v];} } *Dout=d; return -10.0*d+e; }
int main(int argc,char**argv){
  if(argc<7){fprintf(stderr,"ann univ n target iters seed T0 [T1]\n");return 1;}
  FILE*fp=fopen(argv[1],"r"); n=atoi(argv[2]); int target=atoi(argv[3]); long long iters=atoll(argv[4]); rs^=(uint64_t)atoll(argv[5])*0x9E3779B97F4A7C15ULL; for(int i=0;i<20;i++)rnd();
  double T0=atof(argv[6]), T1=argc>7?atof(argv[7]):0.15;
  if(fscanf(fp,"%d %d %d",&m,&f,&M)!=3)return 1;
  for(int k=0;k<m;k++)for(int j=0;j<f;j++)fscanf(fp,"%d",&red[k][j]);
  P=malloc(sizeof(int[MAXF])*M); X=malloc(8*M);Y=malloc(8*M);
  for(int i=0;i<M;i++){for(int j=0;j<f;j++)fscanf(fp,"%d",&P[i][j]); fscanf(fp,"%lf %lf",&X[i],&Y[i]);}
  fclose(fp);
  uint64_t hs=1; while(hs<(uint64_t)M*M) hs<<=1; if(hs>(1ULL<<26)) hs=1ULL<<26; hmask=hs-1; ht=calloc(hs,sizeof(HE));
  T=malloc((size_t)M*M*4);
  for(int a=0;a<M;a++)for(int b=a;b<M;b++){ int d[MAXF]; long long v[MAXF]; for(int i=0;i<f;i++){d[i]=P[a][i]-P[b][i]; v[i]=0;}
    for(int i=0;i<f;i++) if(d[i]) for(int j=0;j<f;j++) if(d[j]){ int k=((i-j)%m+m)%m; long long c=(long long)d[i]*d[j]; for(int t=0;t<f;t++) v[t]+=c*red[k][t]; }
    uint32_t id=classof(v); T[(size_t)a*M+b]=id; T[(size_t)b*M+a]=id; }
  fprintf(stderr,"M=%d classes=%u\n",M,nclass);
  int best=0; long long restarts=0;
  while(1){
    // random start: pick distinct points
    for(int i=0;i<n;i++){ int ok; do{ S[i]=rnd()%M; ok=1; for(int j=0;j<i;j++) if(S[j]==S[i]) ok=0; }while(!ok); }
    for(int i=0;i<n;i++)for(int j=0;j<n;j++) D[i][j]=T[(size_t)S[i]*M+S[j]];
    for(int i=0;i<n;i++)R[i]=rowR(i);
    int d; double e=energy(&d);
    for(long long it=0;it<iters;it++){
      double Tt=T0*pow(T1/T0,(double)it/iters);
      int i=rnd()%n; int t; int ok; do{ t=rnd()%M; ok=1; for(int j=0;j<n;j++) if(S[j]==t) ok=0; }while(!ok);
      int olds=S[i]; int oldR[MAXN]; memcpy(oldR,R,sizeof(int)*n); uint32_t oldrow[MAXN]; memcpy(oldrow,D[i],4*n);
      S[i]=t;
      for(int j=0;j<n;j++){ if(j==i)continue; uint32_t x=T[(size_t)t*M+S[j]]; uint32_t o=D[j][i]; if(x!=o){ int co=0,cx=0; for(int k=0;k<n;k++){ if(k==j||k==i)continue; co+=(D[j][k]==o); cx+=(D[j][k]==x);} R[j]+= (cx==0)-(co==0); } D[i][j]=x; D[j][i]=x; }
      D[i][i]=T[(size_t)t*M+t]; R[i]=rowR(i);
      int d2; double e2=energy(&d2);
      if(e2<=e || urand()<exp((e-e2)/Tt)){ e=e2; d=d2;
        if(d>best || d>=target){ if(d>best)best=d; printf("D=%d n=%d m=%d :",d,n,m); for(int a=0;a<n;a++){ printf(" ["); for(int j=0;j<f;j++)printf("%d%s",P[S[a]][j],j<f-1?",":""); printf("]"); } printf(" R:"); for(int a=0;a<n;a++)printf(" %d",R[a]); printf("\n"); fflush(stdout); if(d>=target) return 0; }
      } else { S[i]=olds; memcpy(R,oldR,sizeof(int)*n); for(int j=0;j<n;j++){ D[i][j]=oldrow[j]; D[j][i]=oldrow[j]; } }
    }
    restarts++; if(restarts%10==0) {fprintf(stderr,"restarts=%lld best=%d\n",restarts,best);}
  }
}
