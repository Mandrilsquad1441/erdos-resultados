/* Verificador geometrico en C (escrito aparte del de Python), para q primo.
   Uso: ./verifica_b q datos/qQ_borrados.txt [datos/qQ_aristas.txt]
   1) Reconstruye el grafo de polaridad de PG(2,q) (q primo) con su propia representacion: cada punto se
      normaliza para que su ULTIMA coordenada no nula sea 1 (el verificador A usa la primera).
   2) Borra los puntos del fichero y comprueba: numero de vertices, grado minimo, y que no hay C4 de dos maneras:
      (a) |N(u) ∩ N(v)| <= 1 para todo par, con conjuntos de bits; (b) contando caminos de longitud 2 desde cada vertice.
   3) Comprueba que el fichero de aristas es exactamente el conjunto de aristas de su construccion. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int q, np;
static int *px, *py, *pz;
static int *code2id; /* indexed by x*q*q+y*q+z of the normalized (last nonzero = 1) representative */
static int inv(int a){ int r=1, e=q-2, b=((a%q)+q)%q; while(e){ if(e&1) r=(r*b)%q; b=(b*b)%q; e>>=1; } return r; }
static int key(int x,int y,int z){ /* normalize: last nonzero coordinate = 1 */
  x=((x%q)+q)%q; y=((y%q)+q)%q; z=((z%q)+q)%q; int s;
  if(z) s=inv(z); else if(y) s=inv(y); else if(x) s=inv(x); else { fprintf(stderr,"vector nulo\n"); exit(2); }
  x=(x*s)%q; y=(y*s)%q; z=(z*s)%q; return x*q*q+y*q+z; }
int main(int argc,char**argv){
  if(argc<3){ fprintf(stderr,"uso: verifica_b q borrados [aristas]\n"); return 2; }
  q=atoi(argv[1]); np=q*q+q+1;
  px=malloc(sizeof(int)*np); py=malloc(sizeof(int)*np); pz=malloc(sizeof(int)*np);
  code2id=malloc(sizeof(int)*q*q*q); for(int i=0;i<q*q*q;i++) code2id[i]=-1;
  int c=0;
  for(int x=0;x<q;x++)for(int y=0;y<q;y++){ px[c]=x;py[c]=y;pz[c]=1; code2id[x*q*q+y*q+1]=c; c++; }
  for(int x=0;x<q;x++){ px[c]=x;py[c]=1;pz[c]=0; code2id[x*q*q+q]=c; c++; }
  px[c]=1;py[c]=0;pz[c]=0; code2id[q*q]=c; c++;
  if(c!=np){ printf("FALLO: numero de puntos\n"); return 1; }
  char *del=calloc(np,1); int k=0;
  FILE *f=fopen(argv[2],"r"); if(!f){ perror(argv[2]); return 2; }
  int a,b,d;
  while(fscanf(f,"%d %d %d",&a,&b,&d)==3){ int id=code2id[key(a,b,d)]; if(id<0||del[id]){ printf("FALLO: punto borrado repetido o invalido\n"); return 1; } del[id]=1; k++; }
  fclose(f);
  int W=(np+63)/64; uint64_t *A=calloc((size_t)np*W,sizeof(uint64_t));
  int *deg=calloc(np,sizeof(int)); long edges=0;
  for(int i=0;i<np;i++) if(!del[i]) for(int j=0;j<np;j++) if(j!=i && !del[j] && (px[i]*px[j]+py[i]*py[j]+pz[i]*pz[j])%q==0){ A[(size_t)i*W+j/64]|=1ULL<<(j%64); deg[i]++; if(i<j) edges++; }
  int N=np-k, mind=1<<30, maxd=0, maxcod=0;
  for(int i=0;i<np;i++) if(!del[i]){ if(deg[i]<mind) mind=deg[i]; if(deg[i]>maxd) maxd=deg[i]; }
  for(int i=0;i<np;i++) if(!del[i]) for(int j=i+1;j<np;j++) if(!del[j]){ int s=0; for(int w=0;w<W;w++) s+=__builtin_popcountll(A[(size_t)i*W+w]&A[(size_t)j*W+w]); if(s>maxcod) maxcod=s; }
  /* (b) caminos de longitud 2: desde cada v, ningun vertice w!=v se alcanza por dos caminos distintos */
  int *cnt=calloc(np,sizeof(int)); long rep=0;
  for(int v=0;v<np;v++) if(!del[v]){
    memset(cnt,0,sizeof(int)*np);
    for(int u=0;u<np;u++) if(A[(size_t)v*W+u/64]>>(u%64)&1) for(int w=0;w<np;w++) if(w!=v && (A[(size_t)u*W+w/64]>>(w%64)&1)){ if(++cnt[w]==2) rep++; }
  }
  int t=k-q-2, n=q*(q-1)-t;
  printf("q=%d borrados=%d vertices=%d aristas=%ld grado_min=%d grado_max=%d max_vecinos_comunes=%d pares_con_dos_caminos=%ld\n",q,k,N,edges,mind,maxd,maxcod,rep);
  int ok = (N==q*q-t-1) && mind>=q-1 && maxcod<=1 && rep==0 && (N-1-mind<n);
  /* 3) fichero de aristas (opcional) */
  if(argc<4){ long M0=(long)q*q-t;
    printf("cota superior: M=%ld, M*q=%ld (%s), t=%d (%s)\n",M0,M0*q,(M0*q)%2?"impar":"par",t,t%2?"impar":"par");
    ok = ok && ((M0*q)%2==1) && t>=1 && (M0-1) < (long)(q+1)*(q-1);
    printf("%s R(C4,K_{1,%d}) = %ld  (sin fichero de aristas)\n", ok?"CORRECTO:":"FALLO:", n, M0); return ok?0:1; }
  f=fopen(argv[3],"r"); if(!f){ perror(argv[3]); return 2; }
  long ne=0, bad=0; uint64_t *B=calloc((size_t)np*W,sizeof(uint64_t));
  /* etiquetas 0..N-1: orden (1,a,b) con a,b crecientes, luego (0,1,b), luego (0,0,1), saltando los borrados */
  int *et=malloc(sizeof(int)*np); int ne_t=0;
  for(int x=0;x<q;x++)for(int y=0;y<q;y++){ int id=code2id[key(1,x,y)]; if(!del[id]) et[ne_t++]=id; }
  for(int y=0;y<q;y++){ int id=code2id[key(0,1,y)]; if(!del[id]) et[ne_t++]=id; }
  { int id=code2id[key(0,0,1)]; if(!del[id]) et[ne_t++]=id; }
  if(ne_t!=N){ printf("FALLO: etiquetas\n"); return 1; }
  while(fscanf(f,"%d %d",&a,&b)==2){ 
    if(a<0||b<0||a>=N||b>=N||a==b){ bad++; ne++; continue; }
    int i=et[a], j=et[b];
    if(!(A[(size_t)i*W+j/64]>>(j%64)&1)||(B[(size_t)i*W+j/64]>>(j%64)&1)) bad++;
    else { B[(size_t)i*W+j/64]|=1ULL<<(j%64); B[(size_t)j*W+i/64]|=1ULL<<(i%64); } ne++; }
  fclose(f);
  printf("fichero de aristas: %ld lineas, %ld incorrectas o repetidas, coincide=%s\n",ne,bad,(bad==0&&ne==edges)?"si":"no");
  ok = ok && bad==0 && ne==edges;
  long M=(long)q*q-t;
  printf("cota superior: M=%ld, M*q=%ld (%s), t=%d (%s)\n",M,M*q,(M*q)%2?"impar":"par",t,t%2?"impar":"par");
  ok = ok && ((M*q)%2==1) && t>=1 && (M-1) < (long)(q+1)*(q-1);
  printf("%s R(C4,K_{1,%d}) = %ld\n", ok?"CORRECTO:":"FALLO:", n, M);
  return ok?0:1; }
