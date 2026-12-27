/* Verificador sin geometria en C, escrito aparte del de Python.
   Uso: ./verifica_aristas fichero_de_aristas [n_esperado M_esperado]
   Cada linea: 2 enteros (u v) o 6 enteros (dos puntos de 3 coordenadas, cada una < 4096).
   Comprueba con una matriz de bits: sin lazos ni repeticiones, grado minimo, y que |N(u) & N(v)| <= 1 para TODO par u<v. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXE 4000000
static long long ka[MAXE], kb[MAXE];
static int cmpll(const void*a,const void*b){ long long x=*(const long long*)a,y=*(const long long*)b; return x<y?-1:x>y; }
int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"uso\n"); return 2; }
  FILE*f=fopen(argv[1],"r"); if(!f){ perror(argv[1]); return 2; }
  char buf[512]; long m=0;
  while(fgets(buf,sizeof buf,f)){
    long long v[6]; int c=sscanf(buf,"%lld %lld %lld %lld %lld %lld",&v[0],&v[1],&v[2],&v[3],&v[4],&v[5]);
    if(c<=0||buf[0]=='#') continue;
    if(c!=2&&c!=6){ printf("FALLO: linea con %d campos\n",c); return 1; }
    if(m>=MAXE){ printf("FALLO: demasiadas aristas\n"); return 1; }
    if(c==2){ ka[m]=v[0]; kb[m]=v[1]; } else { ka[m]=(v[0]*4096+v[1])*4096+v[2]; kb[m]=(v[3]*4096+v[4])*4096+v[5]; }
    m++; }
  fclose(f);
  long long *lab=malloc(sizeof(long long)*2*m); for(long i=0;i<m;i++){ lab[2*i]=ka[i]; lab[2*i+1]=kb[i]; }
  qsort(lab,2*m,sizeof(long long),cmpll); long N=0; for(long i=0;i<2*m;i++) if(i==0||lab[i]!=lab[i-1]) lab[N++]=lab[i];
  int W=(int)((N+63)/64); uint64_t *A=calloc((size_t)N*W,8); int *deg=calloc(N,sizeof(int));
  for(long i=0;i<m;i++){
    long long *pa=bsearch(&ka[i],lab,N,sizeof(long long),cmpll), *pb=bsearch(&kb[i],lab,N,sizeof(long long),cmpll);
    long a=pa-lab, b=pb-lab;
    if(a==b){ printf("FALLO: lazo\n"); return 1; }
    if(A[(size_t)a*W+b/64]>>(b%64)&1){ printf("FALLO: arista repetida\n"); return 1; }
    A[(size_t)a*W+b/64]|=1ULL<<(b%64); A[(size_t)b*W+a/64]|=1ULL<<(a%64); deg[a]++; deg[b]++; }
  int mind=1<<30,maxd=0; for(long i=0;i<N;i++){ if(deg[i]<mind)mind=deg[i]; if(deg[i]>maxd)maxd=deg[i]; }
  int maxcod=0; long long malos=0;
  for(long u=0;u<N;u++) for(long v=u+1;v<N;v++){ int s=0; const uint64_t*x=A+(size_t)u*W,*y=A+(size_t)v*W; for(int w=0;w<W;w++) s+=__builtin_popcountll(x[w]&y[w]); if(s>maxcod)maxcod=s; if(s>1)malos++; }
  long long n=N-mind, M=N+1, d=mind+1;
  printf("vertices N=%ld aristas=%ld grado_min=%d grado_max=%d max_vecinos_comunes=%d pares_malos=%lld\n",N,m,mind,maxd,maxcod,malos);
  int ok=(maxcod<=1);
  int sup=(M-1<(d+1)*(d-1)) && ((d*M)%2==1);
  printf("cota inferior R(C4,K_{1,%lld}) >= %lld; paridad: M-1=%lld < %lld: %s, d*M=%lld %s\n",n,M,M-1,(d+1)*(d-1),(M-1<(d+1)*(d-1))?"si":"no",d*M,((d*M)%2)?"impar":"par");
  ok=ok&&sup;
  if(argc>3) ok=ok&&(n==atoll(argv[2]))&&(M==atoll(argv[3]));
  if(ok) printf("CORRECTO: R(C4,K_{1,%lld}) = %lld\n",n,M); else printf("FALLO\n");
  return ok?0:1; }
