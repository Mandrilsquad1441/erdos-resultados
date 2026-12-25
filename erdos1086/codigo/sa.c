// Simulated annealing: n points in W x H integer box, maximise #triples with |det| == D.
// usage: sa n W H D iters restarts seed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
static uint64_t s[2];
static inline uint64_t rnd(void){uint64_t a=s[0],b=s[1];s[0]=b;a^=a<<23;s[1]=a^b^(a>>17)^(b>>26);return s[1]+b;}
static inline double ru(void){return (rnd()>>11)*(1.0/9007199254740992.0);}
int n,W,H,D; int px[64],py[64]; unsigned char occ[64][64];
static inline int cnt(int i,int x,int y){ // triangles through point at (x,y) replacing index i
  int c=0;
  for(int a=0;a<n;a++){ if(a==i)continue; int ax=px[a]-x, ay=py[a]-y;
    for(int b=a+1;b<n;b++){ if(b==i)continue; int d=ax*(py[b]-y)-ay*(px[b]-x); if(d==D||d==-D)c++; } }
  return c; }
int total(void){int c=0;for(int i=0;i<n;i++)for(int a=i+1;a<n;a++)for(int b=a+1;b<n;b++){int d=(px[a]-px[i])*(py[b]-py[i])-(py[a]-py[i])*(px[b]-px[i]);if(d==D||d==-D)c++;}return c;}
int main(int argc,char**argv){
  n=atoi(argv[1]);W=atoi(argv[2]);H=atoi(argv[3]);D=atoi(argv[4]);long iters=atol(argv[5]);int R=atoi(argv[6]);uint64_t seed=atoll(argv[7]);
  double T0=argc>8?atof(argv[8]):1.5, T1=argc>9?atof(argv[9]):0.25;
  s[0]=seed*0x9E3779B97F4A7C15ULL+1;s[1]=seed^0xD1B54A32D192ED03ULL;for(int i=0;i<20;i++)rnd();
  int gbest=0;
  for(int r=0;r<R;r++){
    for(int x=0;x<W;x++)for(int y=0;y<H;y++)occ[x][y]=0;
    // start clustered
    int cx=W/2, cy=H/2;
    for(int i=0;i<n;i++){int x,y;do{x=cx-3+rnd()%7;y=cy-3+rnd()%7; if(x<0)x=0;if(x>=W)x=W-1;if(y<0)y=0;if(y>=H)y=H-1;}while(occ[x][y]);px[i]=x;py[i]=y;occ[x][y]=1;}
    int cur=total(),best=cur; int bx[64],by[64];
    for(long it=0;it<iters;it++){
      double T=T0*pow(T1/T0,(double)it/iters);
      int i=rnd()%n; int x,y;
      if(rnd()&1){ x=px[i]+(int)(rnd()%5)-2; y=py[i]+(int)(rnd()%5)-2; }
      else { int j=rnd()%n; x=px[j]+(int)(rnd()%7)-3; y=py[j]+(int)(rnd()%7)-3; }
      if(x<0||y<0||x>=W||y>=H||occ[x][y])continue;
      int o=cnt(i,px[i],py[i]), nw=cnt(i,x,y); int d=nw-o;
      if(d>=0||ru()<exp(d/T)){occ[px[i]][py[i]]=0;px[i]=x;py[i]=y;occ[x][y]=1;cur+=d;
        if(cur>best){best=cur;for(int k=0;k<n;k++){bx[k]=px[k];by[k]=py[k];}}}
    }
    for(int k=0;k<n;k++){px[k]=bx[k];py[k]=by[k];}
    if(total()!=best){printf("MISMATCH\n");return 1;}
    if(best>=gbest){gbest=best;printf("n=%d D=%d box=%dx%d seed=%llu r=%d best=%d pts:",n,D,W,H,(unsigned long long)seed,r,best);for(int k=0;k<n;k++)printf(" %d,%d",bx[k],by[k]);printf("\n");fflush(stdout);}
  }
  return 0;}
