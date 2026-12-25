// Programa 2 (independiente del 1). Coordenadas dobladas en Z[sqrt3]:
//   2x = (2a + c) + b*sqrt3,   2y = (b + 2d) + c*sqrt3.
// 4*dist^2 = U + V*sqrt3 con U, V enteros; como sqrt3 es irracional, dos distancias coinciden <=> (U,V) coinciden.
// Ademas comprueba en coma flotante (long double) que clases distintas estan separadas.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char line[512]; long P[100][4]; int n=0;
  while(fgets(line,sizeof line,f)){ if(line[0]=='#'||strlen(line)<3)continue; if(sscanf(line,"%ld %ld %ld %ld",&P[n][0],&P[n][1],&P[n][2],&P[n][3])==4)n++; }
  long X0[100],X1[100],Y0[100],Y1[100];
  for(int i=0;i<n;i++){ X0[i]=2*P[i][0]+P[i][2]; X1[i]=P[i][1]; Y0[i]=P[i][1]+2*P[i][3]; Y1[i]=P[i][2]; }
  int R[100]; int cnt[101]; memset(cnt,0,sizeof cnt); long double minsep=1e30L;
  for(int i=0;i<n;i++){ long U[100],V[100]; int k=0;
    for(int j=0;j<n;j++){ if(j==i)continue; long dx0=X0[i]-X0[j],dx1=X1[i]-X1[j],dy0=Y0[i]-Y0[j],dy1=Y1[i]-Y1[j];
      long u=dx0*dx0+3*dx1*dx1+dy0*dy0+3*dy1*dy1, v=2*dx0*dx1+2*dy0*dy1;
      if(u==0&&v==0){printf("PUNTOS REPETIDOS %d %d\n",i+1,j+1);return 1;}
      int dup=0; for(int t=0;t<k;t++) if(U[t]==u&&V[t]==v) dup=1; if(!dup){U[k]=u;V[k]=v;k++;} }
    for(int a=0;a<k;a++)for(int b=a+1;b<k;b++){ long double da=U[a]+V[a]*sqrtl(3.0L), db=U[b]+V[b]*sqrtl(3.0L); long double s=fabsl(da-db); if(s<minsep)minsep=s; }
    R[i]=k; cnt[k]++; }
  printf("n = %d\nR =",n); for(int i=0;i<n;i++)printf(" %d",R[i]); printf("\nespectro ="); int d=0; for(int v=0;v<=n;v++) if(cnt[v]){printf(" %d",v);d++;}
  printf("\nnumero de valores = %d\nseparacion minima entre clases distintas de 4*dist^2 (flotante) = %.6Lf\n",d,minsep); return 0; }
