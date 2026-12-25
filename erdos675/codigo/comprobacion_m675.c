/* Independent check for Erdos #675 (squarefree translates), written by the coordinator.
   Usage: m675 a V    -- list every t with 1 <= t <= V that is NOT refuted on the window [1,a].
   A t is valid on [1,a] iff for all j in [1,a]: sqf(j) == sqf(j+t).
   Search: t mod p^2 must lie in A_p = { r : every j in [1,a] with j == -r (mod p^2) is non-squarefree }
   (necessary: otherwise a squarefree j has p^2 | j+t). Residue tree over primes p (increasing) until the
   modulus exceeds V, then each single t is filtered with more primes q (type-a witness: squarefree j with
   q^2 | j+t) and finally a type-b witness is sought: a non-squarefree j with j+t proven squarefree
   (trial division + deterministic Miller-Rabin on the cofactor). Unrefuted t are printed. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static int A; static u128 V; static char sqf[4096];
static int pr[700000], np;
static int dfsP[64], ndfs; static int *adm[64]; static int nadm[64];
static long long enumer=0, refA=0, refB=0, unref=0, unknown=0;
static void p128(u128 x){ char b[50]; int i=49; b[i]=0; if(!x){putchar('0');return;} while(x){ b[--i]='0'+(int)(x%10); x/=10;} fputs(b+i,stdout); }
static u128 mulmod(u128 a,u128 b,u128 n){ /* n < 2^70 */
  u128 bh=b>>32, bl=b&0xffffffffULL; u128 r=(a*bh)%n; r=((r<<32)+a*bl)%n; return r; }
static u128 powmod(u128 a,u128 e,u128 n){ u128 r=1; a%=n; while(e){ if(e&1) r=mulmod(r,a,n); a=mulmod(a,a,n); e>>=1;} return r; }
static int isprime(u128 n){ if(n<2) return 0; static const int B[]={2,3,5,7,11,13,17,19,23,29,31,37,41};
  for(int i=0;i<13;i++){ if(n==(u128)B[i]) return 1; if(n%B[i]==0) return 0; }
  u128 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(int i=0;i<13;i++){ u128 x=powmod(B[i],d,n); if(x==1||x==n-1) continue; int ok=0;
    for(int k=1;k<s;k++){ x=mulmod(x,x,n); if(x==n-1){ok=1;break;} } if(!ok) return 0; }
  return 1; }
static int issquare(u128 n){ u128 r=0; u128 lo=0, hi=((u128)1)<<36; while(lo<=hi){ u128 m=(lo+hi)/2; u128 mm=m*m; if(mm==n) return 1; if(mm<n) lo=m+1; else hi=m-1; } (void)r; return 0; }
/* 0 = proven squarefree, 1 = proven not squarefree, 2 = unknown */
static int sqfstat(u128 n){
  for(int i=0;i<np && pr[i]<=1000;i++){ u64 p=pr[i]; if(n%p==0){ n/=p; if(n%p==0) return 1; } }
  if(n==1) return 0; if(n<(u128)1000*1000) return 0; if(isprime(n)) return 0; if(issquare(n)) return 1; return 2; }
static int qstart; /* index in pr of the first prime after the tree primes */
static void leaf(u128 t){
  enumer++;
  for(int i=qstart;i<np;i++){ u64 q=pr[i], q2=q*q; u64 r=(u64)(t%q2); u64 j0= r? q2-r : q2;
    for(u64 j=j0;j<=(u64)A;j+=q2) if(sqf[j]){ refA++; return; } }
  for(int j=1;j<=A;j++) if(!sqf[j]){ int s=sqfstat(t+(u128)j); if(s==0){ refB++; return; } }
  /* not refuted: report, with how many non-squarefree j were proven hit / unknown, and the squarefree j status */
  int hit=0, unk=0; for(int j=1;j<=A;j++) if(!sqf[j]){ int s=sqfstat(t+(u128)j); if(s==1) hit++; else unk++; }
  int bad=0, unkq=0; for(int j=1;j<=A;j++) if(sqf[j]){ int s=sqfstat(t+(u128)j); if(s==1) bad++; else if(s==2) unkq++; }
  if(bad){ refA++; return; }
  if(unk) unknown++; else unref++;
  printf("UNREFUTED t="); p128(t); printf("  nonsqf j: hit=%d unknown=%d ; sqf j: unknown=%d\n",hit,unk,unkq); fflush(stdout); }
static void dfs(int k,u128 t0,u128 M){
  if(M>V || k==ndfs){
    if(M>V){ if(t0>=1 && t0<=V) leaf(t0); return; }
    for(u128 t=t0; t<=V; t+=M) if(t>=1) leaf(t);
    return; }
  u64 p=dfsP[k], p2=p*p; u64 m=(u64)(M%p2), inv=0;
  /* inverse of M mod p2 by extended Euclid */
  { long long a=(long long)m, b=(long long)p2, x0=1, x1=0; while(b){ long long q=a/b, t=a-q*b; a=b; b=t; t=x0-q*x1; x0=x1; x1=t; } if(a!=1){fprintf(stderr,"gcd\n");exit(1);} inv=(u64)((x0%(long long)p2+(long long)p2)%(long long)p2); }
  u64 tr=(u64)(t0%p2);
  for(int i=0;i<nadm[k];i++){ u64 r=adm[k][i]; u64 d=(u64)(((u128)((r+p2-tr)%p2)*inv)%p2); dfs(k+1, t0+M*d, M*p2); } }
static u128 parse(const char*s){ u128 x=0; while(*s){ x=x*10+(*s-'0'); s++; } return x; }
int main(int argc,char**argv){
  A=atoi(argv[1]); V=parse(argv[2]); int QMAX = argc>3? atoi(argv[3]) : 200000;
  if(V+(u128)A >= ((u128)1)<<70){ fprintf(stderr,"too big\n"); return 1; }
  for(int j=1;j<=A;j++){ sqf[j]=1; for(int d=2;d*d<=j;d++) if(j%(d*d)==0){ sqf[j]=0; break; } }
  static char comp[3000000]; for(int i=2;i<=QMAX;i++) if(!comp[i]){ pr[np++]=i; for(long long k=(long long)i*i;k<=QMAX;k+=i) comp[k]=1; }
  /* tree primes: increasing, until the product of p^2 exceeds V, and at least all p with p^2 <= A */
  u128 M=1; ndfs=0;
  for(int i=0;i<np;i++){ u64 p=pr[i]; if(M>V && p*p>(u64)A) break; dfsP[ndfs]=p; u64 p2=p*p;
    adm[ndfs]=malloc(sizeof(int)*p2); nadm[ndfs]=0;
    for(u64 r=0;r<p2;r++){ u64 j0 = r? p2-r : p2; int ok=1; for(u64 j=j0;j<=(u64)A;j+=p2) if(sqf[j]){ok=0;break;} if(ok) adm[ndfs][nadm[ndfs]++]=r; }
    M*=p2; ndfs++; }
  qstart=ndfs;
  printf("a=%d V=",A); p128(V); printf(" tree primes:"); for(int k=0;k<ndfs;k++) printf(" %d(%d)",dfsP[k],nadm[k]); printf("\n");
  dfs(0,0,1);
  printf("DONE a=%d enumerated=%lld refutedA=%lld refutedB=%lld unrefuted_clean=%lld unrefuted_with_unknown=%lld\n",A,enumer,refA,refB,unref,unknown);
  return 0; }
