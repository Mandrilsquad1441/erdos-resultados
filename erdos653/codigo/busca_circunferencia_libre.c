// "exotic circle" search: p=(0,0), q=(1,0); KA fixed circles about p (radii^2 incl. 1), KB circles about q:
// 1, KB-2 fixed values from Lambda, and one free radius^2 t. Candidate t = roots of single coincidence events;
// t's hit by >= Mmin events are evaluated numerically over all (n-2)-subsets of the cells.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define EPS 1e-9
static int n,target,KA,KB,Mmin; static double Lam[200]; static int NL;
static double FX[64],FY[64]; static int NF; static double U[8],V[8];
static double cand[200000]; static int nc;
static long long ncombo=0,neval=0,nsub=0,nfound=0; static int bestD=0;
static uint64_t rsd=88172645463325252ULL; static inline uint64_t rnd(){rsd^=rsd<<13;rsd^=rsd>>7;rsd^=rsd<<17;return rsd;}
static int NRS=3,NMV=1500,TEMP=30;
static int cmpd(const void*a,const void*b){double x=*(double*)a,y=*(double*)b;return x<y?-1:x>y;}
static void addt(double t,double u){ double lo=(1-sqrt(u))*(1-sqrt(u)), hi=(1+sqrt(u))*(1+sqrt(u)); if(t>lo+1e-7&&t<hi-1e-7&&nc<200000) cand[nc++]=t; }
typedef struct{double v;int i,j;}DV; static int cmpdv(const void*a,const void*b){double x=((DV*)a)->v,y=((DV*)b)->v;return x<y?-1:x>y;}
static void evalt(double t){
  double PX[64],PY[64]; int np=NF; memcpy(PX,FX,sizeof(double)*NF); memcpy(PY,FY,sizeof(double)*NF);
  for(int i=0;i<KA;i++){ double u=U[i]; double x=(1+u-t)/2, h2=u-x*x; if(h2<1e-9)continue; double y=sqrt(h2); PX[np]=x;PY[np]=y;np++; PX[np]=x;PY[np]=-y;np++; }
  if(np<n) return;
  for(int i=0;i<np;i++)for(int j=i+1;j<np;j++){ double dx=PX[i]-PX[j],dy=PY[i]-PY[j]; if(dx*dx+dy*dy<1e-10) return; }
  static DV dv[64*64]; int nd=0; for(int i=0;i<np;i++)for(int j=i+1;j<np;j++){ double dx=PX[i]-PX[j],dy=PY[i]-PY[j]; dv[nd].v=dx*dx+dy*dy; dv[nd].i=i; dv[nd].j=j; nd++; }
  qsort(dv,nd,sizeof(DV),cmpdv); static uint16_t L[64][64]; int id=0; for(int k=0;k<nd;k++){ if(k>0 && dv[k].v-dv[k-1].v>1e-7) id++; L[dv[k].i][dv[k].j]=id; L[dv[k].j][dv[k].i]=id; }
  int nid=id+1; int W=(nid+63)/64; int c=np-2; int k=n-2; neval++;
  if(c<k+1) return;
  // local search over k-subsets of the c cells (restarts x moves), energy = -10*D + sum cnt^2
  for(int rs0=0;rs0<NRS;rs0++){
    int in[64]; int sel[66]; for(int i=0;i<c;i++)in[i]=0; { int m=0; while(m<k){ int r=rnd()%c; if(!in[r]){in[r]=1;m++;} } }
    double e=1e9; int d=0; int Rv[66];
    for(int it=0;it<=NMV;it++){
      int a=-1,b=-1; if(it>0){ do{a=rnd()%c;}while(!in[a]); do{b=rnd()%c;}while(in[b]); in[a]=0; in[b]=1; }
      int m=2; sel[0]=0; sel[1]=1; for(int i=0;i<c;i++) if(in[i]) sel[m++]=i+2;
      int cnt[70]; memset(cnt,0,sizeof(int)*(n+1)); int d2=0; double e2=0; int R2[66];
      for(int i=0;i<n;i++){ uint64_t bs[36]; for(int w=0;w<W;w++)bs[w]=0; int x=sel[i]; for(int j=0;j<n;j++){ if(j==i)continue; int q=L[x][sel[j]]; bs[q>>6]|=1ULL<<(q&63);} int r=0; for(int w=0;w<W;w++) r+=__builtin_popcountll(bs[w]); R2[i]=r; cnt[r]++; }
      for(int v=0;v<=n;v++) if(cnt[v]){ d2++; e2+=cnt[v]*cnt[v]; } e2-=10.0*d2; nsub++;
      if(it==0 || e2<=e || (rnd()%1000)<TEMP){ e=e2; d=d2; memcpy(Rv,R2,sizeof(int)*n);
        if(d>bestD){bestD=d; fprintf(stderr,"best D=%d (t=%.12f)\n",d,t);}
        if(d>=target){ nfound++; printf("D=%d n=%d t=%.15f U:",d,n,t); for(int i=0;i<KA;i++)printf(" %.12f",U[i]); printf(" V:"); for(int i=0;i<KB-1;i++)printf(" %.12f",V[i]); printf(" pts:"); for(int i=0;i<n;i++)printf(" (%.12f,%.12f)",PX[sel[i]],PY[sel[i]]); printf(" R:"); for(int i=0;i<n;i++)printf(" %d",Rv[i]); printf("\n"); fflush(stdout); return; }
      } else { in[a]=1; in[b]=0; }
    }
  }
}
static void combo(void){
  ncombo++; NF=0; FX[NF]=0;FY[NF]=0;NF++; FX[NF]=1;FY[NF]=0;NF++;
  for(int i=0;i<KA;i++)for(int j=0;j<KB-1;j++){ double u=U[i],v=V[j]; double x=(1+u-v)/2,h2=u-x*x; if(h2<-1e-9)continue; if(h2<1e-9){ if(fabs(x)<1e-9||fabs(x-1)<1e-9)continue; FX[NF]=x;FY[NF]=0;NF++; continue;} double y=sqrt(h2); FX[NF]=x;FY[NF]=y;NF++; FX[NF]=x;FY[NF]=-y;NF++; }
  if(NF-2+2*KA<n-2) return;
  nc=0;
  // events (a)
  for(int l=2;l<NF;l++){ double a=FX[l],b=FY[l]; double D[64]; int ndd=0; for(int x=0;x<NF;x++){ if(x==l)continue; double dx=a-FX[x],dy=b-FY[x]; double d=dx*dx+dy*dy; int dup=0; for(int k=0;k<ndd;k++) if(fabs(D[k]-d)<1e-9)dup=1; if(!dup)D[ndd++]=d; }
    for(int i=0;i<KA;i++){ double u=U[i]; for(int k=0;k<ndd;k++){ double c=u+a*a+b*b-D[k];
        if(fabs(b)<1e-9){ if(fabs(a)>1e-9){ double x=c/(2*a); if(u-x*x>1e-9) addt(1+u-2*x,u);} }
        else { double A2=4*(a*a+b*b), B2=-4*a*c, C2=c*c-4*b*b*u; double disc=B2*B2-4*A2*C2; if(disc<-1e-12)continue; if(disc<0)disc=0; double s=sqrt(disc); for(int sg=-1;sg<=1;sg+=2){ double x=(-B2+sg*s)/(2*A2); if(u-x*x>1e-9) addt(1+u-2*x,u);} } } } }
  // events (c)
  for(int i=0;i<KA;i++){ double u=U[i]; for(int X=0;X<NF;X++)for(int Y=X+1;Y<NF;Y++){ double dx=FX[Y]-FX[X],dy=FY[Y]-FY[X]; double k=FX[Y]*FX[Y]+FY[Y]*FY[Y]-FX[X]*FX[X]-FY[X]*FY[X];
      if(fabs(dy)<1e-9){ if(fabs(dx)<1e-9)continue; double x=k/(2*dx); if(u-x*x>1e-9) addt(1+u-2*x,u); }
      else { double A2=dx*dx+dy*dy,B2=-k*dx,C2=k*k/4-u*dy*dy; double disc=B2*B2-4*A2*C2; if(disc<-1e-12)continue; if(disc<0)disc=0; double s=sqrt(disc); for(int sg=-1;sg<=1;sg+=2){ double x=(-B2+sg*s)/(2*A2); if(u-x*x>1e-9) addt(1+u-2*x,u);} } } }
  qsort(cand,nc,sizeof(double),cmpd);
  for(int i=0;i<nc;){ int j=i; while(j<nc && cand[j]-cand[i]<1e-8) j++; if(getenv("HIST")) printf("t=%.9f mult=%d\n",cand[(i+j)/2],j-i); if(j-i>=Mmin){ double t=cand[(i+j)/2]; int bad=0; for(int k=0;k<KB-1;k++) if(fabs(t-V[k])<1e-7) bad=1; if(!bad) evalt(t); } i=j; }
}
int main(int argc,char**argv){
  if(argc<7){fprintf(stderr,"exo lambda.txt n target KA KB Mmin [fixedU... ]\n");return 1;}
  FILE*f=fopen(argv[1],"r"); while(fscanf(f,"%lf",&Lam[NL])==1)NL++; fclose(f);
  if(argc>7)NRS=atoi(argv[7]); if(argc>8)NMV=atoi(argv[8]); if(argc>9)TEMP=atoi(argv[9]);
  n=atoi(argv[2]);target=atoi(argv[3]);KA=atoi(argv[4]);KB=atoi(argv[5]);Mmin=atoi(argv[6]);
  int ia[8],ib[8]; int ka=KA-1,kb=KB-2; U[0]=1; V[0]=1;
  for(int i=0;i<ka;i++)ia[i]=i;
  while(1){ for(int i=0;i<ka;i++)U[i+1]=Lam[ia[i]];
    for(int i=0;i<kb;i++)ib[i]=i;
    while(1){ for(int i=0;i<kb;i++)V[i+1]=Lam[ib[i]]; combo();
      if(kb==0)break; int i=kb-1; while(i>=0&&ib[i]==NL-kb+i)i--; if(i<0)break; ib[i]++; for(int j=i+1;j<kb;j++)ib[j]=ib[j-1]+1; }
    if(ka==0)break; int i=ka-1; while(i>=0&&ia[i]==NL-ka+i)i--; if(i<0)break; ia[i]++; for(int j=i+1;j<ka;j++)ia[j]=ia[j-1]+1; }
  fprintf(stderr,"combos=%lld evaluated_t=%lld subsets=%lld found=%lld bestD=%d\n",ncombo,neval,nsub,nfound,bestD); return 0; }
