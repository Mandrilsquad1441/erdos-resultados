// degb.c  (program B; written separately from qs4.c, no shared code)
// Is there a red/blue colouring of K_n in which every m-set has >= t red and >= t blue edges?
// Reduction used: fix the number E of red edges (E <= C(n,2)/2 by colour swap) and the red degrees
// d_0 <= d_1 <= ... <= d_{n-1} (relabelling). For an L-set X with complement S,
//     red(X) = E - sum_{v in S} d_v + red(S),
// so "tL <= red(X) <= C(L,2)-tL" becomes an interval for red(S), S of size n-L. Levels L = m..n-1 are used,
// with t_m = t, t_{L+1} = ceil((L+1) t_L/(L-1)) (averaging; implied by level m). Vertex degrees are cardinality
// constraints on the stars. DFS in row-major order with unit propagation. Symmetry inside classes of equal
// degree: the row-major string must not increase under an adjacent transposition (u,u+1) with d_u = d_{u+1}.
// usage: degb n m t
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { short lo,hi,ones,unk,len; unsigned char pairs[21]; unsigned mask; short lev; } Con;
static int n,m,t,np,E; static int P[20][20];
static Con *con; static int ncon,nset;
static int *memb[200]; static int nmemb[200];
static signed char x[200]; static int trail[200],tl;
static int d[20]; static int tL[21];
static unsigned long long nodes=0,nseq=0,ntried=0; static int found=0; static signed char sol[200]; static int sold[20],solE;
static int C2(int a){return a*(a-1)/2;}
static void set(int p,int v){ x[p]=v; trail[tl++]=p; int *mb=memb[p]; int k=nmemb[p]; for(int i=0;i<k;i++){ Con *c=&con[mb[i]]; c->unk--; c->ones+=v; } }
static void unset(int mark){ while(tl>mark){ int p=trail[--tl]; int v=x[p]; x[p]=-1; int *mb=memb[p]; int k=nmemb[p]; for(int i=0;i<k;i++){ Con *c=&con[mb[i]]; c->unk++; c->ones-=v; } } }
static int tight(Con *c){ // returns 0 on conflict; forces remaining pairs when tight
  if(c->ones>c->hi || c->ones+c->unk<c->lo) return 0;
  if(c->unk){ int f=-1; if(c->ones==c->hi) f=0; else if(c->ones+c->unk==c->lo) f=1;
    if(f>=0) for(int j=0;j<c->len;j++) if(x[c->pairs[j]]<0) set(c->pairs[j],f); }
  return 1;
}
static int prop(int from){
  for(int q=from;q<tl;q++){ int p=trail[q]; int *mb=memb[p]; int k=nmemb[p]; for(int i=0;i<k;i++) if(!tight(&con[mb[i]])) return 0; }
  return 1;
}
static int lexok(void){
  for(int u=0;u+1<n;u++) if(d[u]==d[u+1]){
    int dec=0;
    for(int i=0;i<u&&!dec;i++){ int a=x[P[i][u]],b=x[P[i][u+1]]; if(a<0||b<0) dec=1; else if(a>b) dec=1; else if(a<b) return 0; }
    for(int j=u+2;j<n&&!dec;j++){ int a=x[P[u][j]],b=x[P[u+1][j]]; if(a<0||b<0) dec=1; else if(a>b) dec=1; else if(a<b) return 0; }
  }
  return 1;
}
static void dfs(void){
  int p=0; while(p<np && x[p]>=0) p++;
  if(p==np){ found=1; memcpy(sol,x,sizeof sol); memcpy(sold,d,sizeof sold); solE=E; return; }
  nodes++;
  for(int v=0;v<=1 && !found;v++){ int mark=tl; set(p,v); if(prop(mark)&&lexok()) dfs(); unset(mark); }
}
static void tryseq(void){
  nseq++;
  // intervals for the set constraints
  for(int c=0;c<nset;c++){ Con *k=&con[c]; int s=0; for(int v=0;v<n;v++) if(k->mask>>v&1) s+=d[v];
    int L=k->lev; int lo=tL[L]-E+s, hi=C2(L)-tL[L]-E+s; int cap=C2(n-L); if(lo<0)lo=0; if(hi>cap)hi=cap; if(lo>hi) return; k->lo=lo;k->hi=hi; }
  for(int v=0;v<n;v++){ con[nset+v].lo=con[nset+v].hi=d[v]; }
  ntried++;
  memset(x,-1,sizeof x); tl=0; for(int c=0;c<ncon;c++){ con[c].ones=0; con[c].unk=con[c].len; }
  int ok=1; for(int c=0;c<ncon&&ok;c++) ok=tight(&con[c]);
  if(ok && prop(0) && lexok()) dfs();
  unset(0);
}
static void gen(int pos,int mind,int left){   // non-decreasing degrees
  if(found) return;
  if(pos==n){ if(left==0) tryseq(); return; }
  int slots=n-pos;
  int dlo=E-(C2(n-1)-tL[n-1]), dhi=E-tL[n-1];   // from level n-1 (single deleted vertex)
  if(dlo<0)dlo=0; if(dhi>n-1)dhi=n-1; if(mind>dlo)dlo=mind;
  for(int v=dlo;v<=dhi;v++){ if(v*slots>left) break; if(dhi*(slots-1)+v<left) continue; d[pos]=v; gen(pos+1,v,left-v); }
}
int main(int argc,char**argv){
  n=atoi(argv[1]);m=atoi(argv[2]);t=atoi(argv[3]);
  if(n-m>7||n>19){fprintf(stderr,"unsupported\n");return 2;}
  np=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ P[i][j]=P[j][i]=np; np++; }
  tL[m]=t; for(int L=m;L<n;L++) tL[L+1]=((L+1)*tL[L]+(L-2))/(L-1);
  size_t tot=0; for(int L=m;L<=n-2;L++){ size_t b=1; for(int i=0;i<n-L;i++) b=b*(n-i)/(i+1); tot+=b; }
  con=calloc(tot+n+2,sizeof(Con)); ncon=0;
  for(int L=m;L<=n-2;L++) for(unsigned mask=0;mask<(1u<<n);mask++) if(__builtin_popcount(mask)==n-L){ Con *c=&con[ncon++]; c->mask=mask;c->lev=L;c->len=0;
      for(int i=0;i<n;i++) if(mask>>i&1) for(int j=i+1;j<n;j++) if(mask>>j&1) c->pairs[c->len++]=P[i][j]; }
  nset=ncon;
  if(n>19){fprintf(stderr,"n<=19 only\n");return 2;}
  for(int v=0;v<n;v++){ Con *c=&con[ncon++]; c->len=0; for(int w=0;w<n;w++) if(w!=v) c->pairs[c->len++]=P[v][w]; }
  for(int c=0;c<ncon;c++) for(int j=0;j<con[c].len;j++) nmemb[con[c].pairs[j]]++;
  for(int p=0;p<np;p++){ memb[p]=malloc(sizeof(int)*(nmemb[p]+1)); nmemb[p]=0; }
  for(int c=0;c<ncon;c++) for(int j=0;j<con[c].len;j++){ int p=con[c].pairs[j]; memb[p][nmemb[p]++]=c; }
  int Elo=tL[n], Ehi=C2(n)/2;
  for(E=Elo;E<=Ehi&&!found;E++){ unsigned long long n0=nodes,s0=nseq,t0=ntried; gen(0,0,2*E); printf("B: n=%d m=%d t=%d E=%d degseqs=%llu searched=%llu nodes=%llu %s\n",n,m,t,E,nseq-s0,ntried-t0,nodes-n0,found?"SAT":"UNSAT"); fflush(stdout); }
  printf("B: CELL n=%d m=%d t=%d : %s (E range %d..%d) total nodes=%llu\n",n,m,t,found?"SAT":"UNSAT",Elo,Ehi,nodes);
  if(found){ printf("B-WITNESS E=%d\n",solE); for(int i=0;i<n;i++){ for(int j=0;j<n;j++) putchar(i!=j&&sol[P[i][j]]==1?'1':'0'); putchar('\n'); } }
  return 0;
}
