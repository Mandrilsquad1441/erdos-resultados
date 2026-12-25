/* g3c.c -- independent program for g_3(n) (OEIS A400981), driven by BASE 3.
   g_3(n) = max{ a+b+c-n : a,b,c >= 1, a!b!c! divides n! }.

   Same criterion as the write-up (Lemma 1): with t >= 1, S = n+t and
   Q = (n+1)(n+2)...(n+t), a!b!c! | n!  <=>  v_p(a!)+v_p(b!)+v_p(c!) <= v_p(n!)
   for every prime p dividing Q.

   Search for a triple a>=b>=c>=1 with a+b+c = S:
   - most-significant-digit-first DP in base 3, carries tracked digit by digit;
     the number of base-3 carries equals v_3(S!/(a!b!c!)) (Kummer) and must be
     >= v_3(Q); an exact table gives the most carries still obtainable below;
   - pruning by base 2: on the current 3-adic block of each variable we use the
     maximum binary digit sum over that block (precomputed), and require
     max s2(a)+max s2(b)+max s2(c) - s2(S) >= v_2(Q);
   - leaves: Legendre's formula sum floor(m/p^k) for p = 2, 3 and every prime
     dividing Q (primes found by trial division).
   For every n, a witness is searched afresh from level max(2, g(n-1)-1).
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
typedef long long ll;

static int D; static int dig[32]; static ll pw3[32];
static int F3[32][3];       /* F3[i][c]: max carries into digits 1..i-1, given carry c into digit i */
static int e2need, e3need, s2S;
static uint8_t *P2[32]; static ll P2len[32];
static ll Nn, Sv; static int nq; static ll q[600];
static ll wx, wy, wz; static ll nleaf;

static ll leg(ll m, ll p){ ll e=0; while(m){ m/=p; e+=m; } return e; }

static int leafok(ll a, ll b, ll c){
  nleaf++;
  if(c<1) return 0;
  if(leg(a,2)+leg(b,2)+leg(c,2) > leg(Nn,2)) return 0;
  if(leg(a,3)+leg(b,3)+leg(c,3) > leg(Nn,3)) return 0;
  for(int k=0;k<nq;k++){ ll p=q[k]; if(leg(a,p)+leg(b,p)+leg(c,p) > leg(Nn,p)) return 0; }
  wx=a; wy=b; wz=c; return 1;
}

static int dfs(int i, int co, int acc, int eqab, int eqbc, ll A, ll B, ll C){
  int si=dig[i];
  for(int x=2;x>=0;x--) for(int y=2;y>=0;y--) for(int z=2;z>=0;z--){
    if(eqab && x<y) continue;
    if(eqbc && y<z) continue;
    int ci = si + 3*co - (x+y+z);
    if(ci<0 || ci>2) continue;
    if(i==0){ if(ci) continue; }
    else { if(F3[i][ci]<0) continue; if(acc+ci+F3[i][ci] < e3need) continue; }
    ll A2=A+x*pw3[i], B2=B+y*pw3[i], C2=C+z*pw3[i];
    if(i==0){
      if(acc < e3need) continue;
      if(leafok(A2,B2,C2)) return 1;
      continue;
    }
    if(e2need>0){
      int u = P2[i][A2/pw3[i]] + P2[i][B2/pw3[i]] + P2[i][C2/pw3[i]] - s2S;
      if(u < e2need) continue;
    }
    if(dfs(i-1, ci, acc+ci, eqab && x==y, eqbc && y==z, A2, B2, C2)) return 1;
  }
  return 0;
}

static int addq(ll p){ for(int k=0;k<nq;k++) if(q[k]==p) return 0; q[nq++]=p; return 1; }

static int feasible(ll n, int t){
  Nn=n; Sv=n+t; nq=0; e2need=0; e3need=0;
  for(int i=1;i<=t;i++){
    ll m=n+i;
    while(m%2==0){ m/=2; e2need++; }
    while(m%3==0){ m/=3; e3need++; }
    for(ll d=5; d*d<=m; d+=2) if(m%d==0){ addq(d); while(m%d==0) m/=d; }
    if(m>1) addq(m);
  }
  s2S=__builtin_popcountll(Sv);
  D=0; { ll v=Sv; while(v){ dig[D++]=v%3; v/=3; } }
  for(int c=0;c<3;c++) F3[1][c] = (dig[0]+3*c <= 6) ? 0 : -1000;
  for(int j=1;j<D;j++) for(int c=0;c<3;c++){
    int best=-1000;
    for(int cp=0;cp<3;cp++){ int w=dig[j]+3*c-cp; if(w<0||w>6) continue; if(F3[j][cp]<0) continue; if(cp+F3[j][cp]>best) best=cp+F3[j][cp]; }
    F3[j+1][c]=best;
  }
  return dfs(D-1, 0, 0, 1, 1, 0, 0, 0);
}

int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"usage: g3c N [out]\n"); return 1; }
  ll N=atoll(argv[1]); FILE*out=argc>2?fopen(argv[2],"w"):stdout;
  ll MAXV = N + 200;
  pw3[0]=1; for(int i=1;i<32;i++) pw3[i]=pw3[i-1]*3;
  /* P2[i][k] = max popcount on [k*3^i, (k+1)*3^i - 1] */
  int top=0; while(pw3[top] <= MAXV) top++;
  P2len[0]=MAXV+1; P2[0]=malloc(P2len[0]); for(ll k=0;k<P2len[0];k++) P2[0][k]=__builtin_popcountll(k);
  for(int i=1;i<=top;i++){
    P2len[i]=P2len[i-1]/3+1; P2[i]=calloc(P2len[i],1);
    for(ll k=0;k<P2len[i];k++){ int b=0; for(int r=0;r<3;r++){ ll kk=3*k+r; if(kk<P2len[i-1] && P2[i-1][kk]>b) b=P2[i-1][kk]; } P2[i][k]=b; }
  }
  /* note: blocks that extend beyond MAXV are only partially covered; values
     a,b,c never exceed S <= MAXV, so the max over the covered part is enough. */
  fprintf(out,"0 3 1 1 1\n");
  int prev=3; ll sum=3; clock_t t0=clock();
  for(ll n=1;n<=N;n++){
    int t=prev-1; if(t<2) t=2;
    if(!feasible(n,t)){ fprintf(stderr,"ERROR: level %d infeasible at n=%lld\n",t,n); return 2; }
    ll a=wx,b=wy,c=wz;
    while(feasible(n,t+1)){ t++; a=wx; b=wy; c=wz; }
    fprintf(out,"%lld %d %lld %lld %lld\n",n,t,a,b,c);
    prev=t; sum+=t;
    if(n%20000==0){ fprintf(stderr,"n=%lld sum=%lld leaves=%lld time=%.1fs\n",n,sum,nleaf,(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(out); }
  }
  fprintf(stderr,"done N=%lld sum=%lld leaves=%lld time=%.1fs\n",N,sum,nleaf,(double)(clock()-t0)/CLOCKS_PER_SEC);
  if(out!=stdout) fclose(out);
  return 0;
}
