// Erdos 879: G(N) via baseline + bipartite matching small primes (<=sqrt N) x large primes, with LP dual.
// Output: certificate file. Usage: solve879 N K out
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef long long i64; typedef unsigned long long u64;
static i64 N, R; static int K;
static int *sp; static int ns; static i64 *base;
typedef struct { int l; int r; i64 w; } Edge;  /* during generation w holds q */
typedef struct { int l; int a; i64 qn; } Trunc; static Trunc *T; static size_t nT=0,capT=0;
static Edge *E; static size_t nE=0, capE=0;
static void addE(int l,i64 q){ if(nE==capE){capE=capE?capE*2:1<<20;E=realloc(E,capE*sizeof(Edge));} E[nE].l=l;E[nE].w=q;E[nE].r=0;nE++; }
static i64 wgt(int l,i64 q,int*aout){ i64 p=sp[l],pa=p; int a=1; while(pa<=N/q/p){pa*=p;a++;} if(aout)*aout=a; return pa*q-q-base[l]; }
static int cmpq(const void*a,const void*b){i64 x=*(i64*)a,y=*(i64*)b;return x<y?-1:x>y;}
static int cmpE(const void*a,const void*b){const Edge*x=a,*y=b; if(x->l!=y->l) return x->l<y->l?-1:1; return x->w<y->w?-1:x->w>y->w;}
// heap
typedef struct { i64 d; int j; } HN; static HN *H; static int hn=0, hcap=0;
static void hpush(i64 d,int j){ if(hn==hcap){hcap=hcap?hcap*2:1<<16;H=realloc(H,hcap*sizeof(HN));} int i=hn++; while(i>0){int p=(i-1)/2; if(H[p].d<=d)break; H[i]=H[p]; i=p;} H[i].d=d;H[i].j=j; }
static HN hpop(void){ HN top=H[0]; HN x=H[--hn]; int i=0; for(;;){int c=2*i+1; if(c>=hn)break; if(c+1<hn&&H[c+1].d<H[c].d)c++; if(H[c].d>=x.d)break; H[i]=H[c]; i=c;} H[i]=x; return top; }
int main(int argc,char**argv){
  N=atoll(argv[1]); K=atoi(argv[2]); const char*out=argv[3];
  R=(i64)sqrtl((long double)N); while(R*R>N)R--; while((R+1)*(R+1)<=N)R++;
  // small primes
  char *cs=calloc(R+2,1); sp=malloc((R+2)*sizeof(int)); ns=0;
  for(i64 i=2;i<=R;i++){ if(!cs[i]){ sp[ns++]=(int)i; for(i64 j=i*i;j<=R;j+=i)cs[j]=1; } }
  base=malloc(ns*sizeof(i64));
  for(int i=0;i<ns;i++){ i64 p=sp[i],b=p; while(b<=N/p) b*=p; base[i]=b; }
  // candidate edges
  i64 Wmax=(i64)K*60+1000; char *win=malloc(Wmax+1);
  for(int i=0;i<ns;i++){ i64 p=sp[i]; i64 pa=p; int a=1;
    while(N/pa>R){ i64 cap=N/pa; i64 lower = (pa<=N/p)? N/(pa*p) : 0; if(lower<R) lower=R; // q in (lower,cap]
      i64 hi=cap; int got=0; i64 nextq=0;
      while(got<=K && hi>lower){ i64 lo=hi-Wmax+1; if(lo<=lower) lo=lower+1; i64 W=hi-lo+1; memset(win,0,W);
        for(int t=0;t<ns;t++){ i64 pr=sp[t]; if(pr*pr>hi)break; i64 st=((lo+pr-1)/pr)*pr; if(st<pr*pr)st=pr*pr; for(i64 x=st;x<=hi;x+=pr)win[x-lo]=1; }
        for(i64 x=hi;x>=lo&&got<=K;x--) if(!win[x-lo]){ if(got==K){ nextq=x; got++; break; } if(pa*x-x-base[i]>0) addE(i,x); got++; }
        hi=lo-1; }
      if(nextq){ if(nT==capT){capT=capT?capT*2:1<<12;T=realloc(T,capT*sizeof(Trunc));} T[nT].l=i;T[nT].a=a;T[nT].qn=nextq;nT++; }
      if(pa>N/p)break; pa*=p; a++; } }
  fprintf(stderr,"ns=%d edges=%zu\n",ns,nE);
  // right ids
  i64 *qs=malloc(nE*sizeof(i64)); for(size_t e=0;e<nE;e++)qs[e]=E[e].w; qsort(qs,nE,sizeof(i64),cmpq);
  int nr=0; for(size_t e=0;e<nE;e++) if(e==0||qs[e]!=qs[e-1]) qs[nr++]=qs[e];
  qsort(E,nE,sizeof(Edge),cmpE);
  // dedupe same (l,q): keep max w
  { size_t m=0; for(size_t e=0;e<nE;e++){ if(m>0&&E[m-1].l==E[e].l&&E[m-1].w==E[e].w){ } else E[m++]=E[e]; } nE=m; }
  for(size_t e=0;e<nE;e++){ i64 q=E[e].w; int lo=0,hi=nr-1; while(lo<hi){int mid=(lo+hi)/2; if(qs[mid]<q)lo=mid+1; else hi=mid;} E[e].r=lo; E[e].w=wgt(E[e].l,q,0); }
  size_t *st=calloc(ns+1,sizeof(size_t)); for(size_t e=0;e<nE;e++) st[E[e].l+1]++; for(int i=0;i<ns;i++) st[i+1]+=st[i];
  // right nodes: 0..nr-1 real, nr+i dummy of i
  int NRt=nr+ns; i64 *u=calloc(ns,sizeof(i64)), *v=calloc(NRt,sizeof(i64)), *dist=malloc(NRt*sizeof(i64));
  int *mr=malloc(NRt*sizeof(int)), *ml=malloc(ns*sizeof(int)), *prevL=malloc(NRt*sizeof(int)); char *done=calloc(NRt,1); int *stamp=calloc(NRt,sizeof(int));
  int *touched=malloc(NRt*sizeof(int)); 
  for(int j=0;j<NRt;j++)mr[j]=-1; for(int i=0;i<ns;i++){ ml[i]=-1; i64 mn=0; for(size_t e=st[i];e<st[i+1];e++) if(-E[e].w<mn) mn=-E[e].w; u[i]=mn; }
  const i64 INF=(i64)4e18;
  for(int s=0;s<ns;s++){
    int nt=0; hn=0; int cur=s; i64 curd=0; int endj=-1; i64 dstar=0;
    // relax from left node 'cur' with offset curd
    #define RELAX(L,off) do{ int LL=(L); i64 oo=(off); for(size_t e=st[LL];e<st[LL+1];e++){ int j=E[e].r; i64 nd=oo+(-E[e].w)-u[LL]-v[j]; if(stamp[j]!=s+1){stamp[j]=s+1;dist[j]=INF;done[j]=0;touched[nt++]=j;} if(!done[j]&&nd<dist[j]){dist[j]=nd;prevL[j]=LL;hpush(nd,j);} } \
       { int j=nr+LL; i64 nd=oo+0-u[LL]-v[j]; if(stamp[j]!=s+1){stamp[j]=s+1;dist[j]=INF;done[j]=0;touched[nt++]=j;} if(!done[j]&&nd<dist[j]){dist[j]=nd;prevL[j]=LL;hpush(nd,j);} } }while(0)
    RELAX(cur,curd);
    while(hn>0){ HN t=hpop(); int j=t.j; if(done[j]||t.d!=dist[j])continue; done[j]=1; if(mr[j]<0){endj=j;dstar=t.d;break;} RELAX(mr[j],t.d); }
    if(endj<0){fprintf(stderr,"no path\n");return 1;}
    // update duals
    for(int t=0;t<nt;t++){ int j=touched[t]; if(done[j]&&j!=endj&&dist[j]<=dstar){ i64 dl=dstar-dist[j]; v[j]-=dl; u[mr[j]]+=dl; } }
    u[s]+=dstar;
    // augment
    int j=endj; while(1){ int L=prevL[j]; int pj=ml[L]; mr[j]=L; ml[L]=j; if(L==s)break; j=pj; }
  }
  // check dual feasibility on edges & compute value
  i64 gain=0; int nm=0; for(int i=0;i<ns;i++){ if(u[i]>0){fprintf(stderr,"u>0\n");return 1;} }
  for(size_t e=0;e<nE;e++){ i64 al=-u[E[e].l], be=-v[E[e].r]; if(al+be<E[e].w){fprintf(stderr,"dual infeasible\n");return 1;} if(ml[E[e].l]==E[e].r){ if(al+be!=E[e].w){fprintf(stderr,"CS fail\n");return 1;} gain+=E[e].w; nm++; } }
  i64 dualsum=0; for(int i=0;i<ns;i++)dualsum+=-u[i]; for(int j=0;j<nr;j++){ if(v[j]>0){fprintf(stderr,"v>0\n");return 1;} dualsum+=-v[j]; }
  fprintf(stderr,"matched=%d gain=%lld dualsum=%lld nr=%d\n",nm,gain,dualsum,nr);
  FILE*f=fopen(out,"w"); fprintf(f,"N %lld\nGAIN %lld\n",N,gain);
  fprintf(f,"SMALL %d\n",ns); for(int i=0;i<ns;i++) fprintf(f,"%d %lld\n",sp[i],base[i]+(-u[i]));
  int nb=0; for(int j=0;j<nr;j++) if(v[j]<0) nb++; fprintf(f,"BETA %d\n",nb); for(int j=0;j<nr;j++) if(v[j]<0) fprintf(f,"%lld %lld\n",qs[j],-v[j]);
  fprintf(f,"PAIRS %d\n",nm); for(size_t e=0;e<nE;e++) if(ml[E[e].l]==E[e].r){ int a; wgt(E[e].l,qs[E[e].r],&a); fprintf(f,"%d %d %lld\n",sp[E[e].l],a,qs[E[e].r]); }
  { long bad=0; for(size_t t=0;t<nT;t++){ i64 p=sp[T[t].l],pa=1; for(int k=0;k<T[t].a;k++)pa*=p; i64 w=pa*T[t].qn-T[t].qn-base[T[t].l]; if(-u[T[t].l]<w) bad++; } fprintf(stderr,"truncated windows=%zu, insufficient=%ld%s\n",nT,bad,bad?"  (INCREASE K)":""); }
  fclose(f); return 0; }
