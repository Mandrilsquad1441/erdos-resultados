// Simulated annealing over positive integer weight vectors for Erdos #1100 (iii).
// score = number of consecutive subset sums (sorted) with disjoint supports.
// usage: sa k seedfile rngseed iters T0 T1 scale outfile
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef int64_t i64; typedef uint32_t u32;
static uint64_t rs;
static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs; }
static inline double urnd(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
#define MAXK 20
static int k; static i64 w[MAXK];
static i64 *Sv,*Tv; static u32 *Sm,*Tm; static int n; // sorted sums of the others
static void build(int skip){
  n=1; Sv[0]=0; Sm[0]=0;
  for(int j=0;j<k;j++){ if(j==skip) continue; i64 x=w[j]; u32 bit=1u<<j;
    int a=0,b=0,c=0;
    while(a<n||b<n){
      if(b>=n || (a<n && Sv[a]<=Sv[b]+x)){ Tv[c]=Sv[a]; Tm[c]=Sm[a]; a++; }
      else { Tv[c]=Sv[b]+x; Tm[c]=Sm[b]|bit; b++; }
      c++; }
    n=c; i64*tv=Sv;Sv=Tv;Tv=tv; u32*tm=Sm;Sm=Tm;Tm=tm; }
}
// score of merge(S, S+x); -1 on tie
static int evalx(i64 x, u32 bit){
  int a=0,b=0,cnt=-1; i64 pv=-1; u32 pm=0xffffffffu;
  while(a<n||b<n){ i64 v; u32 m;
    if(b>=n || (a<n && Sv[a]<Sv[b]+x)){ v=Sv[a]; m=Sm[a]; a++; }
    else { v=Sv[b]+x; m=Sm[b]|bit; b++; }
    if(v==pv) return -1;
    cnt += ((m&pm)==0); pv=v; pm=m; }
  return cnt;
}
static int lowerb(i64 t){ int lo=0,hi=n; while(lo<hi){int mid=(lo+hi)/2; if(Sv[mid]<t) lo=mid+1; else hi=mid;} return lo; }
int main(int argc,char**argv){
  if(argc<9){fprintf(stderr,"usage\n");return 1;}
  k=atoi(argv[1]); FILE*f=fopen(argv[2],"r"); rs=strtoull(argv[3],0,10)*0x9E3779B97F4A7C15ULL+12345; 
  long iters=atol(argv[4]); double T0=atof(argv[5]),T1=atof(argv[6]); i64 scale=atoll(argv[7]);
  for(int i=0;i<k;i++){ if(fscanf(f,"%lld",(long long*)&w[i])!=1){fprintf(stderr,"seed short\n");return 1;} w[i]*=scale; }
  fclose(f);
  int N=1<<k; Sv=malloc(8*N);Tv=malloc(8*N);Sm=malloc(4*N);Tm=malloc(4*N);
  build(0); int cur=evalx(w[0],1u); int best=cur; i64 bw[MAXK]; memcpy(bw,w,sizeof w);
  fprintf(stderr,"start score %d\n",cur);
  long it=0; int chain=atoi(argc>9?argv[9]:"300");
  while(it<iters){
    int i=rnd()%k; build(i); u32 bit=1u<<i;
    for(int c=0;c<chain;c++,it++){
      double T=T0*pow(T1/T0,(double)it/iters);
      i64 d; int r=rnd()%4;
      if(r<2){ // local: difference near current w[i]
        int a=rnd()%n; i64 t=Sv[a]-w[i]; int j=lowerb(t); int span=(r==0)?3:40; j+= (int)(rnd()%(2*span+1))-span;
        if(j<0||j>=n) continue; d=Sv[a]-Sv[j]; }
      else { int a=rnd()%n,b=rnd()%n; d=Sv[a]-Sv[b]; }
      if(d<0)d=-d; i64 x=d+((rnd()&1)?1:-1); if(x<=0||x==w[i]) continue;
      if(x>((i64)1<<55)) continue;
      int s=evalx(x,bit); if(s<0) continue;
      if(s>=cur || urnd()<exp((s-cur)/T)){ w[i]=x; cur=s;
        if(cur>best){ best=cur; memcpy(bw,w,sizeof w);
          FILE*o=fopen(argv[8],"a"); fprintf(o,"%d %d :",k,best); for(int j=0;j<k;j++)fprintf(o," %lld",(long long)bw[j]); fprintf(o,"\n"); fclose(o);
          fprintf(stderr,"it %ld best %d T %.3f\n",it,best,T); } }
    }
  }
  fprintf(stderr,"final best %d cur %d\n",best,cur);
  return 0;
}
