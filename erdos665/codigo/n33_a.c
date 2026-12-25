// Erdos #665, n=33, programa A. Tras la reduccion (lema 4) un PBD propio sobre 33 puntos con bloques >=5 existe
// si y solo si hay cinco 1-factorizaciones de K_8 tales que dos emparejamientos perfectos de factorizaciones
// distintas comparten a lo sumo una arista. Aqui: se enumeran los 105 emparejamientos perfectos y las 6240
// 1-factorizaciones; por simetria (S_8 es transitivo en emparejamientos) F_1 contiene el emparejamiento 0;
// se busca una 5-clique {F_1,...,F_5} en el grafo de compatibilidad.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int nm; static unsigned M[105]; // matching as 28-bit edge mask
static int eid[8][8];
static void genm(int used,unsigned mask){
  if(used==255){M[nm++]=mask;return;}
  int a=0;while(used>>a&1)a++;
  for(int b=a+1;b<8;b++)if(!(used>>b&1))genm(used|1<<a|1<<b,mask|1u<<eid[a][b]);
}
static int NF; static unsigned char F[7000][7];
static int cur[7];
static void genf(int k,unsigned cov){
  if(k==7){for(int i=0;i<7;i++)F[NF][i]=cur[i];NF++;return;}
  int e=0;while(cov>>e&1)e++;           // la menor arista sin cubrir debe estar en el siguiente emparejamiento
  for(int m=0;m<nm;m++)if((M[m]>>e&1)&&!(M[m]&cov)){cur[k]=m;genf(k+1,cov|M[m]);}
}
static unsigned char compM[105][105];
static int compat(int a,int b){for(int i=0;i<7;i++)for(int j=0;j<7;j++)if(!compM[F[a][i]][F[b][j]])return 0;return 1;}
int main(void){
  int e=0;for(int a=0;a<8;a++)for(int b=a+1;b<8;b++)eid[a][b]=eid[b][a]=e++;
  genm(0,0);genf(0,0);
  printf("emparejamientos perfectos de K8: %d; 1-factorizaciones: %d\n",nm,NF);
  for(int a=0;a<nm;a++)for(int b=0;b<nm;b++)compM[a][b]=__builtin_popcount(M[a]&M[b])<=1&&a!=b;
  long n1=0,maxnb=0,cl3=0,cl4=0,cl5=0;long pairs=0;int maxclique=1;
  static int nb[7000];
  for(int f=0;f<NF;f++){
    int has0=0;for(int i=0;i<7;i++)if(F[f][i]==0)has0=1;
    if(!has0)continue;
    n1++;int k=0;for(int g=0;g<NF;g++)if(g!=f&&compat(f,g))nb[k++]=g;
    if(k>maxnb)maxnb=k;pairs+=k;
    if(k>0&&maxclique<2)maxclique=2;
    for(int a=0;a<k;a++)for(int b=a+1;b<k;b++)if(compat(nb[a],nb[b])){cl3++;if(maxclique<3)maxclique=3;
      for(int c=b+1;c<k;c++)if(compat(nb[a],nb[c])&&compat(nb[b],nb[c])){cl4++;if(maxclique<4)maxclique=4;
        for(int d=c+1;d<k;d++)if(compat(nb[a],nb[d])&&compat(nb[b],nb[d])&&compat(nb[c],nb[d])){cl5++;maxclique=5;}}}
  }
  printf("F_1 con el emparejamiento 0: %ld; pares compatibles (F_1,G): %ld (max vecinos %ld)\n",n1,pairs,maxnb);
  printf("cliques con F_1: de 3: %ld, de 4: %ld, de 5: %ld; mayor familia compatible: %d\n",cl3,cl4,cl5,maxclique);
  printf(cl5?"EXISTE\n":"NO EXISTE\n");return 0;
}
