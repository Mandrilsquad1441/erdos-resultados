// Erdos #665, ventana 92 <= n <= 109. Programa V2 (independiente de ventana10.py): PG(2,11) se obtiene de un conjunto
// de diferencias perfecto D en Z_133 que el propio programa busca (rectas = D+i), sin coordenadas.
// Casos: haz (k rectas completas por el punto 0, sin el 0, mas t_j puntos en otras rectas por 0) y poligono
// (complemento de m rectas en posicion general, conservando un punto no vertice en las primeras `cons`).
// Comprueba cada PBD contando pares.   Uso: ./ventana10_b
#include <stdio.h>
#include <string.h>
#define V 133
#define K 12
static int D[K],used[V],found,L[V][K],onl[V][V];
static void rec(int m,int last){
  if(found)return;
  if(m==K){found=1;return;}
  for(int x=last+1;x<V&&!found;x++){
    int ok=1;int nd[2*K],c=0;
    for(int i=0;i<m&&ok;i++){int a=(x-D[i]+V)%V,b=(D[i]-x+V)%V;if(used[a]||used[b]||a==b)ok=0;else{for(int j=0;j<c;j++)if(nd[j]==a||nd[j]==b)ok=0;nd[c++]=a;nd[c++]=b;}}
    if(!ok)continue;
    for(int j=0;j<c;j++)used[nd[j]]=1;
    D[m]=x;rec(m+1,x);if(found)return;
    for(int j=0;j<c;j++)used[nd[j]]=0;
  }
}
static int meet(int a,int b){for(int p=0;p<V;p++)if(onl[a][p]&&onl[b][p])return p;return -1;}
int main(void){
  D[0]=0;D[1]=1;used[1]=used[V-1]=1;rec(2,1);
  if(!found){printf("sin conjunto de diferencias\n");return 1;}
  printf("conjunto de diferencias perfecto mod %d:",V);for(int i=0;i<K;i++)printf(" %d",D[i]);printf("\n");
  for(int i=0;i<V;i++)for(int j=0;j<K;j++){L[i][j]=(D[j]+i)%V;onl[i][L[i][j]]=1;}
  int haz[K],h=0;for(int i=0;i<V;i++)if(onl[i][0])haz[h++]=i;
  if(h!=K){printf("FALLO haz\n");return 1;}
  // cuatro rectas en posicion general: 0,1 y las dos primeras que no pasen por vertices ya creados
  int pol[4]={0,1,-1,-1},np=2;
  for(int i=2;i<V&&np<4;i++){int ok=1;for(int a=0;a<np&&ok;a++)for(int b=a+1;b<np&&ok;b++)if(onl[i][meet(pol[a],pol[b])])ok=0;if(ok)pol[np++]=i;}
  // {n,k,tipo(0 haz,1 poligono), parametros}
  int casos[18][7]={{99,9,0,0,0,0,0},{100,9,0,1,0,0,0},{101,9,0,1,1,0,0},{102,9,0,1,1,1,0},{108,9,0,9,0,0,0},{109,9,0,9,1,0,0},
    {103,9,1,3,3,0,0},{92,8,0,1,1,1,1},{96,8,0,8,0,0,0},{97,8,0,8,1,0,0},{98,8,0,8,1,1,0},{104,8,0,8,8,0,0},{105,8,0,8,8,1,0},
    {106,8,0,8,8,1,1},{107,8,0,9,8,1,1},{93,8,1,4,2,0,0},{94,8,1,4,3,0,0},{95,8,1,4,4,0,0}};
  int allok=1;
  for(int cs=0;cs<18;cs++){
    int n=casos[cs][0],k=casos[cs][1];int inX[V];memset(inX,0,sizeof inX);
    if(casos[cs][2]==1){
      int m=casos[cs][3],cons=casos[cs][4],isv[V];memset(isv,0,sizeof isv);
      for(int a=0;a<m;a++)for(int b=a+1;b<m;b++)isv[meet(pol[a],pol[b])]=1;
      for(int p=0;p<V;p++)inX[p]=1;
      for(int a=0;a<m;a++){int kept=(a<cons)?0:1;for(int j=0;j<K;j++){int p=L[pol[a]][j];if(!isv[p]&&!kept){kept=1;continue;}inX[p]=0;}}
    } else
      for(int a=0;a<K;a++){int t=a<k?K-1:(a-k<4?casos[cs][3+a-k]:0);int put=0;for(int j=0;j<K&&put<t;j++){int p=L[haz[a]][j];if(p!=0){inX[p]=1;put++;}}}
    int sz=0;for(int p=0;p<V;p++)sz+=inX[p];
    static int cnt[V][V];memset(cnt,0,sizeof cnt);int mn=999,mx=0,nb=0;
    for(int i=0;i<V;i++){int b[K],m=0;for(int j=0;j<K;j++)if(inX[L[i][j]])b[m++]=L[i][j];if(m<2)continue;nb++;if(m<mn)mn=m;if(m>mx)mx=m;for(int x=0;x<m;x++)for(int y=0;y<m;y++)if(x!=y)cnt[b[x]][b[y]]++;}
    int bad=(sz!=n)||(mn!=k)||(mx>=n);for(int x=0;x<V;x++)for(int y=0;y<V;y++)if(x!=y&&inX[x]&&inX[y]&&cnt[x][y]!=1)bad=1;
    printf("n=%d puntos=%d bloques=%d min=%d max=%d %s\n",n,sz,nb,mn,mx,bad?"FALLO":"OK");if(bad)allok=0;
  }
  printf(allok?"TODO OK\n":"HAY FALLOS\n");return !allok;
}
