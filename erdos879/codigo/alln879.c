// Erdos 879: exact G(n) for EVERY n in [n1,n2], each with a primal set and an integer dual price vector,
// the dual being checked by the reduction lemma (see write-up, Lemma 2):
//   (B1) u_p >= P_n(p) for p <= sqrt(n);  (B2) u_p + u_q >= p^a q for all p <= sqrt(n) < q prime, p^a q <= n;
//   (A)  for every pair of small primes p<p': either u_p+u_p' >= n, or every multiple m<=n of p*p' is checked directly.
// Usage: alln879 n1 n2 K > table      (lines: n G(n) slack2 ; slack2 = lower bound for min slack over m with >=2 small primes)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long i64;
#define MAXS 4000
#define MAXE 4000000
static int n2; static int *prevp, *spf; static i64 *PS; static int *plist; static int npl;
static int sp[MAXS]; static i64 base[MAXS], al[MAXS]; static int ns;
typedef struct { int l; int r; i64 w; } Edge; static Edge E[MAXE]; static int nE; static int st[MAXS+1];
static int *rid, *rstamp; static int rq[MAXE]; static int nr;
static i64 u[MAXS], v[MAXE+MAXS], dist[MAXE+MAXS]; static int mr[MAXE+MAXS], ml[MAXS], prevL[MAXE+MAXS], stamp[MAXE+MAXS], touched[MAXE+MAXS]; static char done[MAXE+MAXS];
typedef struct { i64 d; int j; } HN; static HN H[MAXE+MAXS+16]; static int hn;
static void hpush(i64 d,int j){ int i=hn++; while(i>0){int p=(i-1)/2; if(H[p].d<=d)break; H[i]=H[p]; i=p;} H[i].d=d;H[i].j=j; }
static HN hpop(void){ HN top=H[0]; HN x=H[--hn]; int i=0; for(;;){int c=2*i+1; if(c>=hn)break; if(c+1<hn&&H[c+1].d<H[c].d)c++; if(H[c].d>=x.d)break; H[i]=H[c]; i=c;} H[i]=x; return top; }
static i64 beta_of(int q,int n){ return (rstamp[q]==n)? -v[rid[q]] : 0; }
// returns 1 if certified; fills *G and *slack2
static int solve(int n,int K,i64*G,i64*slack2){
  int R=0; while((i64)(R+1)*(R+1)<=n) R++;
  ns=0; for(int t=0;t<npl&&plist[t]<=R;t++){ sp[ns]=plist[t]; i64 p=sp[ns],b=p; while(b<=n/p)b*=p; base[ns]=b; ns++; }
  nE=0; nr=0;
  for(int i=0;i<ns;i++){ i64 p=sp[i],pa=p; st[i]=nE;
    while(n/pa>R){ int cap=(int)(n/pa); i64 lower=(pa<=n/p)? n/(pa*p):0; if(lower<R)lower=R; int got=0; int q=prevp[cap];
      while(q>lower&&got<K){ i64 w=pa*q-q-base[i]; if(w>0){ if(nE>=MAXE){fprintf(stderr,"MAXE\n");exit(2);} if(rstamp[q]!=n){rstamp[q]=n;rid[q]=nr;rq[nr]=q;nr++;} E[nE].l=i;E[nE].r=rid[q];E[nE].w=w;nE++; } got++; q=prevp[q-1]; }
      if(pa>n/p)break; pa*=p; } }
  st[ns]=nE;
  int NRt=nr+ns; for(int j=0;j<NRt;j++){mr[j]=-1;v[j]=0;stamp[j]=0;}
  for(int i=0;i<ns;i++){ ml[i]=-1; i64 mn=0; for(int e=st[i];e<st[i+1];e++) if(-E[e].w<mn)mn=-E[e].w; u[i]=mn; }
  const i64 INF=(i64)4e18;
  for(int s=0;s<ns;s++){ int nt=0; hn=0; int endj=-1; i64 dstar=0; int L=s; i64 off=0;
    for(;;){
      for(int e=st[L];e<st[L+1];e++){ int j=E[e].r; i64 nd=off-E[e].w-u[L]-v[j]; if(stamp[j]!=s+1){stamp[j]=s+1;dist[j]=INF;done[j]=0;touched[nt++]=j;} if(!done[j]&&nd<dist[j]){dist[j]=nd;prevL[j]=L;hpush(nd,j);} }
      { int j=nr+L; i64 nd=off-u[L]-v[j]; if(stamp[j]!=s+1){stamp[j]=s+1;dist[j]=INF;done[j]=0;touched[nt++]=j;} if(!done[j]&&nd<dist[j]){dist[j]=nd;prevL[j]=L;hpush(nd,j);} }
      int found=0; while(hn>0){ HN t=hpop(); int j=t.j; if(done[j]||t.d!=dist[j])continue; done[j]=1; if(mr[j]<0){endj=j;dstar=t.d;found=2;break;} L=mr[j]; off=t.d; found=1; break; }
      if(found==2)break; if(found==0){fprintf(stderr,"no path\n");exit(2);} }
    for(int t=0;t<nt;t++){ int j=touched[t]; if(done[j]&&j!=endj){ i64 dl=dstar-dist[j]; v[j]-=dl; u[mr[j]]+=dl; } }
    u[s]+=dstar;
    int j=endj; for(;;){ int LL=prevL[j]; int pj=ml[LL]; mr[j]=LL; ml[LL]=j; if(LL==s)break; j=pj; } }
  // ---- certificate check (independent of how the matching was found) ----
  i64 gain=0, sal=0, sbe=0;
  for(int i=0;i<ns;i++){ al[i]=-u[i]; if(al[i]<0) return 0; sal+=al[i]; }                 // (B1): u_p = base + alpha >= P_n(p)
  for(int j=0;j<nr;j++){ if(v[j]>0) return 0; sbe+=-v[j]; }
  // primal: matched pairs (i, q) with distinct i, distinct q (matching), element p^a q <= n
  for(int i=0;i<ns;i++){ int j=ml[i]; if(j<0) return 0; if(j>=nr) continue; if(mr[j]!=i) return 0; int q=rq[j]; i64 p=sp[i],pa=p; while(pa<=n/q/p)pa*=p; if(pa*q>n) return 0; gain+=pa*q-q-base[i]; }
  if(gain!=sal+sbe) return 0;                                                               // primal value == dual value
  // (B2): for every small p, every exponent a, every prime q in (max(R,n/p^(a+1)), n/p^a]: alpha_p + beta_q >= (p^a-1) q - P_n(p).
  //       walking q downwards; once beta_q = 0 and the inequality holds, it holds for all smaller q of the same a (monotone in q).
  for(int i=0;i<ns;i++){ i64 p=sp[i],pa=p;
    while(n/pa>R){ int cap=(int)(n/pa); i64 lower=(pa<=n/p)? n/(pa*p):0; if(lower<R)lower=R; int q=prevp[cap];
      while(q>lower){ i64 w=pa*q-q-base[i]; i64 b=beta_of(q,n); if(al[i]+b<w) return 0; if(b==0)break; q=prevp[q-1]; }
      if(pa>n/p)break; pa*=p; } }
  // (A): pairs of small primes
  i64 s2=(i64)4e18;
  for(int i=0;i<ns;i++) for(int k=i+1;k<ns;k++){ i64 tot=base[i]+al[i]+base[k]+al[k]; if(tot>=n){ if(tot-n<s2)s2=tot-n; continue; }
      i64 pp=(i64)sp[i]*sp[k]; for(i64 m=pp;m<=n;m+=pp){ i64 x=m,sum=0; while(x>1){ int r=spf[x]; while(x%r==0)x/=r; if(r<=R){ int lo=0,hi=ns-1; while(lo<hi){int md=(lo+hi)/2; if(sp[md]<r)lo=md+1; else hi=md;} sum+=base[lo]+al[lo]; } else sum+=r+beta_of(r,n); }
        if(sum<m) return 0; if(sum-m<s2)s2=sum-m; } }
  i64 sb=0; for(int i=0;i<ns;i++)sb+=base[i];
  *G=1+sb+(PS[n]-PS[R])+gain; *slack2=(s2==(i64)4e18)?-1:s2; return 1; }
int main(int argc,char**argv){ int n1=atoi(argv[1]); n2=atoi(argv[2]); int K0=atoi(argv[3]);
  prevp=calloc(n2+2,sizeof(int)); spf=calloc(n2+2,sizeof(int)); PS=calloc(n2+2,sizeof(i64)); rid=calloc(n2+2,sizeof(int)); rstamp=calloc(n2+2,sizeof(int)); plist=malloc((n2/2+10)*sizeof(int)); npl=0;
  for(i64 i=2;i<=n2;i++){ if(!spf[i]){ spf[i]=(int)i; plist[npl++]=(int)i; for(i64 j=i*i;j<=n2;j+=i) if(!spf[j])spf[j]=(int)i; } }
  for(int i=1;i<=n2;i++){ int pr=(i>=2&&spf[i]==i); prevp[i]=pr?i:prevp[i-1]; PS[i]=PS[i-1]+(pr?i:0); }
  long fails=0, retries=0; i64 minrel=-1; int argmin=0; long nonpos=0;
  for(int n=n1;n<=n2;n++){ i64 G=0,s2=0; int K=K0, ok=0;
    while(!(ok=solve(n,K,&G,&s2))){ if(K>=n) break; K*=4; retries++; for(int q=2;q<=n;q++) if(rstamp[q]==n) rstamp[q]=0; }
    if(!ok){ fails++; printf("%d FAIL\n",n); continue; }
    printf("%d %lld %lld\n",n,G,s2);
    if(s2>=0){ if(s2<=0) nonpos++; if(minrel<0||s2<minrel){minrel=s2;argmin=n;} } }
  fprintf(stderr,"range [%d,%d]: fails=%ld retries=%ld min_slack2=%lld at n=%d nonpositive_slack2=%ld\n",n1,n2,fails,retries,minrel,argmin,nonpos); return 0; }
