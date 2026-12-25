// Erdos #665, n=34, programa B (independiente del A: sin "dancing links", sin reduccion por simetria y con una
// condicion mas debil). Completa un PBD parcial por retroceso: toma el punto x con menos pares pendientes y el
// menor y aun no unido a x, y prueba todos los bloques {x,y,...} de tamano permitido cuyos puntos no esten unidos
// dos a dos. Poda: el numero de puntos aun no unidos a cada punto debe ser suma de (tamano-1) permitidos.
//   ./n34_b n34 [h]   esqueleto del lema 5 (seis 7-bloques que se cortan dos a dos, C de 5 puntos), bloques nuevos
//                     de tamano 5 o 6; con h=1 exige ademas que cada bloque nuevo corte a todos los B_i (como A),
//                     con h=0 (por defecto) NO lo exige.
//   ./n34_b pg4       control positivo: 21 puntos, cinco 5-bloques por un punto, bloques nuevos de tamano 5
//                     (existe: el plano proyectivo de orden 4).
//   argumentos 4..: puntos de un bloque forzado (numeracion de este programa: s=0,1; w=2..6; Q_ia=7+2i+a; P_ij=19..33
//                     en orden 01,02,03,04,05,12,13,14,15,23,24,25,34,35,45), para repartir por los tres casos del
//                     bloque que contiene a s_1 y s_2.
//   tercer argumento 1: cuenta todas las soluciones en vez de parar en la primera (para el control: 21 puntos, cinco
//                     rectas por un punto fijadas; el numero de completaciones a PG(2,4) debe ser el mismo cada vez).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int n,hit; static u64 joined[64],ALL; static int memb[64]; static int okrem[64]; static int allow[16];
static int countall; static long long nodes,sols; static int best,placed;
static int feasible(void){for(int v=0;v<n;v++){int u=__builtin_popcountll(ALL&~joined[v]&~(1ULL<<v));if(!okrem[u])return 0;}return 1;}
static void place(const int*blk,int k,int sgn){for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(i!=j){if(sgn)joined[blk[i]]|=1ULL<<blk[j];else joined[blk[i]]&=~(1ULL<<blk[j]);}}
static void solve(void);
static void extend(int*blk,int k,int from,u64 cand,int hm){
  if(allow[k]&&(!hit||hm==63)){ place(blk,k,1);placed++; if(placed>best)best=placed; if(feasible())solve(); placed--;place(blk,k,0); }
  if(k==6||(sols&&!countall))return;
  for(int z=from;z<n;z++)if(cand>>z&1){ if(hit&&(hm&memb[z]))continue; blk[k]=z; extend(blk,k+1,z+1,cand&~joined[z],hm|memb[z]); if(sols&&!countall)return; }
}
static void solve(void){
  nodes++;
  int x=-1,bu=99;for(int v=0;v<n;v++){int u=__builtin_popcountll(ALL&~joined[v]&~(1ULL<<v));if(u&&u<bu){bu=u;x=v;}}   // punto con menos pares pendientes
  if(x<0){sols++;return;}
  u64 un=ALL&~joined[x]&~(1ULL<<x);int y=__builtin_ctzll(un);
  int blk[8]; blk[0]=x;blk[1]=y; u64 cand=un&~joined[y]&~(1ULL<<y);
  if(hit&&(memb[x]&memb[y]))return;
  extend(blk,2,y+1,cand,memb[x]|memb[y]);
}
static void fixblock(int*b,int k){place(b,k,1);}
int main(int argc,char**argv){
  const char*mode=argc>1?argv[1]:"n34"; hit=argc>2?atoi(argv[2]):0; countall=argc>3?atoi(argv[3]):0;
  if(!strcmp(mode,"pg4")){
    n=21;ALL=(1ULL<<n)-1;allow[5]=1;hit=0;
    for(int i=0;i<5;i++){int b[5]={0,1+4*i,2+4*i,3+4*i,4+4*i};fixblock(b,5);}
  } else {
    // orden de puntos distinto del programa A: primero s1,s2 (0,1), luego w1..w5 (2..6), luego Q_ia (7..18), luego P_ij (19..33)
    n=34;ALL=(1ULL<<n)-1;allow[5]=allow[6]=1;
    int pid[6][6],e=19;for(int i=0;i<6;i++)for(int j=i+1;j<6;j++){pid[i][j]=pid[j][i]=e;memb[e]=1<<i|1<<j;e++;}
    for(int i=0;i<6;i++)for(int a=0;a<2;a++)memb[7+2*i+a]=1<<i;
    for(int i=0;i<6;i++){int b[7],k=0;b[k++]=7+2*i;b[k++]=8+2*i;for(int j=0;j<6;j++)if(j!=i)b[k++]=pid[i][j];fixblock(b,7);}
    int c[5]={2,3,4,5,6};fixblock(c,5);
  }
  for(int u=0;u<64;u++){okrem[u]=0;} okrem[0]=1;
  for(int u=1;u<64;u++)for(int s=2;s<16;s++)if(allow[s]&&u>=s-1&&okrem[u-(s-1)])okrem[u]=1;
  if(!feasible()){printf("esqueleto no factible\n");return 0;}
  if(argc>4){ int fb[8],fn=argc-4; for(int i=0;i<fn;i++)fb[i]=atoi(argv[4+i]);
    int hm=0,ok=allow[fn]; for(int i=0;i<fn;i++){ if(hm&memb[fb[i]])ok=0; hm|=memb[fb[i]]; for(int j=0;j<i;j++)if(joined[fb[i]]>>fb[j]&1)ok=0; }
    if(!ok||(hit&&hm!=63)){printf("bloque forzado no valido\n");return 2;}
    fixblock(fb,fn); printf("bloque forzado:"); for(int i=0;i<fn;i++)printf(" %d",fb[i]); printf("\n");
    if(!feasible()){printf("NO EXISTE (poda inmediata)\n");return 0;}
  }
  solve();
  printf("modo=%s exigir_corte=%d nodos=%lld soluciones=%lld max bloques anadidos=%d\n",mode,hit,nodes,sols,best);
  printf(sols?"EXISTE\n":"NO EXISTE\n");return 0;
}
