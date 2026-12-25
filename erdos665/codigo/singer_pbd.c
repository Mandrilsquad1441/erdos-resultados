// Erdos #665. Programa 3 (independiente del 1): misma familia de construcciones, pero PG(2,7) se obtiene de un
// conjunto de diferencias perfecto D en Z_57 que el propio programa busca (rectas = D+i). No usa coordenadas.
// Para cada caso (k rectas completas por el punto 0, mas t_j puntos en otras rectas por 0) comprueba el PBD
// contando pares.   Uso: ./singer_pbd
#include <stdio.h>
#include <string.h>
#define V 57
static int D[8],used[V],found;
static void rec(int m,int last){
  if(found)return;
  if(m==8){found=1;return;}
  for(int x=last+1;x<V&&!found;x++){
    int ok=1;int nd[16],c=0;
    for(int i=0;i<m&&ok;i++){int a=(x-D[i]+V)%V,b=(D[i]-x+V)%V;if(used[a]||used[b]||a==b)ok=0;else{for(int j=0;j<c;j++)if(nd[j]==a||nd[j]==b)ok=0;nd[c++]=a;nd[c++]=b;}}
    if(!ok)continue;
    for(int j=0;j<c;j++)used[nd[j]]=1;
    D[m]=x;rec(m+1,x);if(found)return;
    for(int j=0;j<c;j++)used[nd[j]]=0;
  }
}
int main(void){
  D[0]=0;D[1]=1;used[1]=used[56]=1;rec(2,1);
  if(!found){printf("sin conjunto de diferencias\n");return 1;}
  printf("conjunto de diferencias perfecto mod 57:");for(int i=0;i<8;i++)printf(" %d",D[i]);printf("\n");
  int L[V][8];for(int i=0;i<V;i++)for(int j=0;j<8;j++)L[i][j]=(D[j]+i)%V;
  // rectas por el punto 0
  int haz[8],h=0;for(int i=0;i<V;i++)for(int j=0;j<8;j++)if(L[i][j]==0)haz[h++]=i;
  if(h!=8){printf("FALLO haz\n");return 1;}
  int casos[10][6]={{35,5,0,0,0,0},{36,5,1,0,0,0},{37,5,1,1,0,0},{38,5,1,1,1,0},{40,5,5,0,0,0},{41,5,5,1,0,0},{32,4,4,0,0,0},{33,4,4,1,0,0},{34,4,4,1,1,0},{39,-1,0,0,0,0}};
  int allok=1;
  for(int cs=0;cs<10;cs++){
    int n=casos[cs][0],k=casos[cs][1];int inX[V];memset(inX,0,sizeof inX);
    if(k<0){ // n=39: complemento de los lados de un triangulo (rectas 0,1,2), conservando un punto no vertice por lado
      int side[3]={0,1,2},isv[V];memset(isv,0,sizeof isv);int nv=0;
      for(int a=0;a<3;a++)for(int b=a+1;b<3;b++)for(int j=0;j<8;j++)for(int l=0;l<8;l++)if(L[side[a]][j]==L[side[b]][l]&&!isv[L[side[a]][j]]){isv[L[side[a]][j]]=1;nv++;}
      if(nv!=3){printf("FALLO: las tres rectas son concurrentes\n");return 1;}
      for(int p=0;p<V;p++)inX[p]=1;
      for(int a=0;a<3;a++){int kept=0;for(int j=0;j<8;j++){int p=L[side[a]][j];if(!isv[p]&&!kept){kept=1;continue;}inX[p]=0;}}
      k=5;
    } else
    for(int a=0;a<8;a++){int t=a<k?7:(a-k<4?casos[cs][2+a-k]:0);int put=0;for(int j=0;j<8&&put<t;j++){int p=L[haz[a]][j];if(p!=0){inX[p]=1;put++;}}}
    int sz=0;for(int p=0;p<V;p++)sz+=inX[p];
    static int cnt[V][V];memset(cnt,0,sizeof cnt);int mn=99,mx=0,nb=0;
    for(int i=0;i<V;i++){int b[8],m=0;for(int j=0;j<8;j++)if(inX[L[i][j]])b[m++]=L[i][j];if(m<2)continue;nb++;if(m<mn)mn=m;if(m>mx)mx=m;for(int x=0;x<m;x++)for(int y=0;y<m;y++)if(x!=y)cnt[b[x]][b[y]]++;}
    int bad=(sz!=n)||(mn!=k)||(mx>=n);for(int x=0;x<V;x++)for(int y=0;y<V;y++)if(x!=y&&inX[x]&&inX[y]&&cnt[x][y]!=1)bad=1;
    printf("n=%d puntos=%d bloques=%d min=%d max=%d %s\n",n,sz,nb,mn,mx,bad?"FALLO":"OK");if(bad)allok=0;
  }
  printf(allok?"TODO OK\n":"HAY FALLOS\n");return !allok;
}
