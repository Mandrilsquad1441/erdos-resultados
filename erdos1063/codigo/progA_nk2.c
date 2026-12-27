/* Program A (v2): exact n_k for Erdos #1063.
   n_k = least n >= 2k such that exactly one of n-i (0<=i<k) fails to divide C(n,k).
   Method: for each prime p<=k, an exact status table on residues mod Q_p (p^2 for p>sqrt(k),
   p^(2A+1) for p^A<=k<p^(A+1), A>=2): status = ALL (every n-i passes at p), ONLY i, or NONE (>=2 fail).
   n is a solution with exception e iff every prime has status ALL or ONLY e, and not all ALL.
   For each e: MITM over a chosen set of moduli q_p | Q_p using projected allowed sets
   (a necessary condition), then the exact status at every prime, then a literal valuation check.
   Usage: nk2 k log2X [maxside] [e_lo e_hi]   or   nk2 k n<decimal X> [maxside] [e_lo e_hi] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef unsigned __int128 u128;
typedef unsigned long long u64;
#define MAXP 200
static int K, np; static int P[MAXP], Mp[MAXP]; static u64 Q[MAXP];
static signed short *ST[MAXP];
static int vpu(u64 x,int p){int v=0; while(x%p==0){x/=p;v++;} return v;}
static int vpfact(int k,int p){int s=0; long long q=p; while(q<=k){s+=k/q; q*=p;} return s;}
static void classify(int idx){
  int p=P[idx], m=Mp[idx]; u64 q=Q[idx]; int k=K; int vk=vpfact(k,p);
  signed short *st=malloc(sizeof(short)*q); int *v=malloc(sizeof(int)*k);
  for(u64 x=0;x<q;x++){
    int istar=-1; long long S=0;
    for(int i=0;i<k;i++){ u64 r=(x+q*8-(u64)i)%q; if(r==0){v[i]=m; istar=i;} else v[i]=vpu(r,p); S+=v[i]; }
    int stat[2];
    for(int t=0;t<2;t++){ long long add=(t==1 && istar>=0)?64:0; long long kap=S+add-vk; int nv=0,who=-1;
      for(int i=0;i<k;i++){ long long vi=v[i]+((i==istar)?add:0); if(vi>kap){nv++;who=i;} }
      stat[t]= nv==0?-1:(nv==1?who:-2); }
    if(stat[0]!=stat[1]){ fprintf(stderr,"MIXED p=%d x=%llu\n",p,x); exit(3);} st[x]=(short)stat[0];
  }
  ST[idx]=st; free(v);
}
static int vpu128(u128 x,int p){int v=0; while(x%p==0){x/=p;v++;} return v;}
/* literal check via Legendre: fails(i) iff v_p(n-i) > v_p(C(n,k)) for some prime p<=k */
static int verify(u128 n,int k,int *fail){
  int bad[1024]={0}; 
  for(int j=0;j<np;j++){ int p=P[j]; long long S=0; int vv[1024];
    for(int i=0;i<k;i++){ vv[i]=vpu128(n-(u128)i,p); S+=vv[i]; }
    long long kap=S-vpfact(k,p);
    for(int i=0;i<k;i++) if(vv[i]>kap) bad[i]=1; }
  int c=0; for(int i=0;i<k;i++) if(bad[i]){c++; *fail=i;} return c;
}
static void pr128(u128 x,char*buf){ char t[64]; int l=0; if(x==0){strcpy(buf,"0");return;} while(x){t[l++]='0'+(int)(x%10); x/=10;} for(int i=0;i<l;i++) buf[i]=t[l-1-i]; buf[l]=0; }
static int cmpu(const void*a,const void*b){ u128 x=*(const u128*)a,y=*(const u128*)b; return x<y?-1:(x>y?1:0);} 
static u128 mulmod(u128 a,u128 b,u128 M){ u128 r=0; a%=M; while(b){ if(b&1){ r+=a; if(r>=M) r-=M;} b>>=1; if(b){ a+=a; if(a>=M) a-=M; } } return r; }
static u64 inv_mod(u64 a,u64 m){ long long t=0,nt=1; long long r=m,nr=a%m; while(nr){ long long qq=r/nr, tmp; tmp=t-qq*nt; t=nt; nt=tmp; tmp=r-qq*nr; r=nr; nr=tmp;} if(r!=1){fprintf(stderr,"noinv\n");exit(4);} if(t<0) t+=m; return (u64)t; }
int main(int argc,char**argv){
  K=atoi(argv[1]); double lx=atof(argv[2]); int k=K; double maxside= argc>3?atof(argv[3]):20.0;
  int elo= argc>4?atoi(argv[4]):0, ehi= argc>5?atoi(argv[5]):k-1;
  u128 X; { long double t=powl(2.0L,(long double)lx); X=(u128)t; }
  if(argv[2][0]=='n'){ X=0; for(const char*c=argv[2]+1;*c;c++) X=X*10+(u128)(*c-'0'); lx=log2((double)X); } /* exact decimal bound: nk2 k n<decimal> */
  for(int a=2;a<=k;a++){int ok=1; for(int b=2;b*b<=a;b++) if(a%b==0){ok=0;break;} if(ok){P[np]=a; int A=0; long long t=a; while(t<=k){A++; t*=a;} Mp[np]=(A>=2)?2*A+1:2; u64 q=1; for(int j=0;j<Mp[np];j++) q*=a; Q[np]=q; np++;}}
  for(int j=0;j<np;j++) classify(j);
  fprintf(stderr,"k=%d classified %d primes\n",k,np);
  u128 best=0; int beste=-1; long long nsol=0; double tot_hits=0;
  char *mark=malloc(1<<24);
  for(int e=elo;e<=ehi;e++){
    clock_t t0=clock();
    int dead=0; u64 qsel[MAXP]; int csel[MAXP]; double gain[MAXP], cost[MAXP]; int ord[MAXP];
    for(int j=0;j<np && !dead;j++){
      /* full count */
      long long cf=0; for(u64 x=0;x<Q[j];x++){int s=ST[j][x]; if(s==-1||s==e) cf++;}
      if(cf==0){dead=1;break;}
      /* choose divisor q=p^t maximizing gain - 0.7*cost */
      double bestsc=-1e9; u64 bq=1; int bc=1; u64 q=1;
      for(int t=1;t<=Mp[j];t++){ q*=P[j]; if(q>(1u<<24)) break; memset(mark,0,q); long long c=0;
        for(u64 x=0;x<Q[j];x++){int s=ST[j][x]; if(s==-1||s==e){ u64 r=x%q; if(!mark[r]){mark[r]=1;c++;} }}
        double g=log2((double)q/c), co=log2((double)c), sc=g-0.7*co; if(sc>bestsc+1e-9){bestsc=sc;bq=q;bc=(int)c;} }
      qsel[j]=bq; csel[j]=bc; gain[j]=log2((double)bq/bc); cost[j]=log2((double)bc); ord[j]=j;
    }
    if(dead) continue;
    /* sort by gain/cost ratio (cost 0 first, larger gain first) */
    for(int a=0;a<np;a++) for(int b=a+1;b<np;b++){ int x=ord[a],y=ord[b];
      double rx= cost[x]<1e-9? 1e9+gain[x] : gain[x]/cost[x]; double ry= cost[y]<1e-9? 1e9+gain[y] : gain[y]/cost[y];
      if(ry>rx){ord[a]=y;ord[b]=x;} }
    int inG[MAXP]={0}; double lM=0,lU=0,lV=0,lG=0; int g1[MAXP],g2[MAXP],n1=0,n2=0;
    for(int a=0;a<np;a++){ int j=ord[a]; double lq=log2((double)qsel[j]), lc=cost[j];
      if(gain[j]<0.05) continue;
      if(lM+lq>124.0) continue;
      if(lU<=lV){ if(lU+lc<=maxside){g1[n1++]=j;lU+=lc;} else if(lV+lc<=maxside){g2[n2++]=j;lV+=lc;} else continue; }
      else { if(lV+lc<=maxside){g2[n2++]=j;lV+=lc;} else if(lU+lc<=maxside){g1[n1++]=j;lU+=lc;} else continue; }
      inG[j]=1; lM+=lq; lG+=gain[j]; }
    u128 M=1; for(int j=0;j<np;j++) if(inG[j]) M*=qsel[j];
    /* order of remaining primes for filter: by full density */
    int rest[MAXP], nrest=0; for(int a=0;a<np;a++) rest[nrest++]=ord[a];
    u128 *U=NULL,*V=NULL; long long nu=0,nv=0;
    for(int side=0;side<2;side++){
      int *g= side?g2:g1; int ng= side?n2:n1; long long sz=1; for(int a=0;a<ng;a++) sz*=csel[g[a]];
      u128 *L=malloc(sizeof(u128)*(sz>0?sz:1)); long long ln=1; L[0]=0;
      for(int a=0;a<ng;a++){ int j=g[a]; u64 q=qsel[j]; u128 Mq=M/q; u64 inv=inv_mod((u64)(Mq%q),q); u128 E=Mq*(u128)inv;
        u128 *T=malloc(sizeof(u128)*csel[j]); int tc=0; memset(mark,0,q);
        for(u64 x=0;x<Q[j];x++){int s=ST[j][x]; if(s==-1||s==e){ u64 r=x%q; if(!mark[r]){mark[r]=1; T[tc++]=mulmod(E,(u128)r,M);} }}
        if(tc!=csel[j]){fprintf(stderr,"count mismatch\n");exit(6);} 
        for(long long l=ln-1;l>=0;l--){ u128 base=L[l]; for(int t=tc-1;t>=0;t--){ u128 s=base+T[t]; if(s>=M) s-=M; L[l*tc+t]=s; } }
        ln*=tc; free(T); }
      if(side){V=L;nv=ln;} else {U=L;nu=ln;}
    }
    qsort(V,nv,sizeof(u128),cmpu);
    u128 L0=2*(u128)k; long long hits=0, esol=0;
    for(long long a=0;a<nu;a++){ u128 u=U[a];
      /* n = u+v mod M, plus t*M, for n in [L0,X] */
      for(u128 base=0; base<=X; base+=M){
        /* need n = base + ((u+v) mod M) in [L0, X] */
        u128 lo = (base>=L0)?0:(L0-base); u128 hi = X-base; if(hi>M-1) hi=M-1; if(lo>hi) { if(M> X) break; else continue; }
        /* s=(u+v) mod M in [lo,hi]  <=> v in [lo-u, hi-u] mod M */
        u128 a1=(lo+M-u)%M, b1=(hi+M-u)%M; u128 R[2][2]; int nr;
        if(a1<=b1){R[0][0]=a1;R[0][1]=b1;nr=1;} else {R[0][0]=a1;R[0][1]=M-1;R[1][0]=0;R[1][1]=b1;nr=2;}
        for(int r=0;r<nr;r++){ long long Lb=0,Rb=nv; while(Lb<Rb){long long mid=(Lb+Rb)/2; if(V[mid]<R[r][0]) Lb=mid+1; else Rb=mid;}
          for(long long b=Lb;b<nv && V[b]<=R[r][1];b++){ u128 s=u+V[b]; if(s>=M) s-=M; u128 n=base+s; hits++;
            int ok=1, any=0; for(int c=0;c<nrest && ok;c++){ int j=rest[c]; int st=ST[j][(u64)(n%Q[j])]; if(st==e) any=1; else if(st!=-1) ok=0; }
            if(!ok) continue;
            int f=-1; int nf=verify(n,k,&f); char buf[64]; pr128(n,buf);
            if(nf==1 && f==e && any){ nsol++; esol++; printf("SOL k=%d n=%s e=%d\n",k,buf,e); fflush(stdout); if(beste<0||n<best){best=n;beste=e;} }
            else { printf("WARN k=%d n=%s e=%d nf=%d f=%d any=%d\n",k,buf,e,nf,f,any); fflush(stdout);} } }
        if(M> X) break;
      } }
    free(U); free(V); tot_hits+=hits;
    fprintf(stderr,"e=%d log2M=%.1f gain=%.1f lists=%.1f+%.1f hits=%lld sols=%lld t=%.2fs\n",e,lM,lG,lU,lV,hits,esol,(double)(clock()-t0)/CLOCKS_PER_SEC);
  }
  char buf[64]; if(beste>=0){ pr128(best,buf); printf("MIN k=%d n=%s e=%d (X=2^%.3f, e in [%d,%d]) sols=%lld hits=%.0f\n",k,buf,beste,lx,elo,ehi,nsol,tot_hits);} else printf("NONE k=%d below 2^%.3f (e in [%d,%d]) hits=%.0f\n",k,lx,elo,ehi,tot_hits);
  return 0;
}
