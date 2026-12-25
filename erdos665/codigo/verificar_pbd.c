// Erdos #665. Programa 2 (independiente del 1): lee un fichero de bloques (una linea por bloque, puntos 0..n-1)
// y comprueba que es un PBD propio: cada par de puntos distintos esta en exactamente un bloque, 2<=|B|<n.
// Imprime n, numero de bloques, tamano minimo y maximo.   Uso: ./verificar_pbd n fichero
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
  if(argc<3){fprintf(stderr,"uso: verificar_pbd n fichero\n");return 2;}
  int n=atoi(argv[1]);FILE*f=fopen(argv[2],"r");if(!f){perror("fichero");return 2;}
  static int cnt[128][128];static char buf[4096];int nb=0,mn=1<<30,mx=0;static int seen[128];
  while(fgets(buf,sizeof buf,f)){
    int b[128],m=0,x,k;char*t=buf;
    while(sscanf(t,"%d%n",&x,&k)==1){ if(x<0||x>=n){printf("FALLO punto fuera de rango\n");return 1;} b[m++]=x;t+=k; }
    if(m==0)continue;
    for(int i=0;i<m;i++)for(int j=i+1;j<m;j++){ if(b[i]==b[j]){printf("FALLO punto repetido\n");return 1;} cnt[b[i]][b[j]]++;cnt[b[j]][b[i]]++; }
    for(int i=0;i<m;i++)seen[b[i]]=1;
    nb++;if(m<mn)mn=m;if(m>mx)mx=m;
  }
  int bad=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&cnt[i][j]!=1)bad++;
  if(mn<2||mx>=n)bad++;
  printf("n=%d bloques=%d min=%d max=%d %s\n",n,nb,mn,mx,bad?"FALLO":"PBD_PROPIO_OK");
  return bad?1:0;
}
