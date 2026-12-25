// Hyperbola model for Erdos 831: points (+-s_i, +-1/s_i) on xy=1, x_i = log(s_i^2).
// 4R^2(a,b,c) = prod over pairs G(u_a u_b), G(u)=sqrt(u)+1/sqrt(u); log: V = sum phi(x_a+x_b), phi(z)=log(2cosh(z/2)).
// Random greedy coincidence search: add closest pair equations, solve by Gauss-Newton; report configs with many coincidences.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAXT 200
int m, mult[16], T, ta[MAXT], tb[MAXT], tc[MAXT];
int q4[5000][4], nq4=0;
double phi(double z){ double a=fabs(z)/2; return a+log1p(exp(-2*a)); }
double dphi(double z){ return 0.5*tanh(z/2); }
unsigned long long rs=88172645463325252ULL;
double rnd(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (rs>>11)*(1.0/9007199254740992.0); }
void vals(double*x,double*V){ for(int t=0;t<T;t++) V[t]=phi(x[ta[t]]+x[tb[t]])+phi(x[ta[t]]+x[tc[t]])+phi(x[tb[t]]+x[tc[t]]); }
void grad(double*x,int t,double*g){ memset(g,0,sizeof(double)*m); int a=ta[t],b=tb[t],c=tc[t];
  double d; d=dphi(x[a]+x[b]); g[a]+=d; g[b]+=d; d=dphi(x[a]+x[c]); g[a]+=d; g[c]+=d; d=dphi(x[b]+x[c]); g[b]+=d; g[c]+=d; }
int par[MAXT]; int fnd(int i){ while(par[i]!=i) i=par[i]=par[par[i]]; return i; }
int E1[64],E2[64],ne;
// solve min-norm Gauss-Newton for equations V[E1]-V[E2]=0
int solve(double*x){
  double V[MAXT], J[64][16], r[64], g1[16], g2[16];
  for(int it=0;it<60;it++){
    vals(x,V); double nr=0;
    for(int k=0;k<ne;k++){ r[k]=V[E1[k]]-V[E2[k]]; nr+=r[k]*r[k]; grad(x,E1[k],g1); grad(x,E2[k],g2); for(int j=0;j<m;j++) J[k][j]=g1[j]-g2[j]; }
    if(nr<1e-28) return 1;
    // normal equations (J J^T) y = r, step = J^T y   (ne<=m)  ; or least squares if ne>m
    int n=ne; double M[64][65];
    if(ne<=m){ for(int i=0;i<n;i++){ for(int k=0;k<n;k++){ double s=0; for(int j=0;j<m;j++) s+=J[i][j]*J[k][j]; M[i][k]=s;} M[i][n]=r[i]; } }
    else { n=m; for(int i=0;i<m;i++){ for(int k=0;k<m;k++){ double s=0; for(int e=0;e<ne;e++) s+=J[e][i]*J[e][k]; M[i][k]=s;} double s=0; for(int e=0;e<ne;e++) s+=J[e][i]*r[e]; M[i][n]=s; } }
    for(int i=0;i<n;i++){ int p=i; for(int k=i+1;k<n;k++) if(fabs(M[k][i])>fabs(M[p][i])) p=k; if(fabs(M[p][i])<1e-14) return 0;
      for(int k=0;k<=n;k++){ double tmp=M[i][k]; M[i][k]=M[p][k]; M[p][k]=tmp; }
      for(int k=0;k<n;k++) if(k!=i){ double f=M[k][i]/M[i][i]; for(int j=i;j<=n;j++) M[k][j]-=f*M[i][j]; } }
    double y[64]; for(int i=0;i<n;i++) y[i]=M[i][n]/M[i][i];
    double step[16]; if(ne<=m){ for(int j=0;j<m;j++){ double s=0; for(int k=0;k<ne;k++) s+=J[k][j]*y[k]; step[j]=s; } } else for(int j=0;j<m;j++) step[j]=y[j];
    double ns=0; for(int j=0;j<m;j++) ns+=step[j]*step[j]; double sc = ns>1.0? 1.0/sqrt(ns):1.0;
    for(int j=0;j<m;j++){ x[j]-=sc*step[j]; if(fabs(x[j])>8) return 0; }
  }
  return 0;
}
int admissible(double*x,double tol){
  for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) if(fabs(x[i]-x[j])<tol) return 0;
  for(int q=0;q<nq4;q++){ double s=x[q4[q][0]]+x[q4[q][1]]+x[q4[q][2]]+x[q4[q][3]]; if(fabs(s)<tol) return 0; }
  return 1;
}
int countcls(double*x,double tol){ double V[MAXT]; vals(x,V); int c=0; for(int t=0;t<T;t++){ int nw=1; for(int s=0;s<t;s++) if(fabs(V[s]-V[t])<tol){nw=0;break;} c+=nw; } return c; }
int main(int argc,char**argv){
  m=atoi(argv[1]); int odd=atoi(argv[2]); long trials=atol(argv[3]); int topk=atoi(argv[4]); rs^=atol(argv[5])*2654435761ULL; int report=atoi(argv[6]);
  for(int i=0;i<m;i++) mult[i]=2; if(odd) mult[m-1]=1;
  T=0; for(int a=0;a<m;a++) for(int b=a;b<m;b++) for(int c=b;c<m;c++){ int cnt[16]={0}; cnt[a]++;cnt[b]++;cnt[c]++; if(cnt[a]>mult[a]||cnt[b]>mult[b]||cnt[c]>mult[c]) continue; ta[T]=a;tb[T]=b;tc[T]=c;T++; }
  for(int a=0;a<m;a++) for(int b=a;b<m;b++) for(int c=b;c<m;c++) for(int d=c;d<m;d++){ int cnt[16]={0}; cnt[a]++;cnt[b]++;cnt[c]++;cnt[d]++; int ok=1; for(int i=0;i<m;i++) if(cnt[i]>mult[i]) ok=0; if(!ok) continue; q4[nq4][0]=a;q4[nq4][1]=b;q4[nq4][2]=c;q4[nq4][3]=d; nq4++; }
  int n=0; for(int i=0;i<m;i++) n+=mult[i];
  fprintf(stderr,"m=%d n=%d types=%d quads=%d\n",m,n,T,nq4);
  int best=T; long hist[MAXT]={0};
  for(long tr=0;tr<trials;tr++){
    double x[16]; for(int i=0;i<m;i++) x[i]=(rnd()*2-1)*2.5;
    for(int t=0;t<T;t++) par[t]=t; ne=0; int fail=0;
    while(ne<m+2){
      double V[MAXT]; vals(x,V);
      // collect topk closest pairs in different classes
      double bd[16]; int bp[16],bq[16]; int nb=0;
      for(int p=0;p<T;p++) for(int q=p+1;q<T;q++){ if(fnd(p)==fnd(q)) continue; double d=fabs(V[p]-V[q]);
        if(nb<topk){ int k=nb++; while(k>0&&bd[k-1]>d){bd[k]=bd[k-1];bp[k]=bp[k-1];bq[k]=bq[k-1];k--;} bd[k]=d;bp[k]=p;bq[k]=q; }
        else if(d<bd[nb-1]){ int k=nb-1; while(k>0&&bd[k-1]>d){bd[k]=bd[k-1];bp[k]=bp[k-1];bq[k]=bq[k-1];k--;} bd[k]=d;bp[k]=p;bq[k]=q; } }
      if(nb==0) break;
      int pick = (ne>=m)?0:(int)(rnd()*nb);
      double xs[16]; memcpy(xs,x,sizeof(xs));
      E1[ne]=bp[pick]; E2[ne]=bq[pick]; ne++;
      if(!solve(x)){ if(ne>m){ memcpy(x,xs,sizeof(xs)); ne--; break;} fail=1; break; }
      par[fnd(bp[pick])]=fnd(bq[pick]);
      // merge any accidental coincidences
      vals(x,V); for(int p=0;p<T;p++) for(int q=p+1;q<T;q++) if(fnd(p)!=fnd(q) && fabs(V[p]-V[q])<1e-11) par[fnd(p)]=fnd(q);
    }
    if(fail) continue;
    if(!admissible(x,1e-4)) continue;
    int c=countcls(x,1e-10); hist[c]++;
    if(c<best || c<=report){ if(c<best) best=c; printf("cls=%d ne=%d x=",c,ne); for(int i=0;i<m;i++) printf(" %.15f",x[i]); printf("\n"); fflush(stdout); }
  }
  fprintf(stderr,"best=%d  hist:",best); for(int c=0;c<=T;c++) if(hist[c]) fprintf(stderr," %d:%ld",c,hist[c]); fprintf(stderr,"\n");
}
