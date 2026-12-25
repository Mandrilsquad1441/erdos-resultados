// Own check for Erdos #425: is there a free set of size T in [n] containing n (normal form, Lemmas 1-3, jump paragraph)?
// Free = for k=2..r all k-subset products of the "relational" part B are distinct (exact integer products, bitmaps).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
static int n,r,T,s,L,Vt; static long long nodes;
static int S[200],ns, MP[60],Mm[60],nm, forcedMed=-1, forcedSmooth=0;
static u64 *bm[6]; static u64 *pr[6]; static int np[6]; static int Bv[64],nb;
static int isprime(int x){ if(x<2) return 0; for(int d=2;d*d<=x;d++) if(x%d==0) return 0; return 1; }
static int smooth(int x){ for(int p=2;p<=x;p++) if(isprime(p)&&x%p==0){ if(p>s) return 0; while(x%p==0) x/=p; } return 1; }
static int tst(u64*b,u64 v){ return (b[v>>6]>>(v&63))&1; } static void st(u64*b,u64 v){ b[v>>6]|=1ULL<<(v&63);} static void cl(u64*b,u64 v){ b[v>>6]&=~(1ULL<<(v&63));}
static int add(int x){ // returns 1 and keeps x if B+x stays free
  int old[6]; for(int j=1;j<r;j++) old[j]=np[j];
  for(int k=2;k<=r;k++){ for(int i=0;i<old[k-1];i++){ u64 v=(u64)x*pr[k-1][i]; if(tst(bm[k],v)){ // undo
          for(int kk=2;kk<=k;kk++){ int lim=(kk==k)?i:old[kk-1]; for(int ii=0;ii<lim;ii++) cl(bm[kk],(u64)x*pr[kk-1][ii]); } return 0; }
        st(bm[k],v); } }
  for(int k=r-1;k>=2;k--) for(int i=0;i<old[k-1];i++) pr[k][np[k]++]=(u64)x*pr[k-1][i];
  pr[1][np[1]++]=x; Bv[nb++]=x; return 1; }
static void rem(int x){ nb--; np[1]--; for(int k=2;k<r;k++){ np[k]-=np[k-1]; } // lengths of k-products added = old (k-1) length = np[k-1] after its own decrement
  for(int k=2;k<=r;k++) for(int i=0;i<np[k-1];i++) cl(bm[k],(u64)x*pr[k-1][i]); }
static int D[200]; static int Kc; static int found;
static int rd(int i,int need){ // can we pick `need` more core elements from S[i..] keeping freeness? (uses D for bound)
  if(need<=0) return 1; for(int j=i;j<ns;j++){ if(need>D[j]) return 0; if(add(S[j])){ int f=rd(j+1,need-1); rem(S[j]); if(f) return 1; } } return 0; }
static int coreDFS(int i,int have,int extra){ nodes++;
  if(extra+have>=Vt){ found=1; return 1; }
  for(int j=i;j<ns;j++){ if(extra+have+D[j]<Vt) return 0; if(add(S[j])){ int f=coreDFS(j+1,have+1,extra); if(f) return 1; rem(S[j]); } }
  return 0; }
static int Dcore; static int maxpat[60];
static int pats[60][1100][12], npat[60], pkey_max[60][1100]; static long pkey_sum[60][1100];
static int keyle(int a,long sa,int b,long sb){ return a<b || (a==b && sa<=sb); }
static int chosen[60][12], nch[60];
static int patDFS(int i,int pm,long ps,int extra){ nodes++;
  int ub=extra+Dcore; for(int j=i;j<nm;j++) ub+=maxpat[j]-1; if(ub<Vt) return 0;
  if(forcedMed<i || forcedMed<0){ if(coreDFS(0,forcedSmooth?1:0,extra)) return 1; }
  if(i>=nm) return 0;
  for(int a=0;a<npat[i];a++){ int *C=pats[i][a]; int k=C[0];
    if(!keyle(pkey_max[i][a],pkey_sum[i][a],pm,ps)) continue;
    if(i==forcedMed){ int has=0; for(int t=1;t<=k;t++) if(C[t]==Mm[i]) has=1; if(!has) continue; }
    int ok=1,t; for(t=1;t<=k;t++){ if(!add(MP[i]*C[t])){ ok=0; break; } }
    if(ok){ memcpy(chosen[i],C,sizeof(int)*12); nch[i]=1; if(patDFS(i+1,pkey_max[i][a],pkey_sum[i][a],extra+k-1)) return 1; nch[i]=0; }
    for(int u=t-1;u>=1;u--) rem(MP[i]*C[u]); }
  return 0; }
int main(int c,char**v){ n=atoi(v[1]); r=atoi(v[2]); T=atoi(v[3]); s=1; while((s+1)*(s+1)<=n) s++;
  L=0; for(int p=s+1;p<=n;p++) if(isprime(p)) L++; Vt=T-L;
  for(int k=2;k<=r;k++){ u64 m=1; for(int t=0;t<k;t++) m*=n; bm[k]=calloc(m/64+2,8); }
  for(int k=1;k<r;k++) pr[k]=malloc(sizeof(u64)*200000);
  ns=0; for(int x=n;x>=1;x--) if(smooth(x)) S[ns++]=x;    // core, decreasing
  nm=0; for(int p=s+1;2*p<=n;p++) if(isprime(p)){ MP[nm]=p; Mm[nm]=n/p; nm++; }
  if(!isprime(n)){ if(smooth(n)) forcedSmooth=1; else for(int i=0;i<nm;i++) if(n%MP[i]==0) forcedMed=i; }
  // D[]: exact max free subset of S[j..] (russian doll), computed on the core alone
  D[ns]=0; for(int j=ns-1;j>=0;j--){ D[j]=D[j+1]; if(add(S[j])){ if(rd(j+1,D[j+1])) D[j]=D[j+1]+1; rem(S[j]); } }
  Dcore=D[0];
  if(forcedSmooth){ // put n first: core loop starts after it; rebuild D without n is still a valid upper bound
    int ok=add(n); if(!ok){ printf("n=%d r=%d T=%d NONE (n alone)\n",n,r,T); return 0; }
    for(int j=0;j<ns-1;j++) S[j]=S[j+1]; ns--; for(int j=0;j<=ns;j++) D[j]=D[j+1]; }
  for(int i=0;i<nm;i++){ int m=Mm[i]; npat[i]=0; maxpat[i]=1;
    for(int mask=1;mask<(1<<m);mask++){ int C[12],k=0,g=0; for(int c2=1;c2<=m;c2++) if(mask>>(c2-1)&1){ C[++k]=c2; int a=g,b=c2; while(b){int t2=a%b;a=b;b=t2;} g=a; }
      if(k<2||g!=1) continue;
      // internal freeness: patterns as elements p*c
      int okk=1,t; for(t=1;t<=k;t++) if(!add(MP[i]*C[t])){okk=0;break;} for(int u=t-1;u>=1;u--) rem(MP[i]*C[u]); if(!okk) continue;
      C[0]=k; memcpy(pats[i][npat[i]],C,sizeof(int)*12); int mx=0; long sm=0; for(int t2=1;t2<=k;t2++){ if(C[t2]>mx) mx=C[t2]; sm+=1L<<C[t2]; }
      pkey_max[i][npat[i]]=mx; pkey_sum[i][npat[i]]=sm; npat[i]++; if(k>maxpat[i]) maxpat[i]=k; } }
  int f=patDFS(0,1<<30,1L<<40,0);
  if(f){ printf("n=%d r=%d T=%d FOUND nodes=%lld set:",n,r,T,nodes); for(int i=0;i<nb;i++) printf(" %d",Bv[i]);
         for(int p=s+1;p<=n;p++) if(isprime(p)){ int in=0; for(int i=0;i<nb;i++) if(Bv[i]%p==0) in=1; if(!in) printf(" %d",p);} printf("\n"); }
  else printf("n=%d r=%d T=%d NONE nodes=%lld Dcore=%d Vt=%d\n",n,r,T,nodes,Dcore,Vt);
  return 0; }
