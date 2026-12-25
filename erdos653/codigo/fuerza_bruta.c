// Programa 4: fuerza bruta literal en casos pequenos.
// Universo U: puntos a+b*zeta+c*zeta^2+d*zeta^3 (zeta=exp(i*pi/6)) con a,b,c,d en {-1,0,1} y |z|^2 <= L (L = argv[1], por defecto 3).
// Para cada n = 3..nmax recorre TODOS los subconjuntos de n puntos de U, calcula R con aritmetica entera exacta
// (4*dist^2 = u + v*sqrt3) y da el maximo numero de valores distintos de R. Tambien comprueba en cada subconjunto
// el lema A:  n-2 <= 2*R(p)*R(q) para todo par p != q.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int M; static long X0[200],X1[200],Y0[200],Y1[200]; static int CL[200][200];
int main(int argc,char**argv){ double L=argc>1?atof(argv[1]):3.0; int nmax=argc>2?atoi(argv[2]):7;
  for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++)for(int d=-1;d<=1;d++){
    double x=a+b*sqrt(3.0)/2+c/2.0, y=b/2.0+c*sqrt(3.0)/2+d; if(x*x+y*y<=L+1e-9){ X0[M]=2*a+c; X1[M]=b; Y0[M]=b+2*d; Y1[M]=c; M++; } }
  static long U[40000],V[40000]; int nc=0;
  for(int i=0;i<M;i++)for(int j=0;j<M;j++){ long dx0=X0[i]-X0[j],dx1=X1[i]-X1[j],dy0=Y0[i]-Y0[j],dy1=Y1[i]-Y1[j]; long u=dx0*dx0+3*dx1*dx1+dy0*dy0+3*dy1*dy1,v=2*dx0*dx1+2*dy0*dy1; int k; for(k=0;k<nc;k++) if(U[k]==u&&V[k]==v)break; if(k==nc){U[nc]=u;V[nc]=v;nc++;} CL[i][j]=k; }
  printf("universo: %d puntos, %d clases de distancia\n",M,nc);
  for(int n=3;n<=nmax;n++){ int c[16]; for(int i=0;i<n;i++)c[i]=i; long long tot=0,viol=0; int best=0;
    while(1){ tot++; int R[16]; int seen=0,dcount=0; for(int i=0;i<n;i++){ int ids[16],k=0; for(int j=0;j<n;j++){ if(j==i)continue; int id=CL[c[i]][c[j]],dup=0; for(int t=0;t<k;t++) if(ids[t]==id)dup=1; if(!dup)ids[k++]=id; } R[i]=k; if(!((seen>>k)&1)){seen|=1<<k;dcount++;} }
      if(dcount>best)best=dcount;
      for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(n-2>2*R[i]*R[j]) viol++;
      int i=n-1; while(i>=0&&c[i]==M-n+i)i--; if(i<0)break; c[i]++; for(int j=i+1;j<n;j++)c[j]=c[j-1]+1; }
    printf("n=%d: %lld subconjuntos, maximo de valores distintos de R = %d, violaciones del lema A = %lld\n",n,tot,best,viol); }
  return 0; }
