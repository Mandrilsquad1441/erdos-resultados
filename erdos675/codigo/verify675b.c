// verify675b.c -- table checker for A401757, written separately from t675w.c (it does not search for T:
// it reads a table "N T" and certifies each plateau).  Same logic as verify675.py, in C for the large plateaus.
// For each plateau [N1,N2] with value T and previous value Tp:
//  (V) T is valid for N2:  sqf(j)==sqf(j+T) for all j<=N2 (exact).
//  (M) no t in [Tp, T-1] is valid for N1: all t in that range with t mod p^2 in A_p(N1) for every prime
//      p<=sqrt(N1) are listed (breadth-first CRT over a prefix of the primes, membership test for the rest);
//      each is refuted by an exact discrepancy.
// Exact squarefree test here: for every prime p <= cbrt(x) test p | x, and if so test p^2 | x; then the part
// of x coprime to all those primes is 1, a prime, a prime square or a product of two primes.
// Usage: ./verify675b table.txt [Nfrom Nto]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef unsigned __int128 U; typedef uint64_t u64;
#define PL 20000100u
static uint32_t *P; static int nP; static unsigned char *sf; static int NT;
static U parse(const char*s){ U x=0; while(*s>='0'&&*s<='9'){ x=x*10+(U)(*s-'0'); s++; } return x; }
static void show(U x){ char b[48]; int i=47; b[i]=0; if(!x)b[--i]='0'; while(x){b[--i]=(char)('0'+(int)(x%10)); x/=10;} fputs(b+i,stdout); }
static u64 umod(U x,u64 m){ return (u64)(x%m); }
static u64 *W64;                      // W64[i] = 2^64 mod P[i]
static int squarefree(U x){
  // every prime p with p^3 <= x ; x mod p computed from the two 64-bit halves of x
  U rest=x; u64 xh=(u64)(x>>64), xl=(u64)x;
  for(int i=0;i<nP;i++){ u64 p=P[i]; if((U)p*p*p>x) { goto done; }
    u64 r = xh ? ((xh%p)*W64[i] + xl%p)%p : xl%p;
    if(r==0){ if(umod(x,(u64)p*p)==0) return 0; rest/=p; } }
  fprintf(stderr,"prime table exhausted\n"); exit(3);
done:
  if(rest==1) return 1;
  { long double f=sqrtl((long double)rest); U s=(U)f; while(s*s>rest) s--; while((s+1)*(s+1)<=rest) s++; return s*s!=rest; }
}
static U *cls,*cls2; static size_t ncls; static U *sur; static size_t nsur,capsur;
static int cmpU(const void*a,const void*b){ U x=*(const U*)a,y=*(const U*)b; return x<y?-1:(x>y); }
static u64 inv_mod(u64 a,u64 m){ for(u64 x=1;x<m;x++) if((a*x)%m==1) return x; return 0; } // m <= ~4000^... small p^2
int main(int argc,char**argv){
  if(argc<2){fprintf(stderr,"usage\n");return 1;}
  FILE*f=fopen(argv[1],"r"); static U T[8192]; int n; char buf[256]; NT=0; char a[64],b[128];
  while(fgets(buf,sizeof buf,f)){ if(buf[0]=='#') continue; if(sscanf(buf,"%63s %127s",a,b)!=2) continue; n=atoi(a); if(n!=NT+1){fprintf(stderr,"bad table\n");return 1;} T[n]=parse(b); NT=n; }
  int Nfrom=argc>2?atoi(argv[2]):1, Nto=argc>3?atoi(argv[3]):NT;
  { char*c=calloc(PL+1,1); P=malloc(4*1400000); nP=0; for(u64 i=2;i<=PL;i++) if(!c[i]){ P[nP++]=(uint32_t)i; for(u64 k=i*i;k<=PL;k+=i)c[k]=1; } free(c); }
  W64=malloc(8*(size_t)nP); for(int i=0;i<nP;i++) W64[i]=(u64)((((U)1)<<64)%P[i]);
  sf=malloc(NT+2); for(int j=1;j<=NT;j++){ sf[j]=1; for(int d=2;d*d<=j;d++) if(j%(d*d)==0) sf[j]=0; }
  capsur=40000000; sur=malloc(sizeof(U)*capsur);
  int allok=1; int N1=1;
  while(N1<=NT){
    int N2=N1; while(N2<NT && T[N2+1]==T[N1]) N2++;
    U Tv=T[N1], Tp=(N1>1)?T[N1-1]:0;
    if(N1>1 && !(Tv>Tp)){ printf("not increasing at %d\n",N1); return 1; }
    if(N1>=Nfrom && N1<=Nto){
      time_t t0=time(0); int ok=1; const char*why="OK"; size_t nenum=0; nsur=0;
      for(int j=1;j<=N2 && ok;j++) if(sf[j]!=squarefree(Tv+(U)j)){ ok=0; why="INVALID"; }
      if(ok && N1==1 && Tv!=1){ ok=0; why="T(1)!=1"; }
      if(ok && N1>1){
        int N=N1; U lo=Tp, hi=Tv-1, width=hi-lo+1;
        int sp[64],nsp=0; unsigned char *A[64];
        for(int i=0;(int)(P[i]*P[i])<=N;i++){ int p=P[i],p2=p*p; sp[nsp]=p; A[nsp]=malloc(p2);
          for(int r=0;r<p2;r++){ int good=1; for(int j=(r==0?p2:p2-r); j<=N; j+=p2) if(sf[j]){good=0;break;} A[nsp][r]=(unsigned char)good; } nsp++; }
        int nm=0; U M=1; while(nm<nsp && M*(U)(sp[nm]*sp[nm])<=width){ M*=(U)(sp[nm]*sp[nm]); nm++; }
        // breadth-first list of residue classes mod M
        size_t cap=1; for(int i=0;i<nm;i++){ size_t c=0; int p2=sp[i]*sp[i]; for(int r=0;r<p2;r++) c+=A[i][r]; cap*=c; }
        cls=malloc(sizeof(U)*(cap+1)); cls2=malloc(sizeof(U)*(cap+1)); ncls=1; cls[0]=0; U Mc=1;
        for(int i=0;i<nm;i++){ u64 p2=(u64)sp[i]*sp[i]; u64 inv=inv_mod(umod(Mc,p2),p2); size_t m=0;
          for(size_t c=0;c<ncls;c++){ u64 Rm=umod(cls[c],p2);
            for(u64 r=0;r<p2;r++) if(A[i][r]){ u64 k=((r+p2-Rm)%p2)*inv%p2; cls2[m++]=cls[c]+(U)k*Mc; } }
          U*tmp=cls; cls=cls2; cls2=tmp; ncls=m; Mc*=p2; }
        // filter primes q with q^2 > N, q <= 30000
        int q0=0; while((int)(P[q0]*P[q0])<=N) q0++; int q1=q0; while(P[q1]<=30000) q1++;
        for(size_t c=0;c<ncls && ok;c++){
          U R=cls[c]; U t = R>=lo ? R : R + ((lo-R+M-1)/M)*M;
          for(; t<=hi; t+=M){ nenum++; int dead=0;
            for(int i=nm;i<nsp && !dead;i++){ if(!A[i][umod(t,(u64)(sp[i]*sp[i]))]) dead=1; }
            for(int i=q0;i<q1 && !dead;i++){ u64 q2=(u64)P[i]*P[i]; u64 r=umod(t,q2); if(r && q2-r<=(u64)N && sf[q2-r]) dead=1; }
            if(!dead){ if(nsur>=capsur){ fprintf(stderr,"survivor buffer full\n"); return 4; } sur[nsur++]=t; } }
        }
        qsort(sur,nsur,sizeof(U),cmpU);
        for(size_t s=0;s<nsur && ok;s++){ U t=sur[s]; int ref=0;
          for(int j=1;j<=N && !ref;j++) if(!sf[j] && squarefree(t+(U)j)) ref=1;
          for(int j=1;j<=N && !ref;j++) if(sf[j] && !squarefree(t+(U)j)) ref=1;
          if(!ref){ ok=0; why="NOT MINIMAL"; printf("  smaller valid t = "); show(t); printf("\n"); } }
        free(cls); free(cls2); for(int i=0;i<nsp;i++) free(A[i]);
      }
      printf("plateau %d-%d T=",N1,N2); show(Tv); printf(" : %s (enumerated %zu, survivors refuted %zu, %lds)\n",why,nenum,nsur,(long)(time(0)-t0)); fflush(stdout);
      if(!ok) allok=0;
    }
    N1=N2+1;
  }
  printf(allok?"ALL OK\n":"FAILURES\n"); return allok?0:1;
}
