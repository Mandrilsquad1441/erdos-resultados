// Erdos #665, n=34, programa A (cobertura exacta, "dancing links").
// Tras la reduccion (lema 5) un PBD propio sobre 34 puntos con bloques >=5 contiene el esqueleto:
//   seis 7-bloques B_0..B_5 que se cortan dos a dos en 15 puntos distintos P_ij; cada B_i tiene ademas dos
//   puntos propios Q_i0,Q_i1; quedan s_1,s_2 y un 5-bloque C={w_1..w_5} disjunto de todos los B_i;
//   todo otro bloque tiene 5 o 6 puntos y corta a cada B_i en exactamente un punto.
// Se busca completar el esqueleto: cubrir exactamente una vez cada par aun no cubierto con tales bloques.
// uso: ./n34_a [maxsol [p1 p2 ... ]]   (cuenta soluciones; se detiene al llegar a maxsol, por defecto 1;
//       si se dan puntos p1.., se fuerza ese bloque: sirve para repartir por casos el bloque que contiene a s_1 y s_2)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NP 34
static int memb[NP]; // mascara de los B_i que contienen al punto
static int pid[6][6];
static int item[NP][NP]; static int nitems;
#define MAXOPT 20000
static int opt[MAXOPT][6],optn[MAXOPT],nopt;
// DLX
#define MAXN 400000
static int Lf[MAXN],Rt[MAXN],Up[MAXN],Dn[MAXN],Col[MAXN],Sz[2000],RowOf[MAXN];
static int nn;
static void cover(int c){Lf[Rt[c]]=Lf[c];Rt[Lf[c]]=Rt[c];for(int i=Dn[c];i!=c;i=Dn[i])for(int j=Rt[i];j!=i;j=Rt[j]){Up[Dn[j]]=Up[j];Dn[Up[j]]=Dn[j];Sz[Col[j]]--;}}
static void uncover(int c){for(int i=Up[c];i!=c;i=Up[i])for(int j=Lf[i];j!=i;j=Lf[j]){Sz[Col[j]]++;Up[Dn[j]]=j;Dn[Up[j]]=j;}Lf[Rt[c]]=c;Rt[Lf[c]]=c;}
static long long nodes,sols,maxsol=1; static int sol[200],best;
static void search(int k){
  nodes++;
  if(Rt[0]==0){sols++; if(sols==1){printf("SOLUCION con %d bloques anadidos:\n",k);for(int i=0;i<k;i++){int r=sol[i];for(int j=0;j<optn[r];j++)printf("%d ",opt[r][j]);printf("\n");}} return;}
  if(k>best)best=k;
  int c=Rt[0];for(int j=Rt[0];j!=0;j=Rt[j])if(Sz[j]<Sz[c])c=j;
  if(Sz[c]==0)return;
  cover(c);
  for(int r=Dn[c];r!=c&&sols<maxsol;r=Dn[r]){sol[k]=RowOf[r];for(int j=Rt[r];j!=r;j=Rt[j])cover(Col[j]);search(k+1);for(int j=Lf[r];j!=r;j=Lf[j])uncover(Col[j]);}
  uncover(c);
}
static int curp[8],curn;
static void addopt(void){ // curp[0..curn-1] es un bloque candidato
  for(int a=0;a<curn;a++)for(int b=a+1;b<curn;b++){int x=curp[a],y=curp[b];if(x>y){int t=x;x=y;y=t;}if(item[x][y]<0)return;}
  for(int a=0;a<curn;a++)opt[nopt][a]=curp[a];optn[nopt]=curn;nopt++;
}
static void others(int from,int want){ // anade 'want' puntos de {27..33}
  if(want==0){addopt();return;}
  for(int x=from;x<NP;x++){curp[curn++]=x;others(x+1,want-1);curn--;}
}
static void rec(int hit){
  if(hit==63){ for(int size=5;size<=6;size++) if(size-curn>=0) others(27,size-curn); return; }
  int i=0;while(hit>>i&1)i++;
  for(int a=0;a<2;a++){curp[curn++]=15+2*i+a;rec(hit|1<<i);curn--;}
  for(int j=i+1;j<6;j++)if(!(hit>>j&1)){curp[curn++]=pid[i][j];rec(hit|1<<i|1<<j);curn--;}
}
int main(int argc,char**argv){
  if(argc>1)maxsol=atoll(argv[1]);
  int e=0;for(int i=0;i<6;i++)for(int j=i+1;j<6;j++){pid[i][j]=pid[j][i]=e;memb[e]=1<<i|1<<j;e++;}
  for(int i=0;i<6;i++)for(int a=0;a<2;a++)memb[15+2*i+a]=1<<i;
  for(int x=0;x<NP;x++)for(int y=x+1;y<NP;y++){int cov=(memb[x]&memb[y])!=0||(x>=29&&y>=29);item[x][y]=cov?-1:nitems++;}
  printf("pares por cubrir: %d\n",nitems);
  rec(0);
  int n5=0,n6=0;for(int r=0;r<nopt;r++){if(optn[r]==5)n5++;else n6++;}
  printf("bloques candidatos: %d de tamano 5, %d de tamano 6\n",n5,n6);
  // construir DLX
  for(int c=0;c<=nitems;c++){Lf[c]=c-1;Rt[c]=c+1;Up[c]=Dn[c]=c;Col[c]=c;Sz[c]=0;}
  Lf[0]=nitems;Rt[nitems]=0;nn=nitems+1;
  for(int r=0;r<nopt;r++){int first=-1;
    for(int a=0;a<optn[r];a++)for(int b=a+1;b<optn[r];b++){int x=opt[r][a],y=opt[r][b];if(x>y){int t=x;x=y;y=t;}int c=item[x][y]+1;int nd=nn++;
      Col[nd]=c;RowOf[nd]=r;Up[nd]=Up[c];Dn[nd]=c;Dn[Up[c]]=nd;Up[c]=nd;Sz[c]++;
      if(first<0){first=nd;Lf[nd]=Rt[nd]=nd;}else{Lf[nd]=Lf[first];Rt[nd]=first;Rt[Lf[first]]=nd;Lf[first]=nd;}}}
  int start=0;
  if(argc>2){ int fb[6],fn=argc-2; for(int i=0;i<fn;i++)fb[i]=atoi(argv[2+i]);
    int r0=-1; for(int r=0;r<nopt&&r0<0;r++){ if(optn[r]!=fn)continue; int same=1; for(int i=0;i<fn;i++){int f=0;for(int j=0;j<fn;j++)if(opt[r][j]==fb[i])f=1; if(!f)same=0;} if(same)r0=r; }
    if(r0<0){printf("bloque forzado no es candidato\n");return 2;}
    // localizar un nodo de esa fila y cubrir sus columnas
    int nd=-1; for(int x=nitems+1;x<nn;x++)if(RowOf[x]==r0){nd=x;break;}
    cover(Col[nd]); for(int j=Rt[nd];j!=nd;j=Rt[j])cover(Col[j]); sol[0]=r0; start=1;
    printf("bloque forzado:"); for(int i=0;i<fn;i++)printf(" %d",fb[i]); printf("\n");
  }
  search(start);
  printf("nodos=%lld soluciones=%lld (max bloques colocados=%d)\n",nodes,sols,best);
  printf(sols?"EXISTE\n":"NO EXISTE\n");return 0;
}
