/* verify_witness.c -- checks every line "n g a b c" of a g_3 table:
   a+b+c = n+g, a>=b>=c>=1 and a! b! c! | n!.
   Divisibility is checked prime by prime with Legendre's formula:
   - every prime p with p*p <= n+g directly;
   - a prime p with p*p > n+g has v_p(x!) = floor(x/p) for x <= n+g, and
     floor(a/p)+floor(b/p)+floor(c/p) <= floor((n+g)/p); this exceeds
     floor(n/p) = v_p(n!) only if some multiple of p lies in (n, n+g].
     Those primes are found by factoring n+1,...,n+g and checked directly.
   Also checks the lower bound g(n) >= g(n-1)-1 and g(n) >= 2 (n>=1). */
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static ll leg(ll m, ll p){ ll e=0; while(m){ m/=p; e+=m; } return e; }
static int ok_p(ll n, ll a, ll b, ll c, ll p){ return leg(a,p)+leg(b,p)+leg(c,p) <= leg(n,p); }
int main(int argc, char **argv){
  FILE *f = fopen(argv[1],"r"); if(!f){ perror("open"); return 1; }
  int LIM=2000; char *comp=calloc(LIM+1,1); int *pr=malloc(sizeof(int)*LIM), np=0;
  for(int i=2;i<=LIM;i++){ if(!comp[i]){ pr[np++]=i; for(int j=2*i;j<=LIM;j+=i) comp[j]=1; } }
  ll n,g,a,b,c, prevn=-1, prevg=0, lines=0, bad=0;
  while(fscanf(f,"%lld %lld %lld %lld %lld",&n,&g,&a,&b,&c)==5){
    lines++;
    int okl=1;
    if(n!=prevn+1) okl=0;
    if(a+b+c!=n+g) okl=0;
    if(!(a>=b && b>=c && c>=1)) okl=0;
    if(n>=1 && g<2) okl=0;
    if(n>=1 && g<prevg-1) okl=0;
    ll S=n+g;
    for(int k=0;k<np && okl;k++){ ll p=pr[k]; if(p*p>S) break; if(!ok_p(n,a,b,c,p)) okl=0; }
    if((ll)pr[np-1]*pr[np-1] < S){ fprintf(stderr,"prime table too small\n"); return 2; }
    for(ll m=n+1; m<=S && okl; m++){
      ll x=m;
      for(ll d=2; d*d<=x; d++) if(x%d==0){ while(x%d==0) x/=d; if(d*d>S && !ok_p(n,a,b,c,d)) okl=0; }
      if(x>1 && x*x>S && !ok_p(n,a,b,c,x)) okl=0;
    }
    if(!okl){ bad++; if(bad<10) fprintf(stderr,"BAD line n=%lld g=%lld %lld %lld %lld\n",n,g,a,b,c); }
    prevn=n; prevg=g;
  }
  printf("lines=%lld bad=%lld last_n=%lld\n",lines,bad,prevn);
  return bad?3:0;
}
