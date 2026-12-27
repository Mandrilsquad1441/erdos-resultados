// Tuza certificates for circulant graphs: for each connection set, find packing P and cover C with |C|<=2|P|.
// Program 1 (generator). Usage: circ1 n [restarts=30] [dump=1] [tiebreak=0]
// With tiebreak=1, when the first certificate has |C|=2|P| the search continues to look for a strict one (|C|<2|P|).
// Output, one line per multiplier class of connection sets:  n S P k a,b,c ... C j u,v ...
// Nothing in the correctness of the result depends on this program: every line is checked by verif3.c.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 64
#define MAXE 2100
#define MAXT 45000
static int n, m, nt;
static int eid[MAXN][MAXN], eu[MAXE], ev[MAXE];
static int tri[MAXT][3];           // edge ids
static int tv[MAXT][3];
static int *et[MAXE], etn[MAXE];   // triangles per edge
static int etbuf[3*MAXT];
static uint64_t rs=88172645463325252ULL;
static inline uint64_t rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
static void build(uint32_t S){
  m=0; memset(eid,-1,sizeof eid);
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++){int d=v-u; if(d>n-d)d=n-d; if(S>>(d-1)&1){eid[u][v]=eid[v][u]=m;eu[m]=u;ev[m]=v;m++;}}
  nt=0; for(int e=0;e<m;e++)etn[e]=0;
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)if(eid[u][v]>=0)for(int w=v+1;w<n;w++)if(eid[u][w]>=0&&eid[v][w]>=0){
    tri[nt][0]=eid[u][v];tri[nt][1]=eid[u][w];tri[nt][2]=eid[v][w];tv[nt][0]=u;tv[nt][1]=v;tv[nt][2]=w;
    etn[eid[u][v]]++;etn[eid[u][w]]++;etn[eid[v][w]]++;nt++; if(nt>=MAXT){fprintf(stderr,"MAXT\n");exit(1);} }
  int off=0; for(int e=0;e<m;e++){et[e]=etbuf+off;off+=etn[e];etn[e]=0;}
  for(int t=0;t<nt;t++)for(int k=0;k<3;k++){int e=tri[t][k];et[e][etn[e]++]=t;}
}
// ---- packing ----
static int used[MAXE]; static char inP[MAXT]; static int psz;
static int bestP[MAXT], bestPn;
static inline int freeT(int t){return used[tri[t][0]]<0&&used[tri[t][1]]<0&&used[tri[t][2]]<0;}
static inline void addT(int t){for(int k=0;k<3;k++)used[tri[t][k]]=t;inP[t]=1;psz++;}
static inline void delT(int t){for(int k=0;k<3;k++)used[tri[t][k]]=-1;inP[t]=0;psz--;}
static int order[MAXT];
static void greedy_pack(int mode){
  for(int e=0;e<m;e++)used[e]=-1; memset(inP,0,nt); psz=0;
  for(int i=0;i<nt;i++)order[i]=i;
  if(mode==0){ for(int i=nt-1;i>0;i--){int j=rnd()%(i+1);int t=order[i];order[i]=order[j];order[j]=t;} }
  else { // class order: sort key = (random per difference-type) ; type = sorted (b-a, c-b) of vertices
    static int key[MAXT]; static int tk[MAXN*MAXN]; for(int i=0;i<n*n;i++)tk[i]=rnd()&0xffffff;
    for(int t=0;t<nt;t++){int a=tv[t][1]-tv[t][0],b=tv[t][2]-tv[t][1],c=n-a-b; // cyclic gaps
      int x=a,y=b; // canonical rotation of (a,b,c)
      if(b<x||(b==x&&c<y)){x=b;y=c;} if(c<x||(c==x&&a<y)){x=c;y=a;}
      key[t]=tk[x*n+y];}
    // simple shell sort by key with random tie
    for(int gap=nt/2;gap>0;gap/=2)for(int i=gap;i<nt;i++){int t=order[i];int j=i;while(j>=gap&&key[order[j-gap]]>key[t]){order[j]=order[j-gap];j-=gap;}order[j]=t;}
  }
  for(int i=0;i<nt;i++)if(freeT(order[i]))addT(order[i]);
}
static int improve_pack(void){ // 1->2 swaps; returns 1 if improved
  int cand[512];
  for(int t0=0;t0<nt;t0++) if(inP[t0]){
    delT(t0); int nc=0;
    for(int k=0;k<3;k++){int e=tri[t0][k];for(int i=0;i<etn[e];i++){int t=et[e][i]; if(t!=t0&&freeT(t)&&nc<512)cand[nc++]=t;}}
    // also zero-conflict triangles would have been added already (maximal)
    int found=0;
    for(int i=0;i<nc&&!found;i++)for(int j=i+1;j<nc;j++){int a=cand[i],b=cand[j];
      int ok=1;for(int x=0;x<3&&ok;x++)for(int y=0;y<3;y++)if(tri[a][x]==tri[b][y]){ok=0;break;}
      if(ok){addT(a);addT(b);found=1;
        for(int k2=0;k2<nc;k2++)if(freeT(cand[k2]))addT(cand[k2]);
        break;}}
    if(found)return 1;
    // plateau: random replacement
    if(nc>0&&(rnd()&3)==0){int a=cand[rnd()%nc];addT(a); for(int k2=0;k2<nc;k2++)if(freeT(cand[k2]))addT(cand[k2]);}
    else addT(t0);
  }
  return 0;
}
static void pack(int restarts,int target){
  bestPn=-1;
  for(int r=0;r<restarts;r++){
    greedy_pack(r&1);
    int stall=0; while(stall<6){ int before=psz; improve_pack(); if(psz>before)stall=0; else stall++; 
      // fill
      for(int t=0;t<nt;t++)if(!inP[t]&&freeT(t))addT(t);
    }
    if(psz>bestPn){bestPn=0;for(int t=0;t<nt;t++)if(inP[t])bestP[bestPn++]=t;}
    if(2*bestPn>=target)return;
  }
}
// ---- cover ----
static char inC[MAXE]; static int csz; static char bestC[MAXE]; static int bestCn;
static int cnt[MAXT]; // number of cover edges in triangle
static void prune_cover(void){
  for(int t=0;t<nt;t++){cnt[t]=inC[tri[t][0]]+inC[tri[t][1]]+inC[tri[t][2]];}
  int ord[MAXE];for(int e=0;e<m;e++)ord[e]=e; for(int i=m-1;i>0;i--){int j=rnd()%(i+1);int t=ord[i];ord[i]=ord[j];ord[j]=t;}
  for(int i=0;i<m;i++){int e=ord[i]; if(!inC[e])continue; int ok=1; for(int k=0;k<etn[e];k++)if(cnt[et[e][k]]==1){ok=0;break;}
    if(ok){inC[e]=0;csz--;for(int k=0;k<etn[e];k++)cnt[et[e][k]]--;}}
}
static void cover_swap(void){ // 2->1 swaps: add edge e, then prune; keep if smaller
  for(int it=0;it<3;it++){ int improved=0;
    for(int e=0;e<m;e++) if(!inC[e]&&etn[e]>0){
      // adding e: which cover edges become removable? those f whose all sole-covered triangles contain e
      inC[e]=1; for(int k=0;k<etn[e];k++)cnt[et[e][k]]++;
      int rem[8],nr=0;
      // candidates: other edges of triangles containing e
      for(int k=0;k<etn[e]&&nr<8;k++){int t=et[e][k]; for(int x=0;x<3;x++){int f=tri[t][x]; if(f==e||!inC[f])continue; int dup=0;for(int q=0;q<nr;q++)if(rem[q]==f)dup=1; if(dup)continue;
          int ok=1; for(int k2=0;k2<etn[f];k2++)if(cnt[et[f][k2]]==1){ok=0;break;}
          if(ok&&nr<8){ inC[f]=0; for(int k2=0;k2<etn[f];k2++)cnt[et[f][k2]]--; rem[nr++]=f; }}}
      if(nr>=2){csz+=1-nr;improved=1;}
      else { // undo
        for(int q=0;q<nr;q++){int f=rem[q];inC[f]=1;for(int k2=0;k2<etn[f];k2++)cnt[et[f][k2]]++;}
        inC[e]=0; for(int k=0;k<etn[e];k++)cnt[et[e][k]]--; }
    }
    if(!improved)break; }
}
static void cover(int restarts,int target){ // target: stop when csz<=target
  bestCn=1<<30; int col[MAXN];
  for(int r=0;r<restarts;r++){
    if(r%3!=2){ // cut-based
      for(int v=0;v<n;v++)col[v]=rnd()&1;
      if(r%3==1){int k=2+rnd()%(n/2>1?n/2:1); int ph=rnd()%n; for(int v=0;v<n;v++)col[v]=((v+ph)%k)<(k+(int)(rnd()&1))/2;}
      int ch=1; while(ch){ch=0; for(int v=0;v<n;v++){int same=0,diff=0; for(int w=0;w<n;w++)if(eid[v][w]>=0){ if(col[w]==col[v])same++; else diff++; }
          if(same>diff){col[v]^=1;ch=1;} } }
      csz=0; for(int e=0;e<m;e++){inC[e]=(col[eu[e]]==col[ev[e]])&&etn[e]>0; csz+=inC[e];}
    } else { // greedy
      static int unc[MAXT]; static int deg[MAXE]; for(int t=0;t<nt;t++)unc[t]=1; for(int e=0;e<m;e++){deg[e]=etn[e];inC[e]=0;} csz=0; int left=nt;
      while(left>0){ int be=-1,bd=0,ties=0; for(int e=0;e<m;e++){ if(deg[e]>bd){bd=deg[e];be=e;ties=1;} else if(deg[e]==bd&&bd>0){ties++; if(rnd()%ties==0)be=e;} }
        inC[be]=1;csz++; for(int k=0;k<etn[be];k++){int t=et[be][k]; if(unc[t]){unc[t]=0;left--; for(int x=0;x<3;x++)deg[tri[t][x]]--; }} }
    }
    prune_cover(); cover_swap(); prune_cover();
    if(csz<bestCn){bestCn=csz;memcpy(bestC,inC,m);}
    if(bestCn<=target)return;
  }
}
int main(int argc,char**argv){
  n=atoi(argv[1]); int R=argc>2?atoi(argv[2]):50; int dump=argc>3?atoi(argv[3]):0; int tb=argc>4?atoi(argv[4]):0;
  int h=n/2; long tot=0,ok=0,fail=0,tight=0,trifree=0; int units[MAXN],nu=0; for(int u=1;u<=h;u++)if(gcd(u,n)==1)units[nu++]=u;
  for(uint32_t S=1;S<(1u<<h);S++){
    // canonical under multipliers
    int canon=1; for(int i=0;i<nu&&canon;i++){int u=units[i]; uint32_t T=0; for(int d=1;d<=h;d++)if(S>>(d-1)&1){int x=(int)((long)d*u%n); if(x>n-x)x=n-x; T|=1u<<(x-1);} if(T<S)canon=0;}
    if(!canon)continue; tot++;
    build(S); if(nt==0){trifree++;ok++; if(dump)printf("%d %u P 0 C 0\n",n,S); continue;}
    int good=0;
    for(int round=0;round<4&&!good;round++){
      pack(R<<(2*round),m); cover(R<<(2*round),2*bestPn);
      if(bestCn<=2*bestPn)good=1; else { pack(R<<(2*round+1),bestCn); if(bestCn<=2*bestPn)good=1; }
    }
    if(good&&tb&&bestCn==2*bestPn){ // tie-break: try harder to obtain a strict certificate |C|<2|P|
      static int sP[MAXT]; static char sC[MAXE]; int sPn=bestPn,sCn=bestCn; memcpy(sP,bestP,sizeof(int)*bestPn); memcpy(sC,bestC,m);
      for(int round=0;round<3&&sCn==2*sPn;round++){
        cover(R<<(2*round+3),2*sPn-1); if(bestCn<sCn){sCn=bestCn;memcpy(sC,bestC,m);}
        if(sCn<2*sPn)break;
        pack(R<<(2*round+3),sCn+1); if(bestPn>sPn){sPn=bestPn;memcpy(sP,bestP,sizeof(int)*bestPn);}
      }
      bestPn=sPn;bestCn=sCn;memcpy(bestP,sP,sizeof(int)*sPn);memcpy(bestC,sC,m);
    }
    if(good){ok++; if(bestCn==2*bestPn)tight++;
      if(dump){printf("%d %u P %d",n,S,bestPn);for(int i=0;i<bestPn;i++)printf(" %d,%d,%d",tv[bestP[i]][0],tv[bestP[i]][1],tv[bestP[i]][2]);printf(" C %d",bestCn);for(int e=0;e<m;e++)if(bestC[e])printf(" %d,%d",eu[e],ev[e]);printf("\n");} }
    else {fail++; fprintf(stderr,"FAIL n=%d S=%u m=%d nt=%d P=%d C=%d\n",n,S,m,nt,bestPn,bestCn); if(dump)printf("%d %u FAIL P %d C %d\n",n,S,bestPn,bestCn);}
  }
  fprintf(stderr,"n=%d classes=%ld ok=%ld (trianglefree=%ld, gap0=%ld) fail=%ld\n",n,tot,ok,trifree,tight,fail);
  return 0;
}
