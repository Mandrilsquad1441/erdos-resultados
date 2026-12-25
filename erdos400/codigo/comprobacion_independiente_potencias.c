/* Second version of my own #400 check: same witness check; the search goes from the top bit down, with the carry each
   position must receive from below, and imposes a>=b>=c (removes the 6 permutations). Mode: argv[3] = "full" or "w" (witnesses only). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
#define MAXV 2
static int spf[MAXV];
static ll sp(ll m){ if(m%2==0) return 2; for(ll d=3;d*d<=m;d+=2) if(m%d==0) return d; return m; }
static ll vfact(ll m,ll p){ll s=0;while(m){m/=p;s+=m;}return s;}
static ll n,M; static int T,L; static ll pr[400]; static int np; static ll need2; static long leaves; static ll vn[400];
static int checkodd(ll a,ll b,ll c){ for(int i=0;i<np;i++){ll p=pr[i]; if(p==2)continue; if(vfact(a,p)+vfact(b,p)+vfact(c,p)>vn[i])return 0;} return 1;}
/* at position i we must produce carry-out co; choose bits and carry-in ci with x+y+z+ci = bit + 2*co; ci is carry-out of i-1 */
static int dfs(int i,int co,ll a,ll b,ll c,ll car,int tab,int tbc){
  if(i<0){ if(co)return 0; if(c<1)return 0; if(car<need2)return 0; leaves++; return checkodd(a,b,c);}
  int bit=(M>>i)&1; int tot=bit+2*co;
  for(int ci=0;ci<=2;ci++){ if(i==0&&ci)break; if(i==1&&ci>1)break;
    int k=tot-ci; if(k<0||k>3)continue;
    ll rem = (i>=2)? 2LL*(i-1)-1 : 0; /* max further carries: positions 0..i-2 */
    if(car+ci+rem<need2)continue;
    for(int x=0;x<8;x++){int xa=x&1,xb=(x>>1)&1,xc=(x>>2)&1; if(xa+xb+xc!=k)continue; if(tab&&xb>xa)continue; if(tbc&&xc>xb)continue;
      if(dfs(i-1,ci,a|((ll)xa<<i),b|((ll)xb<<i),c|((ll)xc<<i),car+ci,tab&&xa==xb,tbc&&xb==xc))return 1;}
  }
  return 0;}
static int feasible(ll nn,int TT){ n=nn;T=TT;M=n+T;L=0;while((M>>L)>0)L++; np=0;
  for(ll j=n+1;j<=n+T;j++){ll m=j;while(m>1){ll p=sp(m);int seen=0;for(int i=0;i<np;i++)if(pr[i]==p)seen=1;if(!seen){vn[np]=vfact(n,p);pr[np++]=p;}while(m%p==0)m/=p;}}
  need2=vfact(M,2)-vfact(n,2); return dfs(L-1,0,0,0,0,0,1,1);}
int main(int argc,char**argv){ 
  ll lo=atoll(argv[1]),hi=atoll(argv[2]); int full=strcmp(argv[3],"w"); ll nn,g,a,b,c; long bad_w=0,bad_up=0,bad_pos=0,cnt=0; ll sum=0;
  while(scanf("%lld %lld %lld %lld %lld",&nn,&g,&a,&b,&c)==5){ if(nn<lo||nn>hi)continue; cnt++; sum+=g;
    int ok=(a>=1&&b>=1&&c>=1&&a+b+c==nn+g);
    if(ok){ for(ll j=nn+1;j<=nn+g&&ok;j++){ll m=j;while(m>1&&ok){ll p=sp(m); if(vfact(a,p)+vfact(b,p)+vfact(c,p)>vfact(nn,p))ok=0; while(m%p==0)m/=p;}} }
    if(!ok){bad_w++; if(bad_w<5)fprintf(stderr,"BAD WITNESS %lld\n",nn);}
    if(full&&nn>=1){ if(!feasible(nn,(int)g)){bad_pos++; if(bad_pos<5)fprintf(stderr,"T=g not found n=%lld\n",nn);}
               if(feasible(nn,(int)g+1)){bad_up++; if(bad_up<5)fprintf(stderr,"T=g+1 FEASIBLE n=%lld\n",nn);} }
  }
  printf("range [%lld,%lld] %s: lines %ld, sum g %lld, bad witnesses %ld, search misses at T=g %ld, T=g+1 feasible %ld, leaves %ld\n",lo,hi,full?"full":"witness-only",cnt,sum,bad_w,bad_pos,bad_up,leaves);}
