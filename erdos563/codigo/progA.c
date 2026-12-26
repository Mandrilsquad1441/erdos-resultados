// progA.c  (program A)
// Is there a graph ("red" edges of a 2-colouring of K_n) with E edges such that for every listed m,
// every m-subset X has  t_m <= e(X) <= C(m,2)-t_m ?      (k = n-m <= 6)
// With S = complement of X:  e(X) = E - f(S),  f(S) = (sum of degrees in S) - e(S).
// Method: enumerate non-increasing degree sequences with sum 2E (Erdos-Gallai filter); for each, every k-set S
// gets an interval for e(S); then DFS over the pairs (row-major order) with unit propagation on the set
// constraints and on the degrees. Symmetry breaking inside classes of equal degree (see symok).
// usage: progA n E m1 t1 [m2 t2 ...]     (driver: celda.sh n m t)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 20
#define MAXS 20000
#define MAXP 200
static int n,E,nc; static int cm[8],ct[8],ck[8],clo[8],chi[8];
static int deg[MAXN];
static int ns; static unsigned smask[MAXS]; static int skind[MAXS]; static int semin[MAXS],semax[MAXS],sones[MAXS],sunk[MAXS];
static int snp[MAXS]; static int spair[MAXS][15];
static int np; static int pa[MAXP],pb[MAXP]; static int *plist[MAXP]; static int plen[MAXP]; static int pid[MAXN][MAXN];
static int rem_[MAXN],fre[MAXN]; static signed char val[MAXP];
static int trail[MAXP],tl=0;
static unsigned long long nodes=0,nseq=0,nseqpass=0,nwit=0; static int ALL=0;
static int C2(int x){return x*(x-1)/2;}
static void witness(void){
  nwit++;
  if(nwit<=2){ printf("WITNESS n=%d E=%d deg:",n,E); for(int i=0;i<n;i++)printf(" %d",deg[i]); printf("\n");
    for(int i=0;i<n;i++){ for(int j=0;j<n;j++)putchar(i!=j&&val[pid[i][j]]==1?'1':'0'); putchar('\n'); } fflush(stdout);}
}
// assign pair p := v, push on trail; returns 0 on immediate conflict (state still updated; undo via trail)
static int assign(int p,int v){
  val[p]=v; trail[tl++]=p;
  int a=pa[p],b=pb[p]; fre[a]--;fre[b]--; if(v){rem_[a]--;rem_[b]--;}
  int L=plen[p]; int *pl=plist[p];
  for(int i=0;i<L;i++){ int s=pl[i]; sunk[s]--; sones[s]+=v; }
  return 1;
}
static void undo_to(int mark){
  while(tl>mark){ int p=trail[--tl]; int v=val[p]; val[p]=-1; int a=pa[p],b=pb[p]; fre[a]++;fre[b]++; if(v){rem_[a]++;rem_[b]++;}
    int L=plen[p]; int *pl=plist[p]; for(int i=0;i<L;i++){ int s=pl[i]; sunk[s]++; sones[s]-=v; } }
}
// propagate everything implied starting from trail position 'from'. returns 0 on conflict
static int propagate(int from){
  int qh=from;
  while(qh<tl){
    int p=trail[qh++]; int a=pa[p],b=pb[p];
    for(int e=0;e<2;e++){ int x=e?b:a;
      if(rem_[x]<0||rem_[x]>fre[x]) return 0;
      if(fre[x]>0 && (rem_[x]==0||rem_[x]==fre[x])){ int v=(rem_[x]!=0);
        for(int y=0;y<n;y++) if(y!=x){ int q=pid[x][y]; if(val[q]<0) assign(q,v); } }
    }
    int L=plen[p]; int *pl=plist[p];
    for(int i=0;i<L;i++){ int s=pl[i];
      if(sones[s]>semax[s]||sones[s]+sunk[s]<semin[s]) return 0;
      if(sunk[s]>0){
        if(sones[s]==semax[s]){ for(int j=0;j<snp[s];j++){ int q=spair[s][j]; if(val[q]<0) assign(q,0);} }
        else if(sones[s]+sunk[s]==semin[s]){ for(int j=0;j<snp[s];j++){ int q=spair[s][j]; if(val[q]<0) assign(q,1);} }
      }
    }
  }
  return 1;
}
static int getenv_nosym=0;
// symmetry breaking: for consecutive vertices u,u+1 of equal degree require
// (M[u][w])_{w!=u,u+1} >=lex (M[u+1][w])_{w!=u,u+1}  (necessary for the lex-max labelling within degree classes)
static int symok(void){
  if(getenv_nosym) return 1;
  for(int u=0;u+1<n;u++) if(deg[u]==deg[u+1]){
    for(int w=0;w<n;w++){ if(w==u||w==u+1) continue; int x=val[pid[u][w]], y=val[pid[u+1][w]];
      if(x<0||y<0) break; if(x>y) break; if(x<y) return 0; }
  }
  return 1;
}
static int ord_[MAXP];
static int rec(void){
  // pick first unassigned pair (static order)
  int p=-1; for(int i=0;i<np;i++) if(val[ord_[i]]<0){p=ord_[i];break;}
  if(p<0){ witness(); return !ALL; }
  nodes++;
  for(int v=1;v>=0;v--){
    int mark=tl; assign(p,v);
    if(propagate(mark)&&symok()){ if(rec()) return 1; }
    undo_to(mark);
  }
  return 0;
}
static int tryseq(void){
  nseq++;
  { int s=0; for(int r=1;r<=n;r++){ s+=deg[r-1]; int rhs=r*(r-1); for(int i=r;i<n;i++) rhs+= deg[i]<r?deg[i]:r; if(s>rhs) return 0; } }
  for(int s=0;s<ns;s++){
    int c=skind[s]; int k=ck[c]; int ds=0; for(int v=0;v<n;v++) if(smask[s]>>v&1) ds+=deg[v];
    int lo=ds-chi[c], hi=ds-clo[c]; if(lo<0)lo=0; if(hi>C2(k))hi=C2(k); if(lo>hi) return 0;
    semin[s]=lo; semax[s]=hi; sones[s]=0; sunk[s]=C2(k);
  }
  nseqpass++;
  for(int v=0;v<n;v++){rem_[v]=deg[v];fre[v]=n-1;}
  memset(val,-1,sizeof val); tl=0;
  // initial propagation: sets already tight
  for(int s=0;s<ns;s++){ if(semax[s]==0){ for(int j=0;j<snp[s];j++) if(val[spair[s][j]]<0) assign(spair[s][j],0);} else if(semin[s]==sunk[s]+sones[s] && sunk[s]>0){ for(int j=0;j<snp[s];j++) if(val[spair[s][j]]<0) assign(spair[s][j],1);} }
  for(int x=0;x<n;x++){ if(deg[x]==0||deg[x]==n-1){ for(int y=0;y<n;y++) if(y!=x&&val[pid[x][y]]<0) assign(pid[x][y],deg[x]!=0); } }
  int r=0;
  if(propagate(0)&&symok()) r=rec();
  if(getenv("VERB")){ printf("seq"); for(int i=0;i<n;i++)printf(" %d",deg[i]); printf(" nodes=%llu wit=%llu\n",nodes,nwit); fflush(stdout);}
  return r;
}
static int genseq(int pos,int maxd,int left){
  if(pos==n){ if(left) return 0; return tryseq(); }
  int slots=n-pos;
  for(int d=maxd;d>=0;d--){
    if(d*slots<left) break;
    if(d>left) continue;
    int bad=0; for(int c=0;c<nc;c++) if(ck[c]==1 && (d<clo[c]||d>chi[c])) bad=1;
    if(bad) continue;
    deg[pos]=d;
    int fail=0;
    for(int c=0;c<nc&&!fail;c++){ int k=ck[c]; if(k>=2 && pos+1==k){ int s=0; for(int i=0;i<k;i++)s+=deg[i]; if(s-chi[c]>C2(k)) fail=1; } }
    if(fail) continue;
    if(genseq(pos+1,d,left-d)) return 1;
  }
  return 0;
}
int main(int argc,char**argv){
  n=atoi(argv[1]);E=atoi(argv[2]); nc=(argc-3)/2; ALL=getenv("ALL")!=NULL; getenv_nosym=getenv("NOSYM")!=NULL;
  ns=0;
  np=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++){ pa[np]=i;pb[np]=j; pid[i][j]=pid[j][i]=np; np++; }
  for(int c=0;c<nc;c++){ cm[c]=atoi(argv[3+2*c]); ct[c]=atoi(argv[4+2*c]); ck[c]=n-cm[c];
    clo[c]=E-C2(cm[c])+ct[c]; chi[c]=E-ct[c];
    if(ck[c]>6){fprintf(stderr,"k>6 unsupported\n");return 2;}
    if(ck[c]>=2){ for(unsigned m=0;m<(1u<<n);m++) if(__builtin_popcount(m)==ck[c]){ if(ns>=MAXS){fprintf(stderr,"too many sets\n");return 2;} smask[ns]=m; skind[ns]=c; snp[ns]=0;
        for(int i=0;i<n;i++) if(m>>i&1) for(int j=i+1;j<n;j++) if(m>>j&1) spair[ns][snp[ns]++]=pid[i][j]; ns++; } }
  }
  for(int p=0;p<np;p++){ int i=pa[p],j=pb[p]; int cnt=0; for(int s=0;s<ns;s++) if((smask[s]>>i&1)&&(smask[s]>>j&1)) cnt++;
      plist[p]=malloc(sizeof(int)*(cnt+1)); plen[p]=0; for(int s=0;s<ns;s++) if((smask[s]>>i&1)&&(smask[s]>>j&1)) plist[p][plen[p]++]=s; }
  { int c=0; if(!getenv("COLMAJOR")){ for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) ord_[c++]=pid[i][j]; } else { for(int p=0;p<np;p++) ord_[p]=p; } }
  genseq(0,n-1,2*E);
  printf("n=%d E=%d constraints:",n,E); for(int c=0;c<nc;c++)printf(" (m=%d,t=%d,f in[%d,%d])",cm[c],ct[c],clo[c],chi[c]);
  printf(" degseqs=%llu passfilter=%llu nodes=%llu witnesses=%llu result=%s\n",nseq,nseqpass,nodes,nwit,(nwit>0)?"SAT":"UNSAT");
  return 0;
}
