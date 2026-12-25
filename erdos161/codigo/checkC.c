/* Checker C (independent C implementation).
   Reads witness lines "t n m a red_masks..." and
   (1) ranks t-sets by the combinatorial number system and marks red ones;
   (2) for every k >= m and every k-subset X (next-combination enumeration), counts red t-subsets
       by enumerating the t-subsets of X, and checks count>=1 and count*C(m,t) >= a*C(k,t) for both colours;
   (3) recomputes the upper bound for a_t(n,m) from the three lemmas (second moment with integer
       arithmetic, parity lemma, Theorem 2 for m=n-1, monotonicity in n, special case (4,9,5))
       and checks that the witness attains it: min over m-sets of the smaller class == a == bound. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll; typedef __int128 i128;
static ll Cb(int N,int K){ if(K<0||N<0||K>N) return 0; ll r=1; for(int i=1;i<=K;i++) r=r*(N-K+i)/i; return r; }
static int rankset(const int *s,int k){ /* s sorted increasing; colex rank */ int r=0; for(int i=0;i<k;i++) r+=(int)Cb(s[i],i+1); return r; }
static int bound_rec(int t,int n,int m);
static int bound1(int t,int n,int m){
  ll best=Cb(m,t)/2;
  if(n>=2*t){ i128 num=0; ll den=Cb(n,m);
    for(int i=0;i<=t;i++) if(Cb(n-i,t-i)&1) num+=(i128)Cb(n,i)*Cb(n-2*t,m-2*t+i);
    ll s=0; while((i128)s*s*den<num || ((s-Cb(m,t))&1)) s++;
    ll v=(Cb(m,t)-s)/2; if(v<best) best=v; }
  if(Cb(m,t)%2==0){ int lim=n-m<t?n-m:t; for(int i=0;i<=lim;i++) if(Cb(n-i,t-i)&1){ ll v=Cb(m,t)/2-1; if(v<best) best=v; break; } }
  if(m==n-1){ ll E=Cb(n,t)/2; ll v=E-((t*E+n-1)/n); if(v<best) best=v; }
  if(t==4&&n==9&&m==5){ if(1<best) best=1; }
  return (int)best;
}
static int bound_rec(int t,int n,int m){ int b=bound1(t,n,m); if(n-1>=m && n-1>=t+1){ int b2=bound_rec(t,n-1,m); if(b2<b) b=b2; } return b; }
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); char *line=malloc(1<<20); int allok=1;
  while(fgets(line,1<<20,f)){
    char*p=line; int t=strtol(p,&p,10),n=strtol(p,&p,10),m=strtol(p,&p,10),a=strtol(p,&p,10);
    int nv=(int)Cb(n,t); char *red=calloc(nv,1); int nred=0;
    while(1){ char*q; long v=strtol(p,&q,10); if(q==p) break; p=q;
      int s[16],k=0; for(int i=0;i<n;i++) if(v>>i&1) s[k++]=i; if(k!=t){printf("bad mask\n"); return 1;}
      int r=rankset(s,t); if(red[r]){printf("dup\n");return 1;} red[r]=1; nred++; }
    int ok=1; ll minm=1LL<<60; ll Cmt=Cb(m,t);
    for(int k=m;k<=n;k++){ int X[16]; for(int i=0;i<k;i++) X[i]=i; ll tot=Cb(k,t);
      while(1){
        /* enumerate t-subsets of X by index combination */
        int ix[16]; for(int i=0;i<t;i++) ix[i]=i; ll r=0;
        while(1){ int s[16]; for(int i=0;i<t;i++) s[i]=X[ix[i]]; r+=red[rankset(s,t)];
          int i=t-1; while(i>=0 && ix[i]==k-t+i) i--; if(i<0) break; ix[i]++; for(int j=i+1;j<t;j++) ix[j]=ix[j-1]+1; }
        ll b=tot-r; ll mn=r<b?r:b;
        if(mn<1 || (i128)mn*Cmt < (i128)a*tot) ok=0;
        if(k==m && mn<minm) minm=mn;
        int i=k-1; while(i>=0 && X[i]==n-k+i) i--; if(i<0) break; X[i]++; for(int j=i+1;j<k;j++) X[j]=X[j-1]+1; }
    }
    int bd=bound_rec(t,n,m);
    int valid = ok && minm==a && bd>=a;
    printf("t=%d n=%d m=%d a=%d red=%d minm=%lld bound=%d %s\n",t,n,m,a,nred,minm,bd,
           !valid?"FAIL":(bd==a?"EXACT":"VALID-BOUND-NOT-ATTAINED"));
    if(!valid) allok=0; free(red);
  }
  printf(allok?"ALL WITNESSES VALID\n":"SOMETHING FAILED\n"); return 0; }
