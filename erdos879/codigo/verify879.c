// Independent verifier for an Erdos-879 certificate (primal set + dual prices). Usage: verify879 cert.txt
// Checks: (P) the primal set is pairwise coprime, all elements <= N, and computes its sum S.
//         (D) prices u_p >= 0 on primes p <= N with sum_{p|m} u_p >= m for EVERY 2 <= m <= N (segmented sieve), D = 1 + sum u_p.
//         S == D  ==>  G(N) = S.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long i64; typedef unsigned long long u64; typedef __int128 i128;
static i64 N,R; static int ns; static int *sp; static i64 *us; static int nb; static i64 *bq,*bv; static int np_; static int *pp,*pa; static i64 *pq;
static i64 beta(i64 q){ int lo=0,hi=nb-1; while(lo<=hi){int m=(lo+hi)/2; if(bq[m]==q)return bv[m]; if(bq[m]<q)lo=m+1; else hi=m-1;} return 0; }
static int isprime(i64 n){ if(n<2)return 0; for(i64 d=2;d*d<=n;d++) if(n%d==0)return 0; return 1; }
static int cmpi(const void*a,const void*b){i64 x=*(i64*)a,y=*(i64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char tag[32]; i64 gainfile;
  if(fscanf(f,"%s %lld",tag,&N)!=2) return 2; if(fscanf(f,"%s %lld",tag,&gainfile)!=2) return 2;
  if(fscanf(f,"%s %d",tag,&ns)!=2) return 2; sp=malloc(ns*sizeof(int)); us=malloc(ns*sizeof(i64)); for(int i=0;i<ns;i++) if(fscanf(f,"%d %lld",&sp[i],&us[i])!=2) return 2;
  if(fscanf(f,"%s %d",tag,&nb)!=2) return 2; bq=malloc((nb+1)*sizeof(i64)); bv=malloc((nb+1)*sizeof(i64)); for(int i=0;i<nb;i++) if(fscanf(f,"%lld %lld",&bq[i],&bv[i])!=2) return 2;
  if(fscanf(f,"%s %d",tag,&np_)!=2) return 2; pp=malloc((np_+1)*sizeof(int)); pa=malloc((np_+1)*sizeof(int)); pq=malloc((np_+1)*sizeof(i64)); for(int i=0;i<np_;i++) if(fscanf(f,"%d %d %lld",&pp[i],&pa[i],&pq[i])!=3) return 2;
  fclose(f);
  R=1; while((R+1)*(R+1)<=N) R++;
  // small primes list must be exactly the primes <= R (own sieve)
  char *cs=calloc(R+2,1); int cnt=0; for(i64 i=2;i<=R;i++){ if(!cs[i]){ if(cnt>=ns||sp[cnt]!=i){printf("FAIL small prime list\n");return 1;} cnt++; for(i64 j=i*i;j<=R;j+=i)cs[j]=1; } }
  if(cnt!=ns){printf("FAIL small prime count\n");return 1;}
  for(int i=0;i<ns;i++) if(us[i]<0){printf("FAIL negative price\n");return 1;}
  for(int i=0;i<nb;i++){ if(bv[i]<0||bq[i]<=R||bq[i]>N||!isprime(bq[i])||(i>0&&bq[i]<=bq[i-1])){printf("FAIL beta list\n");return 1;} }
  // primal: pairs (p,a,q): element p^a*q <= N, p small prime, q prime > R, all p distinct, all q distinct
  char *usedp=calloc(R+2,1); i64 *qsrt=malloc((np_+1)*sizeof(i64)); i128 pairsum=0, removed=0;
  i64 *basep=malloc(ns*sizeof(i64)); i128 basesum=0; for(int i=0;i<ns;i++){ i64 p=sp[i],b=p; while(b<=N/p)b*=p; basep[i]=b; basesum+=b; }
  for(int i=0;i<np_;i++){ i64 p=pp[i],q=pq[i]; if(p<2||p>R||cs[p]||usedp[p]){printf("FAIL pair p\n");return 1;} usedp[p]=1;
    if(q<=R||q>N||!isprime(q)){printf("FAIL pair q\n");return 1;} i128 e=q; for(int t=0;t<pa[i];t++){ e*=p; if(e>N){printf("FAIL pair size\n");return 1;} } if(pa[i]<1){printf("FAIL a\n");return 1;}
    pairsum+=e; removed+=q; i64 b=p; while(b<=N/p)b*=p; removed+=b; qsrt[i]=q; }
  qsort(qsrt,np_,sizeof(i64),cmpi); for(int i=1;i<np_;i++) if(qsrt[i]==qsrt[i-1]){printf("FAIL repeated q\n");return 1;}
  // sieve over m in [2,N]
  const i64 SEG=1<<16; i64 *su=malloc(SEG*sizeof(i64)); u64 *pr=malloc(SEG*sizeof(u64)); unsigned char *cn=malloc(SEG);
  i128 largesum=0, betasum=0; i64 nlarge=0; i64 minslack3=-1, minslack2s=-1; i64 viol=0;
  i64 LO=2,HI=N; if(argc==4){ LO=atoll(argv[2]); HI=atoll(argv[3]); if(LO<2)LO=2; if(HI>N)HI=N; }
  for(i64 lo=LO;lo<=HI;lo+=SEG){ i64 hi=lo+SEG-1; if(hi>HI)hi=HI; i64 W=hi-lo+1;
    for(i64 i=0;i<W;i++){su[i]=0;pr[i]=1;cn[i]=0;}
    for(int t=0;t<ns;t++){ i64 p=sp[t]; if(p>hi)break; i64 u=us[t];
      for(i64 x=((lo+p-1)/p)*p;x<=hi;x+=p){ su[x-lo]+=u; pr[x-lo]*=p; cn[x-lo]++; }
      for(i64 pw=p*p; pw<=hi; pw*=p){ for(i64 x=((lo+pw-1)/pw)*pw;x<=hi;x+=pw) pr[x-lo]*=p; if(pw>hi/p)break; } }
    for(i64 i=0;i<W;i++){ i64 m=lo+i; int om=cn[i]; i64 cof=m/(i64)pr[i]; i64 sl;
      if(cof>1){ om++; if(cn[i]==0){ largesum+=cof; nlarge++; continue; }   /* m is a prime > R: constraint u_m = m + beta >= m holds */
        sl=su[i]+cof-m;                  /* lower bound for the slack, using u_q >= q */
        if(sl<0) sl+=beta(cof); }        /* exact slack only when needed */
      else sl=su[i]-m;
      if(sl<0){ viol++; if(viol<5) printf("VIOLATION m=%lld slack=%lld\n",m,sl); continue; }
      if(om>=3){ if(minslack3<0||sl<minslack3)minslack3=sl; }
      if(cn[i]>=2){ if(minslack2s<0||sl<minslack2s)minslack2s=sl; }
    } }
  for(int i=0;i<nb;i++) betasum+=bv[i];
  // every beta prime must have been seen as a large prime: guaranteed by isprime check above.
  if(argc==4){ printf("PARTIAL N=%lld lo=%lld hi=%lld large_prime_sum=%lld%09lld large_prime_count=%lld violations=%lld min_slack_omega3>=%lld min_slack_two_small>=%lld\n",N,LO,HI,(i64)(largesum/1000000000),(i64)(largesum%1000000000),nlarge,viol,minslack3,minslack2s); return viol?1:0; }
  i128 usum=0; for(int i=0;i<ns;i++)usum+=us[i];
  i128 D=1+usum+largesum+betasum; i128 S=1+basesum+largesum-removed+pairsum;
  printf("N=%lld primes_small=%d primes_large=%lld pairs=%d\n",N,ns,nlarge,np_);
  printf("primal_sum=%lld%09lld\n",(i64)(S/1000000000),(i64)(S%1000000000));
  printf("dual_bound=%lld%09lld\n",(i64)(D/1000000000),(i64)(D%1000000000));
  printf("violations=%lld min_slack_omega3>=%lld min_slack_two_small>=%lld\n",viol,minslack3,minslack2s);
  // H(N) = sum_{p<N} p + N*pi(sqrt N)
  { i128 sums=0; for(int i=0;i<ns;i++)sums+=sp[i]; i128 Hn=sums+largesum+(i128)N*ns; if(isprime(N)) Hn-=N; i128 df=Hn-S; printf("H=%lld%09lld H-G=%lld\n",(i64)(Hn/1000000000),(i64)(Hn%1000000000),(i64)df); }
  if(viol==0&&S==D){ printf("CERTIFIED G(%lld)=%lld%09lld\n",N,(i64)(S/1000000000),(i64)(S%1000000000)); return 0; }
  printf("NOT CERTIFIED\n"); return 1; }
