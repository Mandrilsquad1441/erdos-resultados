// Erdos #665, n=32, programa B (independiente del A, en C y con una condicion mas debil).
// Para cada cuadrado latino reducido de orden N (N=5 por defecto; N=3,4 como controles positivos) busca una
// familia de (N-1)-conjuntos de celdas, con filas, columnas y simbolos distintos dos a dos, que cubra exactamente
// una vez cada par de celdas que difieren en fila, columna y simbolo. (No se exige la estructura de particiones
// por simbolo que usa el programa A; si aqui no hay solucion, tampoco alli.)   uso: ./n32_b [N]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,M,L[6][6],nls;
static int cand[4000][5],ncand; static int pairid[36][36],npairs; static char used[700];
static long long sols_total; static int bestdepth;
static int diff(int x,int y){return x/N!=y/N&&x%N!=y%N&&L[x/N][x%N]!=L[y/N][y%N];}
static int cur[5];
static void gencand(int k,int from){
  if(k==N-1){memcpy(cand[ncand++],cur,sizeof(int)*(N-1));return;}
  for(int x=from;x<M;x++){int ok=1;for(int i=0;i<k;i++)if(!diff(cur[i],x)){ok=0;break;}if(ok){cur[k]=x;gencand(k+1,x+1);}}
}
static long long search(int depth,int covered){
  if(depth>bestdepth)bestdepth=depth;
  if(covered==npairs)return 1;
  int p=0;while(used[p])p++;            // primer par sin cubrir
  long long s=0;
  for(int c=0;c<ncand;c++){
    int has=0,ok=1;
    for(int i=0;i<N-1&&ok;i++)for(int j=i+1;j<N-1;j++){int id=pairid[cand[c][i]][cand[c][j]];if(id==p)has=1;if(used[id]){ok=0;break;}}
    if(!ok||!has)continue;
    for(int i=0;i<N-1;i++)for(int j=i+1;j<N-1;j++)used[pairid[cand[c][i]][cand[c][j]]]=1;
    s+=search(depth+1,covered+(N-1)*(N-2)/2);
    for(int i=0;i<N-1;i++)for(int j=i+1;j<N-1;j++)used[pairid[cand[c][i]][cand[c][j]]]=0;
  }
  return s;
}
static void one(void){
  nls++;ncand=0;gencand(0,0);npairs=0;
  for(int x=0;x<M;x++)for(int y=x+1;y<M;y++)pairid[x][y]=pairid[y][x]=diff(x,y)?npairs++:-1;
  memset(used,0,sizeof used);bestdepth=0;long long s=search(0,0);sols_total+=s;
  printf("cuadrado %d: candidatos=%d pares=%d soluciones=%lld (max colocados %d de %d)\n",nls,ncand,npairs,s,bestdepth,npairs/((N-1)*(N-2)/2));
}
static void fill(int pos){
  if(pos==M){one();return;}
  int r=pos/N,c=pos%N;
  if(r==0){L[r][c]=c;fill(pos+1);return;}
  if(c==0){L[r][c]=r;fill(pos+1);return;}
  for(int v=0;v<N;v++){int ok=1;for(int i=0;i<r;i++)if(L[i][c]==v)ok=0;for(int j=0;j<c;j++)if(L[r][j]==v)ok=0;if(ok){L[r][c]=v;fill(pos+1);}}
}
int main(int argc,char**argv){N=argc>1?atoi(argv[1]):5;M=N*N;fill(0);
  printf("N=%d cuadrados latinos reducidos=%d soluciones totales=%lld\n",N,nls,sols_total);return 0;}
